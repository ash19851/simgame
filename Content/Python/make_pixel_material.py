# Headless generator for the phase-15 pixel-art materials:
#   /Game/Art/M_Pixelate  — screen-space pixelation post process
#   /Game/Art/M_FlatTint  — flat tint parent material ("Tint" VectorParameter
#                           -> BaseColor; Roughness 0.85; Metallic 0)
#   /Game/Art/MI_*        — pre-baked tint instances (colors cooked into assets;
#                           runtime does zero parameter resolution)
#   /Game/Art/Tex/T_*     — imported pixel textures (Tools/gen_pixel_textures.py)
#   /Game/Art/M_Icon      — unlit masked icon material ("Tex" x "Tint")
#   /Game/Art/MI_Icon_*   — per-type icon instances (buildings + belt items)
#   /Game/Art/M_BeltArrows— scrolling chevrons on the belt body
#
# Run via the python commandlet (see Intermediate/make_pixel_assets.bat).

import os
import traceback

import unreal

PACKAGE_PATH = '/Game/Art'
PIXELATE_NAME = 'M_Pixelate'
FLAT_TINT_NAME = 'M_FlatTint'
PIXEL_SIZE = 2.0

# Pre-baked tint instances on M_FlatTint: (asset name, r, g, b) — values are
# the intended ON-SCREEN colors (sRGB). They are converted to linear at bake
# time; feeding sRGB numbers straight into a linear base color washes them
# out towards white (that is why the first pass "looked grey").
# Names must match the renderers' /Game/Art/MI_<...> load paths exactly.
TINT_INSTANCES_SRGB = (
    ('MI_Building_Miner',       0.40, 0.60, 0.90),
    ('MI_Building_MinerCopper', 1.00, 0.55, 0.20),
    ('MI_Building_Belt',        0.25, 0.25, 0.28),
    ('MI_Building_Factory',     0.90, 0.80, 0.20),
    ('MI_Building_Splitter',    0.70, 0.30, 0.90),
    ('MI_Building_Sink',        0.20, 0.80, 0.30),
    ('MI_BeltBody',             0.20, 0.20, 0.22),
    ('MI_Item_Ore_Iron',        0.55, 0.75, 0.95),
    ('MI_Item_Ore_Copper',      1.00, 0.50, 0.15),
    ('MI_Item_Ingot_Iron',      0.85, 0.87, 0.90),
    ('MI_Item_Ingot_Copper',    1.00, 0.65, 0.30),
    ('MI_Item_Part_Gear',       0.75, 0.75, 0.35),
    ('MI_Item_Part_Plate',      0.95, 0.95, 0.95),
    ('MI_Item_Part_Screw',      0.35, 0.40, 0.45),
    ('MI_Item_Part_Wire',       1.00, 0.75, 0.20),
    ('MI_Item_Part_Circuit',    0.10, 0.70, 0.25),
    ('MI_Item_Part_Controller', 0.20, 0.85, 0.90),
)


def srgb_to_linear(c):
    # Exact sRGB EOTF (both branches), matching FLinearColor::FromSRGBColor.
    return c / 12.92 if c <= 0.04045 else ((c + 0.055) / 1.055) ** 2.4


def srgb_color(r, g, b):
    return unreal.LinearColor(srgb_to_linear(r), srgb_to_linear(g),
                              srgb_to_linear(b), 1.0)


def log(msg):
    unreal.log('[make_pixel_material] {}'.format(msg))


def pick_enum(enum_cls, *candidates):
    # Reflected enum entries are upper-snake of the C++ name; accept a few
    # spellings per enum so an engine naming tweak cannot break the generator.
    for name in candidates:
        if hasattr(enum_cls, name):
            log('enum {} -> {}'.format(enum_cls.__name__, name))
            return getattr(enum_cls, name)
    raise RuntimeError('no candidate {} found on {}'.format(
        '/'.join(candidates), enum_cls.__name__))


def connect(lib, src, src_out, dst, dst_in):
    if not lib.connect_material_expressions(src, src_out, dst, dst_in):
        raise RuntimeError('connect failed: {}.{} -> {}.{}'.format(
            src.get_name(), src_out, dst.get_name(), dst_in))


