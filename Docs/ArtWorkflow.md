# Art workflow

## Source references

The owner's Canva storyboard is the style source of truth for asset creation and 3D models. The separate story manuscript is the source of truth for story and flow. Review both before production. Supporting concept art and editable sources remain in the external art library. Preserve original files and record provenance and licenses. Request the relevant references from the project owner when needed.



## Production handoff

1. Identify the source image, intended use, owner and license. Record provenance beside the editable source or in a per-asset note.
2. Model in Blender or 3D AI Studio. Keep editable Blender files, generated originals, source textures and animation files in the art library. Create new source folders only when needed and leave existing files in place.
3. Review generated geometry, topology, UVs, materials and scale. Use one Unity unit per meter. Place origins at a useful ground contact or attachment point and apply transforms before export.
4. Export reviewed FBX models and clips to stable paths under Assets/Game/Art/Models and Assets/Game/Animations/Clips. Put textures under Art/Textures and materials under Art/Materials. Use consistent names from NamingConventions.md.
5. For rigged characters, preserve a consistent skeleton and bind pose. Export animation clips with clear names and frame ranges. Verify the Unity rig type, avatar, clip playback and material assignments.
6. Create or update a prefab under Prefabs/Characters or the appropriate shared folder. Place it in the approved level and review scale, lighting and performance.
7. Update exports in place while preserving .meta files. Review import settings and references after reimport. Keep rendered cinematics in the art library until approved for Unity, then place the runtime video and related assets in the chapter Cutscenes folder.

Unity cinematic assets can use Timeline, Playable Directors, camera sequences, audio and shared animation clips. Add packages only when the production requirement calls for them.

