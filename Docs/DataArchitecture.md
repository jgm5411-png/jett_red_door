# Data architecture

Shared authored definitions live in Assets/Game/Data. For example, a future CharacterDefinition ScriptableObject could describe a reusable character and reference a prefab, with instances under Data/Characters. An NPC archetype could live under Data/NPCs.

Chapter-specific definitions shared by several levels belong in Chapters/Chapter_XX/Local. A future chapter atmosphere preset could be stored there.

Unique level configuration belongs in Chapters/Chapter_XX/Levels/Level_XX_YY/Data. A future LevelConfig could reference objectives, spawn definitions, environment settings, cutscenes and transition IDs. Create these types and assets only when requirements exist.

Treat authored ScriptableObjects as configuration. Store mutable session state in runtime objects and persist player progress in a separate save format. Use stable IDs for saved references and resolve them against authored definitions when loading.