def fresh_material(asset_tools, asset_name):
    # Idempotency: regenerate from a clean slate when it already exists.
    asset_path = '{}/{}'.format(PACKAGE_PATH, asset_name)
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        log('deleting existing ' + asset_path)
        unreal.EditorAssetLibrary.delete_asset(asset_path)
    material = asset_tools.create_asset(
        asset_name=asset_name,
        package_path=PACKAGE_PATH,
        asset_class=unreal.Material,
        factory=unreal.MaterialFactoryNew())
    if material is None:
        raise RuntimeError('create_asset failed for ' + asset_path)
    log('created ' + asset_path)
    return material


def finalize(material, asset_path):
    # PostEditChange rebuilds the cached expression/parameter data that
    # runtime name-based parameter lookups (MID SetVectorParameterValue)
    # depend on. Programmatic graph edits without it leave a stale cache:
    # the material renders with parameter DEFAULTS and ignores overrides.
    try:
        material.post_edit_change()
        log('post_edit_change done')
    except Exception:
        log('post_edit_change unavailable/failed (non-fatal)')
        unreal.log(traceback.format_exc())
    try:
        unreal.MaterialEditingLibrary.recompile_material(material)
        log('material recompiled')
    except Exception:
        # Nice-to-have: saving still stores the graph; it compiles on load.
        log('recompile_material unavailable/failed (non-fatal)')
        unreal.log(traceback.format_exc())
    unreal.EditorAssetLibrary.save_asset(asset_path)
    log('saved ' + asset_path)


def make_pixelate(asset_tools, lib):
    material = fresh_material(asset_tools, PIXELATE_NAME)
    material.set_editor_property(
        'material_domain',
        pick_enum(unreal.MaterialDomain, 'MD_POST_PROCESS', 'MD_POSTPROCESS'))

    def expr(cls, x, y):
        node = lib.create_material_expression(
            material, cls, node_pos_x=x, node_pos_y=y)
        if node is None:
            raise RuntimeError('create_material_expression failed: '
                               + cls.__name__)
        return node

    tex_coord = expr(unreal.MaterialExpressionTextureCoordinate, -900, 100)
    view_size = expr(unreal.MaterialExpressionViewProperty, -900, -100)
    pixel_size = expr(unreal.MaterialExpressionConstant, -700, -100)
    half = expr(unreal.MaterialExpressionConstant, 100, -100)
    mul1 = expr(unreal.MaterialExpressionMultiply, -700, 100)
    div1 = expr(unreal.MaterialExpressionDivide, -500, 100)
    floor = expr(unreal.MaterialExpressionFloor, -300, 100)
    add = expr(unreal.MaterialExpressionAdd, -100, 100)
    mul2 = expr(unreal.MaterialExpressionMultiply, 100, 100)
    div2 = expr(unreal.MaterialExpressionDivide, 300, 100)
    scene_tex = expr(unreal.MaterialExpressionSceneTexture, 500, 100)

    view_size.set_editor_property(
        'property',
        pick_enum(unreal.MaterialExposedViewProperty,
                  'MEVP_VIEW_SIZE', 'MEVP_VIEWSIZE'))
    pixel_size.set_editor_property('r', PIXEL_SIZE)
    half.set_editor_property('r', 0.5)
    scene_tex.set_editor_property(
        'scene_texture_id',
        pick_enum(unreal.SceneTextureId,
                  'PPI_POST_PROCESS_INPUT_0', 'PPI_POST_PROCESS_INPUT0'))
    # Point sampling: a filtered lookup would blur the pixel blocks.
    scene_tex.set_editor_property('filtered', False)

    # (uv * ViewSize / P) -> floor -> +0.5 -> (* P / ViewSize) -> SceneTex UV
    connect(lib, tex_coord, '', mul1, 'A')
    connect(lib, view_size, '', mul1, 'B')
    connect(lib, mul1, '', div1, 'A')
    connect(lib, pixel_size, '', div1, 'B')
    connect(lib, div1, '', floor, '')
    connect(lib, floor, '', add, 'A')
    connect(lib, half, '', add, 'B')
    connect(lib, add, '', mul2, 'A')
    connect(lib, pixel_size, '', mul2, 'B')
    connect(lib, mul2, '', div2, 'A')
    connect(lib, view_size, '', div2, 'B')
    # SceneTexture's only input is its UV; '' addresses the first input.
    connect(lib, div2, '', scene_tex, '')

    emissive = pick_enum(unreal.MaterialProperty,
                         'MP_EMISSIVE_COLOR', 'MP_EMISSIVE')
    if not lib.connect_material_property(scene_tex, 'Color', emissive):
        raise RuntimeError('connect_material_property(Emissive) failed')

    finalize(material, '{}/{}'.format(PACKAGE_PATH, PIXELATE_NAME))


