# Project Blu

A single Unity project for a planned 20-chapter game. Open the repository root in Unity Hub using the Editor pinned in ProjectSettings/ProjectVersion.txt. The project uses URP.

Start with [ProjectStructure](Docs/ProjectStructure.md), [ChapterIndex](Docs/ChapterIndex.md), and [ArtWorkflow](Docs/ArtWorkflow.md).

The project owner maintains the authoritative story manuscript and Canva style reference separately. Consult those sources for story flow and asset design. Editable source art remains outside the Unity import tree.

## Next level

Choose an unused chapter and level ID. Create Assets/Game/Chapters/Chapter_XX/Levels/Level_XX_YY/Data/ and the relevant local content folders. Create and save the scene in Unity beside Data. Use [LevelTemplate](Docs/LevelTemplate.md), add relevant scene parents and update the chapter index. The initial 01 level in each chapter is a planning placeholder.

The URP template's SampleScene and Settings remain in their original locations. They are template content. No production levels or models have been added.
