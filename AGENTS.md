# Project Blu

## Purpose
Build one Unity game with approximately 20 numbered chapters. Inspect existing files, Git status and Editor state before changes. Preserve existing creative work and the external art library.

Use the project owner's external story manuscript as the source of truth for story and flow. Use the owner's Canva storyboard as the style source of truth for asset creation and 3D models. Consult supporting art references and flag conflicts for the project owner.

## Layout and ownership
- `Assets/Game/Art` contains imported runtime models, materials, textures and shaders.
- `Assets/Game/Animations`, `Audio`, `Prefabs`, `Environments`, `UI` and `VFX` hold reusable assets.
- `Assets/Game/Scripts/Runtime` holds reusable C# types and systems. Put Editor-only code under `Scripts/Editor`.
- `Assets/Game/Data` holds shared authored definitions. Chapter-wide content belongs in `Chapters/Chapter_XX/Local`.
- Every planned `Levels/Level_XX_YY` must contain `Data/`. Keep level-specific configuration there and its scene beside it. Chapter cutscenes belong in `Cutscenes/`.
- Chapters may contain multiple levels or only cutscenes. Remove an unused planning placeholder only with the project owner's direction.

## Unity conventions
Use Unity to create scenes, assets and metadata. Preserve .meta files when moving assets and keep them with their assets in Git. Avoid editing scene YAML or inventing GUIDs. Use reusable prefabs and variants where useful. Create only relevant scene parents and reference shared services through a bootstrap entry point.
Use PascalCase for types and public members, camelCase for locals, and consistent private field names within a file. Match MonoBehaviour and ScriptableObject filenames to their types. Keep authored configuration separate from runtime state and saves. Create ScriptableObject instances only when their types and requirements exist.

## Art handoff
Read Docs/ArtWorkflow.md and the referenced source art. Keep editable Blender files and generated originals outside Assets. Import reviewed game-ready exports into Art, preserve their .meta files, and verify scale, materials and animation in Unity. Record provenance and licenses. Never overwrite source art without explicit direction.

## Tools and verification
Check Unity MCP status and project path before Editor operations. Use it when connected to this project. Check the result in the Editor and report failures accurately. Blender MCP requires a running configured Blender instance. Use read-only status checks before editing a scene. See Docs/ToolIntegration.md.
Run relevant EditMode or PlayMode tests for behavior changes and inspect compilation. Update Docs/ChapterIndex.md and relevant workflow documentation when structure changes.

## Collaboration
Use focused Git branches and review changes before committing. Track assets with their .meta files. Use Git LFS for configured binary formats and ensure collaborators have LFS installed. Do not publish, change remotes or rewrite history without explicit instruction.