def make_flat_tint(asset_tools, lib):
    material = fresh_material(asset_tools, FLAT_TINT_NAME)
    # Surface domain + DefaultLit shading are the MaterialFactoryNew
    # defaults — deliberately not touched here.

    def expr(cls, x, y):
        node = lib.create_material_expression(
            material, cls, node_pos_x=x, node_pos_y=y)
        if node is None:
            raise RuntimeError('create_material_expression failed: '
                               + cls.__name__)
        return node

    tint = expr(unreal.MaterialExpressionVectorParameter, -400, 100)
    roughness = expr(unreal.MaterialExpressionConstant, -400, 300)
    metallic = expr(unreal.MaterialExpressionConstant, -400, 500)

    tint.set_editor_property('parameter_name', 'Tint')
    tint.set_editor_property('default_value',
                             unreal.LinearColor(1.0, 1.0, 1.0, 1.0))
    roughness.set_editor_property('r', 0.85)
    metallic.set_editor_property('r', 0.0)

    targets = (
        (tint, ('MP_BASE_COLOR', 'MP_BASECOLOR')),
        (roughness, ('MP_ROUGHNESS',)),
        (metallic, ('MP_METALLIC',)),
    )
    for node, candidates in targets:
        prop = pick_enum(unreal.MaterialProperty, *candidates)
        if not lib.connect_material_property(node, '', prop):
            raise RuntimeError('connect_material_property({}) failed'.format(
                '/'.join(candidates)))

    # ISM components reject materials without this usage flag (the renderer
    # logs "missing usage flag ..." and falls back to the default grey
    # material). Belt-and-braces: write the member AND call the official
    # usage API (either alone has proven unreliable through save/reload).
    # (There is no 'used_with_static_meshes' member — static meshes are the
    # default; only ISM needs the explicit flag.)
    material.set_editor_property('used_with_instanced_static_meshes', True)
    try:
        usage = getattr(unreal.MaterialUsage, 'MATUSAGE_INSTANCED_STATIC_MESHES')
        lib.set_base_material_usage(material, usage, True)
        log('usage set via API: MATUSAGE_INSTANCED_STATIC_MESHES')
    except Exception:
        log('set_base_material_usage unavailable (non-fatal; member already set)')
        unreal.log(traceback.format_exc())

    finalize(material, '{}/{}'.format(PACKAGE_PATH, FLAT_TINT_NAME))
    return material


def make_tint_instances(asset_tools, lib, parent_material):
    # Runtime MID parameter overrides proved unreliable in this project, so
    # every tint is baked into its own MaterialInstanceConstant asset; the
    # renderers just load /Game/Art/<name> and assign it, no parameters.
    if parent_material is None:
        raise RuntimeError('M_FlatTint missing; cannot create tint instances')

    for name, r, g, b in TINT_INSTANCES_SRGB:
        asset_path = '{}/{}'.format(PACKAGE_PATH, name)
        # Idempotency: regenerate from a clean slate when it already exists.
        if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
            log('deleting existing ' + asset_path)
            unreal.EditorAssetLibrary.delete_asset(asset_path)

        factory = unreal.MaterialInstanceConstantFactoryNew()
        # 'initial_parent' is not python-visible on the 5.8 factory class;
        # assign the parent on the created instance instead.
        inst = asset_tools.create_asset(
            asset_name=name,
            package_path=PACKAGE_PATH,
            asset_class=unreal.MaterialInstanceConstant,
            factory=factory)
        if inst is None:
            raise RuntimeError('create_asset failed for ' + asset_path)
        inst.set_editor_property('parent', parent_material)

        # NOTE: this engine's SetMaterialInstanceVectorParameterValue always
        # returns false (bResult never assigned in MaterialEditingLibrary.cpp)
        # — do NOT gate on the return value; the set + editor refresh do run.
        lib.set_material_instance_vector_parameter_value(
            inst, 'Tint', srgb_color(r, g, b))

        unreal.EditorAssetLibrary.save_asset(asset_path)
        log('saved {} (Tint={:.2f},{:.2f},{:.2f})'.format(asset_path, r, g, b))


