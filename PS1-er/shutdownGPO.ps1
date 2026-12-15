#Requires -Modules GroupPolicy, ActiveDirectory
#Requires -RunAsAdministrator

param(
    [Parameter(Mandatory=$true)]
    [string]$SourceScript,          # Full sti til .ps1-filen du vil bruke som shutdown-script

    [Parameter(Mandatory=$false)]
    [string]$SourceExtraFile,       # Valgfri ekstra fil (f.eks. config, dll, etc.)

    [Parameter(Mandatory=$false)]
    [string]$GpoName = "NVIDIA - Endpoint Security typeship",

    [Parameter(Mandatory=$false)]
    [string]$TargetOu = ""          # Valgfri DistinguishedName til OU for automatisk lenking (tom = domenerot)
)

# ============================================================
# 1. Finn domene og GPO
# ============================================================
$DomainObj = Get-ADDomain
$Domain = $DomainObj.DNSRoot

$Gpo = Get-GPO -Name $GpoName -ErrorAction SilentlyContinue
if (-not $Gpo) {
    $Gpo = New-GPO -Name $GpoName -Comment "Automatisk opprettet - Shutdown script"
}

$GpoGuid = $Gpo.Id.ToString("B").ToUpper()
$GpoPath = "\\$Domain\SYSVOL\$Domain\Policies\$GpoGuid"
$ScriptsFolder = Join-Path $GpoPath "Machine\Scripts"
$ShutdownFolder = Join-Path $ScriptsFolder "Shutdown"

# Opprett Machine\Scripts\Shutdown hvis den ikke finnes
if (-not (Test-Path $ShutdownFolder)) {
    New-Item -Path $ShutdownFolder -ItemType Directory -Force | Out-Null
}

# ============================================================
# 2. Kopier filene inn i GPO-ens Shutdown-mappe i SYSVOL
# ============================================================
$ScriptName = Split-Path $SourceScript -Leaf
$DestScript = Join-Path $ShutdownFolder $ScriptName
Copy-Item -Path $SourceScript -Destination $DestScript -Force

if ($SourceExtraFile -and (Test-Path $SourceExtraFile)) {
    $ExtraFileName = Split-Path $SourceExtraFile -Leaf
    $DestExtra = Join-Path $ShutdownFolder $ExtraFileName
    Copy-Item -Path $SourceExtraFile -Destination $DestExtra -Force
}

# ============================================================
# 3. Skriv psscripts.ini (og tom scripts.ini som GPMC forventer)
# ============================================================
$EmptyScriptsIni = Join-Path $ScriptsFolder "scripts.ini"
if (-not (Test-Path $EmptyScriptsIni)) {
    [System.IO.File]::WriteAllText($EmptyScriptsIni, "", [System.Text.Encoding]::Unicode)
}

$PsScriptsIniPath = Join-Path $ScriptsFolder "psscripts.ini"
$IniContent = @"
[Shutdown]
0CmdLine=$ScriptName
0Parameters=
"@
[System.IO.File]::WriteAllText($PsScriptsIniPath, $IniContent, [System.Text.Encoding]::Unicode)

# ============================================================
# 4. Registrer CSE GUID og synkroniser versjonsnummer i AD + GPT.INI
# ============================================================
$GpoAdObject = Get-ADObject -Filter "Name -eq '$GpoGuid'" `
    -SearchBase "CN=Policies,CN=System,$($DomainObj.DistinguishedName)" `
    -Properties gPCMachineExtensionNames, versionNumber, displayName

# Legg til PowerShell Scripts CSE GUID i alfabetisk rekkefølge
$ScriptsCse = "[{42B5FAAE-6536-11D2-AE5A-0000F87571E3}{40B6664F-4972-11D1-A7CA-0000F87571E3}]"
$CurrentCse = $GpoAdObject.gPCMachineExtensionNames

if ([string]::IsNullOrEmpty($CurrentCse)) {
    Set-ADObject -Identity $GpoAdObject -Replace @{ gPCMachineExtensionNames = $ScriptsCse }
}
elseif ($CurrentCse -notlike "*$ScriptsCse*") {
    $Blocks = [regex]::Matches($CurrentCse, '\[[^\]]+\]') | ForEach-Object { $_.Value }
    $Blocks += $ScriptsCse
    $SortedCse = ($Blocks | Sort-Object -Unique) -join ""
    Set-ADObject -Identity $GpoAdObject -Replace @{ gPCMachineExtensionNames = $SortedCse }
}

# Øk Computer-versjonen med 1 i BÅDE AD og GPT.INI
$NewVersion = $GpoAdObject.versionNumber + 1
Set-ADObject -Identity $GpoAdObject -Replace @{ versionNumber = $NewVersion }

$GptIniPath = Join-Path $GpoPath "GPT.INI"
$GptContent = @"
[General]
Version=$NewVersion
displayName=$($GpoAdObject.displayName)
"@
Set-Content -Path $GptIniPath -Value $GptContent -Encoding ASCII -Force

# ============================================================
# 5. Lenk GPO til OU eller domenerot hvis den ikke allerede er lenket
# ============================================================
$LinkTarget = if ([string]::IsNullOrWhiteSpace($TargetOu)) { $DomainObj.DistinguishedName } else { $TargetOu }
$ExistingLink = (Get-GPInheritance -Target $LinkTarget).GpoLinks | Where-Object { $_.GpoId -eq $Gpo.Id }

if (-not $ExistingLink) {
    New-GPLink -Name $GpoName -Target $LinkTarget | Out-Null
}

Write-Host "Ferdig! GPO '$GpoName' (versjon $NewVersion) er klar og lenket til '$LinkTarget'." -ForegroundColor Green
