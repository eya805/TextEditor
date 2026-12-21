@echo off
cd /d "%~dp0"
cmake -S . -B build || goto error
cmake --build build --config Debug --target server || goto error
if exist build\Debug\server.exe (
  build\Debug\server.exe
) else (
  build\server.exe
)
:error
pause
