# Project structure

One Unity project contains shared assets under `Assets/Game`. Art contains imported models, materials, textures and shaders. Animations contains clips, controllers, avatars, masks and rigging. Audio, Environments, Prefabs, UI and VFX hold reusable content. Scripts/Runtime groups systems by responsibility and Scripts/Editor is reserved for Editor code. Tests contains planned EditMode and PlayMode test locations.

Chapters/Chapter_01 through Chapter_20 each contain Levels, Cutscenes and Local. Each initial Level_XX_01 has Data, Environment, Gameplay, Characters, Animation, Audio and VFX folders. These are planning placeholders. Create a scene named Level_XX_YY.unity beside Data only when the level is approved.

Shared authored definitions belong in Data. Chapter-wide assets belong in Local. Unique configurations belong in the level's Data folder. Reuse character prefabs from Prefabs/Characters and movement code from Scripts/Runtime/Movement. NPC definitions belong in Data/NPCs and behavior in Scripts/Runtime/AI.

A typical scene can group Environment with Geometry, SetDressing, Lighting, Volumes and Navigation; Actors with PlayerSpawn, NPCs and Creatures; Gameplay with Interactables, Triggers, Objectives, Checkpoints and Transitions; Cinematics with Directors; Audio with Ambience and Emitters; and VFX. Create only groups that are needed. Manage the player through shared systems and initialize global services once through a bootstrap scene or equivalent entry point.

Start with one scene per playable level. Split into additive environment, gameplay or cinematic scenes only when independent loading is useful. Document load order and ownership if you do.

Cutscenes/ holds Unity Timeline assets, directors and scene-specific animation or rendered video and accompanying audio or subtitles. Reuse shared character prefabs and clips. Keep editable Blender cinematics in the art library. See ArtWorkflow.md for import handoff.

The URP template also created Assets/Scenes, Settings and TutorialInfo plus its input actions and readme. These remain template content. Packages and ProjectSettings are managed by Unity.

