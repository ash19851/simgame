# Headless builder for the formal map /Game/Maps/SimMain (phase 22).
#
# Run via the python commandlet (see Intermediate/make_sim_map.bat; the editor
# must be closed):
#   UnrealEditor-Cmd.exe <uproject> -run=pythonscript
#     -script="Content/Python/make_sim_map.py" -unattended -nosplash
#
# Contents: WorldGridMaterial ground plane (10000uu square), DirectionalLight
# + SkyLight, a PlayerStart near the origin, and an AMapBootstrap whose
# OreClusters mirror UOreFieldSubsystem's code default table exactly (so the
# map becomes the layout's data source with zero behavior change).

import unreal

MAP_PATH = '/Game/Maps/SimMain'
GROUND_SCALE = 100.0  # engine Plane is 100uu -> 10000uu square

# Mirrors UOreFieldSubsystem::EnsureGenerated's code default table EXACTLY
# (same entries, same order — first paint wins in the subsystem).
DEFAULT_CLUSTERS = (
    ('IRON',   (0, 0),   1),
    ('COPPER', (0, 2),   1),
    ('COPPER', (0, 4),   1),
    ('IRON',   (8, -6),  4),
    ('IRON',   (-9, 5),  4),
    ('COPPER', (-8, -7), 4),
    ('COPPER', (8, 7),   4),
    ('COPPER', (4, -10), 3),
)


def log(msg):
    unreal.log('[make_sim_map] {}'.format(msg))


def pick_enum(enum_cls, *candidates):
    for name in candidates:
        if hasattr(enum_cls, name):
            log('enum {} -> {}'.format(enum_cls.__name__, name))
            return getattr(enum_cls, name)
    raise RuntimeError('no candidate {} found on {}'.format(
        '/'.join(candidates), enum_cls.__name__))


def main():
    les = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    actor_sub = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    alib = unreal.EditorAssetLibrary

    # Idempotency: repopulate in place when the package exists (deleting a
    # level asset leaves its package registered in this session and makes a
    # same-path NewLevel fail); otherwise create fresh.
    if alib.does_asset_exist(MAP_PATH):
        log('existing map found — clearing actors and repopulating')
        if not les.load_level(MAP_PATH):
            raise RuntimeError('load_level failed for ' + MAP_PATH)
        for a in actor_sub.get_all_level_actors():
            actor_sub.destroy_actor(a)
    else:
        # NewLevel creates AND loads an empty, unpartitioned level at the path
        # (single-file .umap; OFPA would complicate saving for no gain here).
        if not les.new_level(MAP_PATH):
            raise RuntimeError('new_level failed for ' + MAP_PATH)
    log('created level ' + MAP_PATH)

    #--- 1. ground: engine Plane (100uu) scaled to a 10000uu square --------
    plane = unreal.load_object(None,
        'StaticMesh\'/Engine/BasicShapes/Plane.Plane\'')
    if plane is None:
        raise RuntimeError('engine Plane mesh not found')
    # spawn_actor_from_object returned None for a bare StaticMesh in the
    # commandlet's fresh-level context — spawn the actor by class instead
    # and assign the mesh on its component.
    ground = actor_sub.spawn_actor_from_class(
        unreal.StaticMeshActor.static_class(), unreal.Vector(0, 0, 0))
    if ground is None:
        raise RuntimeError('spawn ground StaticMeshActor failed')
    ground.set_actor_scale3d(unreal.Vector(GROUND_SCALE, GROUND_SCALE, 1.0))
    ground.get_editor_property('static_mesh_component').set_editor_property(
        'static_mesh', plane)

    # Engine checkerboard grid, same look the rigs' world had.
    grid_mat = unreal.load_object(None,
        '/Engine/EngineMaterials/WorldGridMaterial.WorldGridMaterial')
    if grid_mat is None:
        grid_mat = unreal.load_object(None,
            '/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial')
    comp = ground.get_editor_property('static_mesh_component')
    if comp is not None and grid_mat is not None:
        comp.set_material(0, grid_mat)
    log('ground spawned (scale 100, WorldGridMaterial)')

    #--- 2. lights: one sun + one sky (map-owned, so the screenshot rig's
    #    dedup logic in CaptureSmokeShot stops spawning its own) ------------
    sun_rot = unreal.Rotator(roll=0.0, pitch=-50.0, yaw=-35.0)
    sun = actor_sub.spawn_actor_from_class(unreal.DirectionalLight,
                                           unreal.Vector(0, 0, 2000), sun_rot)
    # Explicit intensity + sky recapture: a bare map with default lighting
    # exposed far darker than the engine template world (verified in shot).
    sun.get_editor_property('light_component').set_editor_property(
        'intensity', 15.0)
    sky = actor_sub.spawn_actor_from_class(unreal.SkyLight, unreal.Vector(0, 0, 500))
    sky.get_editor_property('light_component').recapture_sky()
    log('lights spawned (sun pitch -50 yaw -35 intensity 15, skylight recaptured)')

    #--- 3. player start near the ground center ----------------------------
    actor_sub.spawn_actor_from_class(unreal.PlayerStart, unreal.Vector(0, 0, 112))
    log('player start spawned')

    #--- 4. ore layout bootstrap (the map's data payload) ------------------
    ore_type = pick_enum(unreal.OreType, 'IRON')  # sanity: enum reachable
    _ = ore_type
    clusters = []
    for type_name, (cx, cy), radius in DEFAULT_CLUSTERS:
        clusters.append(unreal.OreClusterDesc(
            type=pick_enum(unreal.OreType, type_name),
            center_cell=unreal.IntPoint(cx, cy),
            radius=radius))
    boot = actor_sub.spawn_actor_from_class(unreal.MapBootstrap,
                                            unreal.Vector(0, 0, 0))
    boot.set_editor_property('ore_clusters', clusters)
    log('bootstrap spawned with {} clusters'.format(len(clusters)))

    #--- 5. save ------------------------------------------------------------
    if not les.save_current_level():
        raise RuntimeError('save_current_level failed for ' + MAP_PATH)
    log('saved ' + MAP_PATH)


try:
    main()
    unreal.log('[make_sim_map] DONE')
except Exception:
    import traceback
    unreal.log_error('[make_sim_map] FAILED\n' + traceback.format_exc())
    raise
