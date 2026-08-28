@echo off
rem Helper: rebuild BuildSimEditor from WSL (editor must be closed).
"D:\unrealengine\UE_5.8\Engine\Build\BatchFiles\Build.bat" BuildSimEditor Win64 Development -Project="D:\glm\two\BuildSim.uproject" -WaitMutex -NoHotReload
exit /b %ERRORLEVEL%
