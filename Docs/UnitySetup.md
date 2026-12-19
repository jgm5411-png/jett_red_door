# Unity project setup status

The project contains the chapter layout and an Editor utility for creating placeholder scenes. It has not yet been opened and validated in a licensed Unity Editor.

## Open and generate

1. Install or update to a supported Unity 6 Editor patch through Unity Hub. Unity's Pipeline guidance excludes 6000.5.0 through 6000.5.2. Use a compatible newer patch or a supported Unity 6 LTS release. Avoid opening a project with an older Editor than its recorded version.
2. Sign in and activate an eligible Unity license in Unity Hub. Accept the Editor terms if prompted.
3. Open this repository root in Unity. Allow package resolution and asset import to finish.
4. Choose **Jett Red Door > Generate Missing Chapter Placeholders**. This creates a level scene and a cutscene scene with an empty Timeline for each chapter where those files do not already exist. Remove unused placeholders when chapter types are decided.
5. Save and commit the Unity-generated files and their .meta files.

## Unity MCP

Install the Unity Pipeline package using the official Unity CLI's `pipeline install` command against this project after opening a supported Editor. Follow Unity's current [MCP guide](https://docs.unity.com/en-us/unity-cli/replace-mcp-server-unity-cli) for the client connection. Verify the connection by inspecting the running Editor and its scene hierarchy.

The MCP connection and placeholder generation have not been verified in this environment.
