# Art workflow

## Blender

Save editable .blend files in ArtSource/Blender, organized by Models, Environments, or Cutscenes. Export runtime models as FBX or another format supported by the chosen Unity importer. Place runtime files in Assets/Game/Art/Models or the relevant chapter. Export animation clips with stable names.

## 3D AI Studio

Keep original downloads and editable derivatives in ArtSource/3D-AI-Studio. Record the asset's origin, license, generation notes, and any cleanup. Bring a supported export into Blender for scale, topology, UV and material checks when needed. Export the runtime version into Assets/Game/Art.

## Environments

Keep reusable meshes and textures in shared Art folders. Assemble reusable environment prefabs in Assets/Game/Environments. Place chapter-specific Unity scenes in the chapter's Levels folder.

## Cutscenes

Keep Blender working files in ArtSource/Blender/Cutscenes. Choose a rendered video or an in-engine cinematic for each sequence. Put runtime video, animation and Timeline assets in the chapter's Cutscenes folder. Verify playback, audio, transitions and skip behavior in Unity.

## Import and review

Use stable filenames, consistent scale and origins. Let Unity generate .meta files and commit them alongside assets. Preserve existing metadata when updating exports. Coordinate binary edits and use Git LFS for tracked large formats.
