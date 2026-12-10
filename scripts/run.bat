@echo off
cd /d "%~dp0.."
if not exist build mkdir build
cd build
cmake ..
if errorlevel 1 exit /b %errorlevel%
for %%f in (*.slnx *.sln) do (
    start "" "%%f"
    exit /b 0
)
echo Solution file not found
exit /b 1
