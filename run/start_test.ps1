$run = 'C:\serverside_re\achievement\run'
$exe = 'C:\serverside_re\achievement\AchievementDaemon\build\AchievementDaemon.exe'
$launch = 'C:\serverside_re\achievement\tests\e2e\console_launch.exe'
Remove-Item "$run\direct_err.txt", "$run\direct_out.txt" -ErrorAction SilentlyContinue
$arg = '"' + $exe + '" --text --conf=' + $run + '\config'
Start-Process -FilePath $launch -ArgumentList $arg -WorkingDirectory $run -WindowStyle Hidden -RedirectStandardError "$run\direct_err.txt" -RedirectStandardOutput "$run\direct_out.txt"
Start-Sleep -Seconds 10
Get-Process -Name AchievementDaemon -ErrorAction SilentlyContinue | ForEach-Object { "pid={0} responding={1}" -f $_.Id, $_.Responding }
Write-Output '--- direct_err.txt ---'
Get-Content "$run\direct_err.txt" -ErrorAction SilentlyContinue | ForEach-Object { if ($_.Length -gt 200) { $_.Substring(0,200) } else { $_ } } | Select-Object -First 40
Write-Output '--- direct_out.txt ---'
Get-Content "$run\direct_out.txt" -ErrorAction SilentlyContinue | Select-Object -First 10
Get-NetTCPConnection -State Listen -ErrorAction SilentlyContinue | Where-Object { $_.LocalPort -in 22300,32300 } | ForEach-Object { "listening :{0} pid={1}" -f $_.LocalPort, $_.OwningProcess }
