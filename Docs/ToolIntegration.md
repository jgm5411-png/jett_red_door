# Tool integration

## Unity

Open the repository root using the pinned Editor version. Check the Unity MCP project path, Editor version, active scene and console status before editing. Verify asset database access with a read-only query. Unity generates asset metadata.

## Blender

Start the intended Blender instance with its configured MCP addon and verify a read-only scene query. The Blender 5.1 Lab addon supports a background MCP process. Load the intended source file before editing. Keep source files outside the Unity import tree.

## Codex

Use the locally configured integrations. Restart Codex if its tool inventory does not reflect configuration changes. Keep credentials and machine-specific paths outside the repository.