def main():
    lib = unreal.MaterialEditingLibrary
    # AssetTools: prefer the subsystem, fall back to the legacy helper.
    try:
        asset_tools = unreal.get_editor_subsystem(
            unreal.AssetToolsSubsystem).get_asset_tools()
    except (AttributeError, TypeError):
        asset_tools = unreal.AssetToolsHelpers.get_asset_tools()

    make_pixelate(asset_tools, lib)
    flat_tint = make_flat_tint(asset_tools, lib)
    make_tint_instances(asset_tools, lib, flat_tint)
    # --- 15c: pixel textures + icon materials ---
    tex_map = import_icon_textures(asset_tools)
    icon_mat = make_icon_material(asset_tools, lib)
    make_icon_instances(asset_tools, lib, icon_mat, tex_map)
    make_belt_arrow_material(asset_tools, lib, tex_map)
    # --- 21: synthesized sounds (Tools/gen_audio.py output) ---
    import_audio(asset_tools)




# ==========================================================================
# 15c: pixel texture import + icon/arrow materials
# ==========================================================================

TEX_SRC_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                           '..', 'Art', 'PixelSrc')
AUDIO_SRC_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                             '..', 'Art', 'Audio')
TEX_PACKAGE = '/Game/Art/Tex'
AUDIO_PACKAGE = '/Game/Art/Audio'
ICON_MAT_NAME = 'M_Icon'
BELT_ARROW_MAT_NAME = 'M_BeltArrows'

# Stems imported as looping sounds (everything else stays one-shot).
LOOPING_AUDIO_STEMS = {'bgm'}

# Belt arrow scroll alignment (phase 20): |panner speed| = belt travel speed /
# chevron cell size, so the arrows crawl at the same uu/s as the items.
# BELT_SPEED_UU mirrors ULogisticsSubsystem::BeltSpeedUU (uu/s; keep in sync —
# the C++ constant is authoritative). ARROW_CELL_UU mirrors the material's
# 32uu chevron tile constant below.
BELT_SPEED_UU = 200.0
ARROW_CELL_UU = 32.0

# Icon MICs on M_Icon: (asset name, source png stem, srgb tint). The building
# icons reuse the building tints; items reuse the item tints (white glyphs).
ICON_TINTS_SRGB = (
    ('MI_Icon_Miner',        'icon_miner',       0.40, 0.60, 0.90),
    ('MI_Icon_MinerCopper',  'icon_miner',       1.00, 0.55, 0.20),
    ('MI_Icon_Factory',      'icon_factory',     0.90, 0.80, 0.20),
    ('MI_Icon_Splitter',     'icon_splitter',    0.70, 0.30, 0.90),
    ('MI_Icon_Sink',         'icon_sink',        0.20, 0.80, 0.30),
    ('MI_Icon_Item_Ore_Iron',    'icon_ore',     0.55, 0.75, 0.95),
    ('MI_Icon_Item_Ore_Copper',  'icon_ore',     1.00, 0.50, 0.15),
    ('MI_Icon_Item_Ingot_Iron',  'icon_ingot',   0.85, 0.87, 0.90),
    ('MI_Icon_Item_Ingot_Copper','icon_ingot',   1.00, 0.65, 0.30),
    ('MI_Icon_Item_Part_Gear',   'icon_gear',    0.75, 0.75, 0.35),
    ('MI_Icon_Item_Part_Plate',  'icon_plate',   0.95, 0.95, 0.95),
    ('MI_Icon_Item_Part_Screw',  'icon_screw',   0.35, 0.40, 0.45),
    ('MI_Icon_Item_Part_Wire',   'icon_wire',    1.00, 0.75, 0.20),
    ('MI_Icon_Item_Part_Circuit','icon_circuit', 0.10, 0.70, 0.25),
    ('MI_Icon_Item_Part_Controller', 'icon_controller', 0.20, 0.85, 0.90),
    # Ore-patch ground quads (AOreRenderer): same ore glyph as the item icons,
    # tinted per ore type (phase 16 ore fields).
    ('MI_Icon_OrePatch_Iron',    'icon_orepatch',    0.55, 0.75, 0.95),
    ('MI_Icon_OrePatch_Copper',  'icon_orepatch',    1.00, 0.50, 0.15),
)


