$engine = "C:\Users\jayme\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe"
$project = Join-Path $PSScriptRoot "ProjectBlu.uproject"
Start-Process -FilePath $engine -ArgumentList @("`"$project`"", "-ModelContextProtocolPort=8001", "-ModelContextProtocolStartServer")
