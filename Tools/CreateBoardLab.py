"""Run in Unreal Editor's Python environment to create the board test map."""
import unreal

assets = unreal.EditorAssetLibrary
tools = unreal.AssetToolsHelpers.get_asset_tools()
editing = unreal.MaterialEditingLibrary

def material(name, color, roughness):
    path = "/Game/Board/" + name
    if assets.does_asset_exist(path):
        return unreal.load_asset(path)
    mat = tools.create_asset(name, "/Game/Board", unreal.Material, unreal.MaterialFactoryNew())
    rgb = editing.create_material_expression(mat, unreal.MaterialExpressionConstant3Vector, -400, 0)
    rgb.set_editor_property("constant", unreal.LinearColor(*color, 1))
    editing.connect_material_property(rgb, "", unreal.MaterialProperty.MP_BASE_COLOR)
    rough = editing.create_material_expression(mat, unreal.MaterialExpressionConstant, -400, 180)
    rough.set_editor_property("r", roughness)
    editing.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)
    assets.save_loaded_asset(mat)
    return mat

water = material("M_LabWater", (.015, .28, .34), .23)
material("M_BoardDark", (.025, .04, .055), .42)
material("M_BoardBlue", (.015, .22, .75), .3)
material("M_BoardJet", (.04, .85, .95), .2)
marker = material("M_LabMarker", (.9, .35, .035), .55)
line = material("M_LabLine", (.12, .65, .7), .45)

world = unreal.EditorLoadingAndSavingUtils.new_blank_map(False)
actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
cube = unreal.load_asset("/Engine/BasicShapes/Cube.Cube")

def shape(label, location, scale, mat):
    actor = actors.spawn_actor_from_class(unreal.StaticMeshActor, unreal.Vector(*location))
    actor.set_actor_label(label)
    component = actor.get_editor_property("static_mesh_component")
    component.set_static_mesh(cube)
    component.set_material(0, mat)
    actor.set_actor_scale3d(unreal.Vector(*scale))
    return actor

shape("Water surface", (0, 0, -5), (1000, 1000, .1), water)
for x in range(-5000, 16001, 1000):
    shape("Distance line %s" % x, (x, 0, 1), (.025, 12, .01), line)
for i, x in enumerate(range(3000, 15001, 3000)):
    y = 350 if i % 2 == 0 else -350
    shape("Slalom marker %02d" % i, (x, y, 100), (1.2, 1.2, 2), marker)
    shape("Marker base %02d" % i, (x, y, 8), (2, 2, .16), line)
start = actors.spawn_actor_from_class(unreal.PlayerStart, unreal.Vector(0, 0, 85))
start.set_actor_label("Board launch")
sun = actors.spawn_actor_from_class(unreal.DirectionalLight, unreal.Vector(0, 0, 1200), unreal.Rotator(-42, -35, 0))
sun.set_actor_label("Lab sun")
sun.get_component_by_class(unreal.LightComponent).set_mobility(unreal.ComponentMobility.MOVABLE)
actors.spawn_actor_from_class(unreal.SkyAtmosphere, unreal.Vector(0, 0, 0))
sky = actors.spawn_actor_from_class(unreal.SkyLight, unreal.Vector(0, 0, 800))
sky.get_component_by_class(unreal.SkyLightComponent).set_mobility(unreal.ComponentMobility.MOVABLE)
if not unreal.EditorLoadingAndSavingUtils.save_map(world, "/Game/Maps/L_BoardLab"):
    raise RuntimeError("Could not save board lab map")
unreal.log("PROJECT_BLU_BOARD_LAB_CREATED")
