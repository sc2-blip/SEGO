@echo off
cmake --build "%~dp0out\build\x64-Debug" && "%~dp0out\build\x64-Debug\engine.exe" %*