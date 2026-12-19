# Jett Red Door

A Unity game production repository for 20 chapters, with Blender and 3D AI Studio art sources.

## Start here

1. Create a Unity project in Unity Hub in a separate folder. Choose the Editor version and render pipeline for the game.
2. Merge its `Assets/`, `Packages/` and `ProjectSettings/` into this repository root. Keep the chapter folders already here. Open the root in Unity and let the Editor generate asset metadata.
3. Commit the Editor-generated files and all corresponding `.meta` files. Record the exact Editor version in `ProjectSettings/ProjectVersion.txt`.
4. Install Git LFS before adding large art files. Check the repository's LFS storage and transfer allowances.
5. Read [chapter index](Docs/ChapterIndex.md), [art workflow](Docs/ArtWorkflow.md), and [tool integration](Docs/ToolIntegration.md).

## Structure

- `Assets/Game/Chapters/Chapter_01/ ... Chapter_20/` contains each chapter's Levels and Cutscenes folders.
- `Assets/Game/Art/` contains imported models, materials, and textures.
- `Assets/Game/Environments/` contains reusable environment prefabs and scene pieces.
- `Assets/Game/Prefabs/`, `Scripts/`, `Audio/`, and `UI/` contain shared game content.
- `ArtSource/Blender/` and `ArtSource/3D-AI-Studio/` hold editable source files and original exports outside Unity's import tree.
- `Docs/Chapters/` holds chapter plans. `Tools/` is reserved for shared export tooling.

## Current state

This is a production scaffold. It has no Editor-generated project settings, playable scenes, cinematics, or art assets yet. The 20 chapter types and titles are intentionally unassigned. Create actual scenes and Timeline assets inside Unity so the Editor creates their metadata.

Keep `.meta` files with their assets and move imported assets through Unity. Use branches for chapter work and coordinate edits to shared binary files.