def import_icon_textures(asset_tools):
    """Import PixelSrc/*.png -> /Game/Art/Tex/T_<stem> with pixel-art import
    settings (Nearest, no mipmaps, 2D-pixel texture group). Idempotent
    (replace_existing). Returns {stem: texture_object}."""
    tex_map = {}
    for fname in sorted(os.listdir(TEX_SRC_DIR)):
        if not fname.lower().endswith('.png'):
            continue
        stem = fname[:-4]
        task = unreal.AssetImportTask()
        task.filename = os.path.join(TEX_SRC_DIR, fname)
        task.destination_path = TEX_PACKAGE
        task.destination_name = 'T_' + stem
        task.replace_existing = True
        task.automated = True
        task.save = True
        asset_tools.import_asset_tasks([task])

        tex_path = '{}/T_{}'.format(TEX_PACKAGE, stem)
        tex = unreal.load_object(None, tex_path)
        if tex is None:
            raise RuntimeError('texture import failed for ' + fname)
        tex.set_editor_property(
            'filter', pick_enum(unreal.TextureFilter, 'TF_NEAREST', 'TF_NEAREST_NO_TILE'))
        tex.set_editor_property(
            'mip_gen_settings',
            pick_enum(unreal.TextureMipGenSettings, 'TMGS_NO_MIPMAPS'))
        try:
            tex.set_editor_property(
                'lod_group',
                pick_enum(unreal.TextureGroup,
                          'TEXTUREGROUP_2DPIXELSUNFILTERED',
                          'TEXTUREGROUP_2D_PIXELS_UNFILTERED'))
        except Exception:
            log('lod_group not set (non-fatal)')
        unreal.EditorAssetLibrary.save_asset(tex_path)
        tex_map[stem] = tex
        log('imported texture ' + tex_path)
    return tex_map


def make_icon_material(asset_tools, lib):
    """M_Icon: unlit masked, TextureParameter "Tex" x VectorParameter "Tint"
    -> EmissiveColor; Tex.A -> OpacityMask. Used for building-top icons and
    belt item sprites (plane quads on ISMs)."""
    material = fresh_material(asset_tools, ICON_MAT_NAME)
    material.set_editor_property(
        'blend_mode', pick_enum(unreal.BlendMode, 'BLEND_MASKED'))
    material.set_editor_property(
        'shading_model', pick_enum(unreal.MaterialShadingModel, 'MSM_UNLIT'))
    material.set_editor_property('two_sided', True)

    def expr(cls, x, y):
        node = lib.create_material_expression(
            material, cls, node_pos_x=x, node_pos_y=y)
        if node is None:
            raise RuntimeError('create_material_expression failed: '
                               + cls.__name__)
        return node

    tex_param = expr(unreal.MaterialExpressionTextureSampleParameter2D, -400, 100)
    tint = expr(unreal.MaterialExpressionVectorParameter, -400, 300)
    mul = expr(unreal.MaterialExpressionMultiply, -100, 100)

    tex_param.set_editor_property('parameter_name', 'Tex')
    tint.set_editor_property('parameter_name', 'Tint')
    tint.set_editor_property('default_value',
                             unreal.LinearColor(1.0, 1.0, 1.0, 1.0))

    connect(lib, tex_param, 'RGB', mul, 'A')
    connect(lib, tint, '', mul, 'B')
    emissive = pick_enum(unreal.MaterialProperty, 'MP_EMISSIVE_COLOR')
    if not lib.connect_material_property(mul, '', emissive):
        raise RuntimeError('connect emissive failed')
    opacity_mask = pick_enum(unreal.MaterialProperty, 'MP_OPACITY_MASK',
                             'MP_OPACITYMASK')
    if not lib.connect_material_property(tex_param, 'A', opacity_mask):
        raise RuntimeError('connect opacity mask failed')

    # Same rejection guard as M_FlatTint: icons live on ISMs.
    material.set_editor_property('used_with_instanced_static_meshes', True)
    try:
        usage = getattr(unreal.MaterialUsage, 'MATUSAGE_INSTANCED_STATIC_MESHES')
        lib.set_base_material_usage(material, usage, True)
        log('usage set via API: MATUSAGE_INSTANCED_STATIC_MESHES')
    except Exception:
        log('set_base_material_usage unavailable (non-fatal; member already set)')

    finalize(material, '{}/{}'.format(PACKAGE_PATH, ICON_MAT_NAME))
    return material


