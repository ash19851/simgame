@echo off
rem Helper: run the sim.smoke scripted test with a real-RHI screenshot pass
rem (a window flashes briefly on the desktop; do NOT use -nullrhi here).
rem -sm6 is REQUIRED: the default -game path picks Feature Level SM5 and
rem material-instance tints silently render as mesh-default grey under it.
rem Exit code: 0 = PASS, 7 = FAIL. Screenshot lands under D:\glm\two\Saved\Screenshots.
"D:\unrealengine\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe" "D:\glm\two\BuildSim.uproject" -game -windowed -ResX=1280 -ResY=720 -unattended -nosplash -sm6 -ExecCmds="sim.smoke shot quit" -log
exit /b %ERRORLEVEL%
