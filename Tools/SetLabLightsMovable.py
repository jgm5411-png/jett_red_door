import unreal

actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem).get_all_level_actors()
for actor in actors:
    if isinstance(actor, unreal.DirectionalLight):
        actor.get_component_by_class(unreal.LightComponent).set_mobility(unreal.ComponentMobility.MOVABLE)
    elif isinstance(actor, unreal.SkyLight):
        actor.get_component_by_class(unreal.SkyLightComponent).set_mobility(unreal.ComponentMobility.MOVABLE)
if not unreal.EditorLoadingAndSavingUtils.save_current_level():
    raise RuntimeError("Could not save the lab level")
