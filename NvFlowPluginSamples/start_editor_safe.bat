@echo off
REM Launch UE4 Editor with disabled online features to avoid HTTP crashes
cd /d "E:\UnrealEngineBuilds\UE4-GameWorks-4.19.2\Engine\Binaries\Win64"
start "" "UE4Editor.exe" "E:\UnrealEngineBuilds\UE4-GameWorks-4.19.2\NvFlowPluginSamples\NvFlowPluginSamples.uproject" -DisableAllScreenMessages -NoVerifyGC -NoSteam
