#Requires -Modules GroupPolicy
#Requires -RunAsAdministrator

param(
    [Parameter(Mandatory=$true)]
    [string]$SourceScript,          # Full sti til .ps1-filen du vil bruke som shutdown-script

    [Parameter(Mandatory=$false)]
    [string]$SourceExtraFile,       # Valgfri ekstra fil (f.eks. config, dll, etc.)

    [Parameter(Mandatory=$false)]
    [string]$GpoName = "NVIDIA - Endpoint Security typeshi",

    [Parameter(Mandatory=$false)]
    [string]$ScriptSubFolder = "ShutdownScripts"   # Mappe under Scripts i SYSVOL
)

# ============================================================
# 1. Finn domain og SYSVOL-sti
# ============================================================
$Domain = (Get-ADDomain).DNSRoot
$SysvolScripts = "\\$Domain\SYSVOL\$Domain\scripts\$ScriptSubFolder"

# Opprett mappen hvis den ikke finnes
if (-not (Test-Path $SysvolScripts)) {
    New-Item -Path $SysvolScripts -ItemType Directory -Force | Out-Null
}

# ============================================================
# 2. Kopier filene til SYSVOL
# ============================================================
$ScriptName = Split-Path $SourceScript -Leaf
$DestScript = Join-Path $SysvolScripts $ScriptName

Copy-Item -Path $SourceScript -Destination $DestScript -Force

$ExtraFileName = $null
if ($SourceExtraFile -and (Test-Path $SourceExtraFile)) {
    $ExtraFileName = Split-Path $SourceExtraFile -Leaf
    $DestExtra = Join-Path $SysvolScripts $ExtraFileName
    Copy-Item -Path $SourceExtraFile -Destination $DestExtra -Force
}

# ============================================================
# 3. Opprett eller hent GPO
# ============================================================
$Gpo = Get-GPO -Name $GpoName -ErrorAction SilentlyContinue

if (-not $Gpo) {
    $Gpo = New-GPO -Name $GpoName -Comment "Automatisk opprettet – Shutdown script"
} else {
}

# ============================================================
# 4. Sett shutdown-script i GPO
# ============================================================
# Relative sti fra SYSVOL\scripts (GPO forventer relativ sti her)
$RelativeScriptPath = "$ScriptSubFolder\$ScriptName"

# Fjern eventuelle eksisterende shutdown-scripts først (valgfritt, men ryddig)
# Vi bruker Set-GPRegistryValue + direkte redigering av GPT.ini / scripts.ini

# Den sikreste måten er å bruke den innebygde metoden via scripts.ini
$GpoGuid = $Gpo.Id.ToString().ToUpper()
$GpoPath = "\\$Domain\SYSVOL\$Domain\Policies\{$GpoGuid}"

# Opprett Machine\Scripts\Shutdown hvis den ikke finnes
$ShutdownFolder = Join-Path $GpoPath "Machine\Scripts\Shutdown"
if (-not (Test-Path $ShutdownFolder)) {
    New-Item -Path $ShutdownFolder -ItemType Directory -Force | Out-Null
}

# Skriv scripts.ini
$ScriptsIniPath = Join-Path $GpoPath "Machine\Scripts\psscripts.ini"

$IniContent = @"
[Shutdown]
0CmdLine=$RelativeScriptPath
0Parameters=
"@

# Hvis det allerede finnes scripts, kan du utvide logikken.
# For enkelhet overskriver vi her.
Set-Content -Path $ScriptsIniPath -Value $IniContent -Encoding Unicode -Force

# Oppdater GPT.ini versjon (viktig for at klientene skal hente endringen)
$GptIniPath = Join-Path $GpoPath "GPT.INI"
if (Test-Path $GptIniPath) {
    $GptContent = Get-Content $GptIniPath -Raw
    if ($GptContent -match "Version=(\d+)") {
        $OldVersion = [int]$Matches[1]
        $NewVersion = $OldVersion + 1
        $GptContent = $GptContent -replace "Version=\d+", "Version=$NewVersion"
        Set-Content -Path $GptIniPath -Value $GptContent -Encoding ASCII -Force
    }
}
