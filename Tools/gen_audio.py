#!/usr/bin/env python3
"""Generate the BuildSim sound set (pure stdlib synthesis, no numpy).

Output: Content/Art/Audio/*.wav — 44.1kHz, 16-bit PCM, mono.
Run: python3 Tools/gen_audio.py
Imported into UE by Content/Python/make_pixel_material.py (headless).

Design rules: short percussive SFX (place/demolish/belt/recipe), ringing
chimes (milestone/victory), and a 24s seamless ambient pad (bgm). Every
generator is deterministic (fixed RNG seeds) so re-runs are byte-stable.
"""
import array
import math
import os
import random
import wave

SR = 44100
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'Content', 'Art', 'Audio')
TWO_PI = math.pi * 2.0


def write_wav(name, samples):
    """Clamp to [-1,1], write 16-bit mono PCM."""
    os.makedirs(OUT, exist_ok=True)
    path = os.path.join(OUT, name + '.wav')
    ints = array.array('h', (max(-32767, min(32767, int(round(s * 32767.0)))) for s in samples))
    with wave.open(path, 'wb') as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(SR)
        w.writeframes(ints.tobytes())
    print('gen', name, '%.2fs' % (len(samples) / SR))


def env_ad(i, n, attack, release):
    """Linear attack + linear release envelope for sample i of n (seconds)."""
    e = 1.0
    na = int(SR * attack)
    nr = int(SR * release)
    if na > 0 and i < na:
        e = i / na
    if nr > 0 and i > n - nr:
        e = min(e, (n - i) / nr)
    return max(0.0, e)


def note(freq, dur, vol=1.0, attack=0.004, release=0.02):
    """Plain sine segment with click-free short attack/release."""
    n = int(SR * dur)
    return [vol * env_ad(i, n, attack, release) * math.sin(TWO_PI * freq * i / SR)
            for i in range(n)]


def mix_into(dst, src, at):
    """Overlay src onto dst starting at sample index at (clipped to dst)."""
    for i, s in enumerate(src):
        j = at + i
        if 0 <= j < len(dst):
            dst[j] += s


def place():
    """140Hz thump, 90ms: 30ms exponential sine decay + 15ms noise tick."""
    dur = 0.09
    rng = random.Random(1234)  # fixed seed: deterministic "noise"
    n = int(SR * dur)
    n_noise = int(SR * 0.015)
    out = []
    for i in range(n):
        t = i / SR
        s = math.sin(TWO_PI * 140.0 * t) * math.exp(-t / 0.03)
        if i < n_noise:
            s += 0.3 * (rng.random() * 2.0 - 1.0) * math.exp(-t / 0.005)
        out.append(s * 0.8)
    write_wav('place', out)


def demolish():
    """Noise burst, 180ms fast exponential decay, moving-average low-pass
    (~370Hz cutoff) so it reads as a crunch instead of hiss."""
    dur = 0.18
    rng = random.Random(4321)
    n = int(SR * dur)
    win = 12
    raw = [(rng.random() * 2.0 - 1.0) * math.exp(-(i / SR) / 0.045) for i in range(n)]
    out = []
    acc = 0.0
    for i, s in enumerate(raw):
        acc += s - (raw[i - win] if i >= win else 0.0)
        out.append((acc / win) * 2.2)  # compensate the averaging attenuation
    write_wav('demolish', out)


def belt():
    """Sine sweep 500 -> 900Hz over 70ms (phase-integrated: click-free)."""
    dur = 0.07
    n = int(SR * dur)
    out = []
    phase = 0.0
    for i in range(n):
        t01 = i / n
        freq = 500.0 + 400.0 * t01
        phase += TWO_PI * freq / SR
        out.append(0.7 * env_ad(i, n, 0.005, 0.02) * math.sin(phase))
    write_wav('belt', out)


