@echo off
cd /d C:\serverside_re\achievement\run
C:\serverside_re\achievement\AchievementDaemon\build\AchievementDaemon.exe --text --conf=C:\serverside_re\achievement\run\config > console.txt 2>&1
echo exit=%ERRORLEVEL% >> console.txt