def make_icon_instances(asset_tools, lib, icon_mat, tex_map):
    """Bake one MIC per icon entry: Tex=<icon texture>, Tint=<srgb->linear>."""
    if icon_mat is None:
        raise RuntimeError('M_Icon missing; cannot create icon instances')
    for name, stem, r, g, b in ICON_TINTS_SRGB:
        asset_path = '{}/{}'.format(PACKAGE_PATH, name)
        if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
            unreal.EditorAssetLibrary.delete_asset(asset_path)
        inst = asset_tools.create_asset(
            asset_name=name,
            package_path=PACKAGE_PATH,
            asset_class=unreal.MaterialInstanceConstant,
            factory=unreal.MaterialInstanceConstantFactoryNew())
        if inst is None:
            raise RuntimeError('create_asset failed for ' + asset_path)
        inst.set_editor_property('parent', icon_mat)

        tex = tex_map.get(stem)
        if tex is None:
            raise RuntimeError('missing texture for ' + stem)
        # Return values of the set_material_instance_* helpers are unreliable
        # in this engine build — do not gate on them.
        lib.set_material_instance_texture_parameter_value(inst, 'Tex', tex)
        lib.set_material_instance_vector_parameter_value(
            inst, 'Tint', srgb_color(r, g, b))

        unreal.EditorAssetLibrary.save_asset(asset_path)
        log('saved {} (tex={})'.format(asset_path, stem))


def import_audio(asset_tools):
    """Import Art/Audio/*.wav (from Tools/gen_audio.py) ->
    /Game/Art/Audio/S_<stem>. S_bgm gets looping=True (24s seamless pad);
    everything else stays one-shot. Idempotent (replace_existing)."""
    if not os.path.isdir(AUDIO_SRC_DIR):
        log('no audio source dir — run Tools/gen_audio.py first; skipping')
        return
    for fname in sorted(os.listdir(AUDIO_SRC_DIR)):
        if not fname.lower().endswith('.wav'):
            continue
        stem = fname[:-4]
        task = unreal.AssetImportTask()
        task.filename = os.path.join(AUDIO_SRC_DIR, fname)
        task.destination_path = AUDIO_PACKAGE
        task.destination_name = 'S_' + stem
        task.replace_existing = True
        task.automated = True
        task.save = True
        asset_tools.import_asset_tasks([task])

        snd_path = '{}/S_{}'.format(AUDIO_PACKAGE, stem)
        snd = unreal.load_object(None, snd_path)
        if snd is None:
            raise RuntimeError('audio import failed for ' + fname)
        if stem in LOOPING_AUDIO_STEMS:
            snd.set_editor_property('looping', True)
        unreal.EditorAssetLibrary.save_asset(snd_path)
        log('imported audio ' + snd_path)


