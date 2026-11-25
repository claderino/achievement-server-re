$run = 'C:\serverside_re\achievement\run'
Get-Process -Name AchievementDaemon -ErrorAction SilentlyContinue | ForEach-Object { "pid={0} responding={1}" -f $_.Id, $_.Responding }
Write-Output '--- err tail ---'
Get-Content "$run\direct_err.txt" -ErrorAction SilentlyContinue | Select-Object -Last 30 | ForEach-Object { if ($_.Length -gt 200) { $_.Substring(0,200) } else { $_ } }
Write-Output '--- listeners ---'
Get-NetTCPConnection -State Listen -ErrorAction SilentlyContinue | Where-Object { $_.LocalPort -in 22300,32300 } | ForEach-Object { "listening :{0} pid={1}" -f $_.LocalPort, $_.OwningProcess }
Write-Output '--- log files ---'
Get-ChildItem -Recurse "$run\log" -File -ErrorAction SilentlyContinue | ForEach-Object { "{0,10} {1}" -f $_.Length, $_.FullName.Replace("$run\",'') }
