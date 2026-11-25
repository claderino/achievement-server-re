@echo off
rem start.bat - launch the reconstructed AchievementDaemon with a console
rem (the daemon requires GetConsoleWindow() != NULL; console_launch allocates one).
rem Usage: start.bat [--conf=<config-dir>]
cd /d "%~dp0"
if "%~1"=="" (
  console_launch.exe "%~dp0AchievementDaemon.exe" --text --conf="%~dp0"
) else (
  console_launch.exe "%~dp0AchievementDaemon.exe" --text %*
)
