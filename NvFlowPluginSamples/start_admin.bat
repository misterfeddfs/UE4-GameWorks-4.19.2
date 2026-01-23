@echo off
REM Start UE4 Editor as Administrator
cd /d "E:\UnrealEngineBuilds\UE4-GameWorks-4.19.2\Engine\Binaries\Win64"
powershell -Command "Start-Process 'UE4Editor.exe' -ArgumentList 'E:\UnrealEngineBuilds\UE4-GameWorks-4.19.2\NvFlowPluginSamples\NvFlowPluginSamples.uproject' -Verb RunAs"
