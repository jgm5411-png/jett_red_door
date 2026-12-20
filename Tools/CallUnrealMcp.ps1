param(
    [Parameter(Mandatory=$true)][string]$Toolset,
    [Parameter(Mandatory=$true)][string]$Tool,
    [hashtable]$Arguments = @{}
)
$ErrorActionPreference = "Stop"
$uri = "http://127.0.0.1:8001/mcp"
$headers = @{ Accept = "application/json, text/event-stream" }
function Send-McpRequest($Body) {
    Invoke-WebRequest -Uri $uri -Method Post -Headers $headers -ContentType "application/json" -Body ($Body | ConvertTo-Json -Depth 20 -Compress) -TimeoutSec 90 -UseBasicParsing
}
$init = Send-McpRequest @{ jsonrpc="2.0"; id=1; method="initialize"; params=@{ protocolVersion="2025-11-25"; capabilities=@{}; clientInfo=@{name="ProjectBlu";version="1.0"} } }
$headers["Mcp-Session-Id"] = [string]$init.Headers["Mcp-Session-Id"][0]
$headers["MCP-Protocol-Version"] = "2025-11-25"
$null = Send-McpRequest @{ jsonrpc="2.0"; method="notifications/initialized" }
$result = Send-McpRequest @{ jsonrpc="2.0"; id=2; method="tools/call"; params=@{ name="call_tool"; arguments=@{toolset_name=$Toolset;tool_name=$Tool;arguments=$Arguments} } }
$result.Content
