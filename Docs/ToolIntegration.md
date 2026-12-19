# Blender and Unity integration

MCP tools operate the applications on your computer. The repository holds the source files and runtime assets that connect the workflows.

## Unity

Open the repository root in Unity after adding Editor-generated project files. Use Visible Meta Files and text serialization for Unity assets where available. Unity documents its CLI-based MCP route at https://docs.unity.com/en-us/unity-cli/replace-mcp-server-unity-cli . Check compatibility with your installed Editor and client before configuring it.

## Blender

Select a Blender MCP implementation compatible with your Blender version and client. Follow its installation instructions. Point Blender and Unity at the same repository checkout. Save working files under ArtSource/Blender and export runtime files into Assets/Game.

## 3D AI Studio

Download generated assets into ArtSource/3D-AI-Studio. Review the source and license, then use Blender for cleanup if needed. Follow ArtWorkflow.md for export and import.

## Handoff

Work on a chapter branch. Save the source, export the runtime asset, let Unity import it, and verify it in the target scene. Commit source and runtime changes with Unity metadata. Keep machine-specific MCP configuration in your local client settings.

No MCP server is installed or connected by this repository.
