# 把当前文件夹（含子文件夹）里的 Shift-JIS 源代码全部转换为 UTF-8（带 BOM）
# 用法：把本文件放进项目文件夹 → 右键 →「使用 PowerShell 运行」

$root = $PSScriptRoot
$extensions = @('.cpp', '.h', '.hpp', '.c', '.cc', '.cxx', '.inl')
$skipDirs = @('.vs', '.git', 'x64', 'x86', 'Debug', 'Release', 'ARM64')

$sjis      = [System.Text.Encoding]::GetEncoding(932)
$utf8Check = New-Object System.Text.UTF8Encoding($false, $true)  # 遇到非法字节会报错，用来判断是否已是 UTF-8
$utf8Bom   = New-Object System.Text.UTF8Encoding($true)

$stamp     = Get-Date -Format 'yyyyMMdd_HHmmss'
$backupDir = Join-Path (Split-Path $root -Parent) ((Split-Path $root -Leaf) + "_backup_$stamp")

$converted = 0; $skipped = 0

Get-ChildItem -Path $root -Recurse -File | Where-Object {
    $extensions -contains $_.Extension.ToLower()
} | Where-Object {
    $rel = $_.FullName.Substring($root.Length).TrimStart('\')
    $parts = $rel.Split('\')
    -not ($parts[0..($parts.Length - 2)] | Where-Object { $skipDirs -contains $_ })
} | ForEach-Object {
    $file  = $_.FullName
    $rel   = $file.Substring($root.Length).TrimStart('\')
    $bytes = [System.IO.File]::ReadAllBytes($file)

    # 已经是 UTF-8 带 BOM → 跳过
    if ($bytes.Length -ge 3 -and $bytes[0] -eq 0xEF -and $bytes[1] -eq 0xBB -and $bytes[2] -eq 0xBF) {
        $skipped++; return
    }

    # 能按 UTF-8 正确解码（包括纯英文文件）→ 只补上 BOM，不改内容
    $isUtf8 = $true
    try { $text = $utf8Check.GetString($bytes) } catch { $isUtf8 = $false }

    if (-not $isUtf8) {
        $text = $sjis.GetString($bytes)
    }

    # 备份原文件
    $dest = Join-Path $backupDir $rel
    New-Item -ItemType Directory -Force -Path (Split-Path $dest -Parent) | Out-Null
    Copy-Item -LiteralPath $file -Destination $dest

    [System.IO.File]::WriteAllText($file, $text, $utf8Bom)
    $converted++
    if ($isUtf8) { Write-Host "[已是UTF-8, 补BOM] $rel" -ForegroundColor DarkGray }
    else         { Write-Host "[Shift-JIS -> UTF-8] $rel" -ForegroundColor Green }
}

Write-Host ""
Write-Host "完成：转换 $converted 个文件，跳过 $skipped 个（已是 UTF-8 带 BOM）。" -ForegroundColor Cyan
if ($converted -gt 0) { Write-Host "原文件备份在：$backupDir" -ForegroundColor Cyan }
Write-Host ""
Read-Host "按回车键关闭"
