# 一键上传到 GitHub（需先完成 gh auth login）
$ErrorActionPreference = "Stop"
$git = "C:\Program Files\Git\bin\git.exe"
$gh  = "C:\Program Files\GitHub CLI\gh.exe"
$root = $PSScriptRoot

Set-Location $root

& $gh auth status 2>$null
if ($LASTEXITCODE -ne 0) {
    Write-Host "请先登录 GitHub（浏览器会打开）：" -ForegroundColor Yellow
    & $gh auth login --hostname github.com --git-protocol https --web
}

$remoteUrl = "https://github.com/zcx-666666-zcx/shiyanzuoye.git"
$existing = & $git remote get-url origin 2>$null
if (-not $existing) {
    & $git remote add origin $remoteUrl
} elseif ($existing -ne $remoteUrl) {
    & $git remote set-url origin $remoteUrl
}
Write-Host "推送到 $remoteUrl ..."
& $git push -u origin main

Write-Host "完成。仓库地址：" -ForegroundColor Green
& $gh repo view --web 2>$null
& $gh repo view --json url -q .url
