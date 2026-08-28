@echo off
rem Helper: generate the pixel-art materials headlessly via the python commandlet.
rem NOTE: no -nullrhi here on purpose — materials must compile REAL SM6 shaders
rem into their shader maps; under NullRHI the saved map is useless to the game.
"D:\unrealengine\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "D:\glm\two\BuildSim.uproject" -run=pythonscript -script="D:\glm\two\Content\Python\make_pixel_material.py" -unattended -nosplash
exit /b %ERRORLEVEL%