def recipe():
    """Two-tone blip 660Hz then 880Hz, 30ms each (60ms total)."""
    seg = int(SR * 0.03)
    out = []
    for freq in (660.0, 880.0):
        out.extend(0.7 * env_ad(i, seg, 0.004, 0.008) * math.sin(TWO_PI * freq * i / SR)
                   for i in range(seg))
    write_wav('recipe', out)


def milestone():
    """Chime: 880Hz + 1320Hz partial, 400ms exponential ring-down."""
    dur = 0.4
    n = int(SR * dur)
    out = []
    for i in range(n):
        t = i / SR
        env = math.exp(-t / 0.12) * env_ad(i, n, 0.003, 0.05)
        s = math.sin(TWO_PI * 880.0 * t) + 0.5 * math.sin(TWO_PI * 1320.0 * t)
        out.append(0.6 * env * s)
    write_wav('milestone', out)


def victory():
    """Arpeggio C5-E5-G5 (523/659/784Hz), 180ms notes with slight overlap,
    soft-clipped so the summed tails never clip."""
    step = int(SR * 0.15)   # onset every 150ms -> ~30ms tail overlap
    dur_note = 0.18
    total = 2 * step + int(SR * dur_note)
    out = [0.0] * total
    for k, freq in enumerate((523.0, 659.0, 784.0)):
        mix_into(out, note(freq, dur_note, vol=0.6, attack=0.005, release=0.04), k * step)
    out = [math.tanh(s) for s in out]
    write_wav('victory', out)


def bgm():
    """24s seamless ambient pad (loop must be inaudible at the seam).

    Seam math: every oscillator frequency is an integer multiple of 1/24 Hz
    (freq * 24 == integer k), so each sine completes exactly k cycles over the
    24s window and its phase at t=24s equals the phase at t=0 — the loop point
    is phase-continuous by construction, no crossfade needed.
    Voice plan (targets -> chosen k/24 values):
        A2 drone pair 109.75/110.0 Hz (k=2634/2640; slight detune = motion)
        E3 drone pair 164.75/165.0 Hz (k=3954/3960)
        Bass, one note per 6s, A2->G2->F2->E2:
            110.0 (k=2640) / 98.0 (k=2352) / 87.25 (k=2094) / 82.5 (k=1980)
    Amplitude motion is periodic too: the breathing LFO is 1/6 Hz (4 cycles
    per loop) and the bass note ramps (raised-cosine, 0.4s in/out) hit zero
    exactly at the 6s boundaries, including the wrap. Peak normalized to 0.24
    (spec cap 0.25) — it must sit UNDER the SFX, never compete.
    """
    dur = 24.0
    n = int(SR * dur)
    drones = (109.75, 110.0, 164.75, 165.0)
    bass_notes = (110.0, 98.0, 87.25, 82.5)
    lfo_hz = 1.0 / 6.0
    note_len = n // 4
    ramp = int(SR * 0.4)

    out = []
    for i in range(n):
        t = i / SR
        breath = 1.0 + 0.3 * math.sin(TWO_PI * lfo_hz * t)
        s = 0.0
        for f in drones:
            s += math.sin(TWO_PI * f * t)
        s *= 0.032 * breath
        idx = min(3, int(t / 6.0))
        li = i - idx * note_len
        if li < ramp:
            env = 0.5 - 0.5 * math.cos(math.pi * li / ramp)
        elif li > note_len - ramp:
            env = 0.5 - 0.5 * math.cos(math.pi * (note_len - li) / ramp)
        else:
            env = 1.0
        s += 0.07 * env * math.sin(TWO_PI * bass_notes[idx] * t)
        out.append(s)

    peak = max(abs(s) for s in out) or 1.0
    out = [s * (0.24 / peak) for s in out]
    write_wav('bgm', out)


def main():
    place()
    demolish()
    belt()
    recipe()
    milestone()
    victory()
    bgm()


if __name__ == '__main__':
    main()
