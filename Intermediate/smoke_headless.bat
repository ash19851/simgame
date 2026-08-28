@echo off
rem Helper: run the sim.smoke scripted test headlessly. Exit code: 0 = PASS, 7 = FAIL.
rem Fingerprint lines land in D:\glm\two\Saved\Logs\BuildSim.log (search for "SMOKE").
"D:\unrealengine\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe" "D:\glm\two\BuildSim.uproject" -game -nullrhi -unattended -nosplash -ExecCmds="sim.smoke quit" -log
exit /b %ERRORLEVEL%