def make_belt_arrow_material(asset_tools, lib, tex_map):
    """M_BeltArrows: dark belt body with white chevrons that scroll along the
    belt direction. UV tiling is per-instance-uniform via ISM custom data:
    TexCoord * (CustomData0/16, CustomData1/16) (segment length/width in uu),
    then a Panner scrolls U (local X = segment direction by construction)."""
    material = fresh_material(asset_tools, BELT_ARROW_MAT_NAME)
    # Surface + DefaultLit are the factory defaults; keep the body opaque.

    def expr(cls, x, y):
        node = lib.create_material_expression(
            material, cls, node_pos_x=x, node_pos_y=y)
        if node is None:
            raise RuntimeError('create_material_expression failed: '
                               + cls.__name__)
        return node

    texcoord = expr(unreal.MaterialExpressionTextureCoordinate, -900, 100)
    cds0 = expr(unreal.MaterialExpressionPerInstanceCustomData, -900, -100)
    cds1 = expr(unreal.MaterialExpressionPerInstanceCustomData, -900, -300)
    tile_u = expr(unreal.MaterialExpressionConstant, -700, -150)
    tile_v = expr(unreal.MaterialExpressionConstant, -700, -250)
    div_u = expr(unreal.MaterialExpressionDivide, -700, -50)
    div_v = expr(unreal.MaterialExpressionDivide, -700, -300)
    append = expr(unreal.MaterialExpressionAppendVector, -500, -100)
    mul_uv = expr(unreal.MaterialExpressionMultiply, -300, 100)
    panner = expr(unreal.MaterialExpressionPanner, -100, 100)
    tex = expr(unreal.MaterialExpressionTextureSample, 100, 100)
    arrow_gain = expr(unreal.MaterialExpressionConstant, 100, 300)
    mul_arrow = expr(unreal.MaterialExpressionMultiply, 300, 200)
    dark = expr(unreal.MaterialExpressionConstant3Vector, 100, 500)
    add = expr(unreal.MaterialExpressionAdd, 500, 300)

    # Cube top face: U spans the belt WIDTH, V spans the segment LENGTH, so
    # the chevron scroll goes on V. Two tile periods: one glyph per 32uu of
    # length, and exactly ONE glyph across the full belt width (tileU == the
    # 48uu belt width) — wider tilings staggered the glyphs into diagonal
    # hatching that hid the direction entirely.
    cds0.set_editor_property('data_index', 0)
    cds1.set_editor_property('data_index', 1)
    tile_u.set_editor_property('r', 48.0)  # U period == belt width (single glyph across)
    tile_v.set_editor_property('r', ARROW_CELL_UU)  # V period: one chevron per 32uu of belt (ARROW_CELL_UU above)
    connect(lib, cds0, '', div_u, 'A')   # div_u = length/32  (goes to V)
    connect(lib, tile_v, '', div_u, 'B')
    connect(lib, cds1, '', div_v, 'A')   # div_v = width/48   (goes to U)
    connect(lib, tile_u, '', div_v, 'B')
    connect(lib, div_v, '', append, 'A')
    connect(lib, div_u, '', append, 'B')
    connect(lib, texcoord, '', mul_uv, 'A')
    connect(lib, append, '', mul_uv, 'B')
    connect(lib, mul_uv, '', panner, '')
    panner.set_editor_property('speed_x', 0.0)
    # |speed| = 200uu/s / 32uu-per-chevron = 6.25 cells/s — exactly the items'
    # travel speed, so arrows crawl in lockstep with the flow. The negative
    # sign keeps the drift along +V (A->B); verified in phase 15.
    panner.set_editor_property('speed_y', -BELT_SPEED_UU / ARROW_CELL_UU)
    tex.set_editor_property('texture', tex_map['tex_belt_arrow'])
    connect(lib, panner, '', tex, 'UVs')
    arrow_gain.set_editor_property('r', 0.75)
    connect(lib, tex, 'RGB', mul_arrow, 'A')
    connect(lib, arrow_gain, '', mul_arrow, 'B')
    dark.set_editor_property('constant', unreal.LinearColor(0.05, 0.05, 0.06, 1.0))
    connect(lib, mul_arrow, '', add, 'A')
    connect(lib, dark, '', add, 'B')
    base_color = pick_enum(unreal.MaterialProperty, 'MP_BASE_COLOR')
    if not lib.connect_material_property(add, '', base_color):
        raise RuntimeError('connect base color failed')

    material.set_editor_property('used_with_instanced_static_meshes', True)
    try:
        usage = getattr(unreal.MaterialUsage, 'MATUSAGE_INSTANCED_STATIC_MESHES')
        lib.set_base_material_usage(material, usage, True)
        log('usage set via API: MATUSAGE_INSTANCED_STATIC_MESHES')
    except Exception:
        log('set_base_material_usage unavailable (non-fatal; member already set)')

    finalize(material, '{}/{}'.format(PACKAGE_PATH, BELT_ARROW_MAT_NAME))
    return material


try:
    main()
    log('DONE')
except Exception:
    unreal.log_error('[make_pixel_material] FAILED\n'
                     + traceback.format_exc())
    raise
