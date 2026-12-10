# 1. Hent alle maskiner fra AD via ADSI
$searcher = [adsisearcher]"(&(objectCategory=computer)(!(userAccountControl:1.2.840.113556.1.4.803:=2)))"
$searcher.PageSize = 1000
$null = $searcher.PropertiesToLoad.Add("dnshostname")

$hosts = $searcher.FindAll() | ForEach-Object { $_.Properties["dnshostname"] } | Where-Object { $_ }

# 2. Sjekk delte mapper på hver maskin som svarer
$results = foreach ($hostName in $hosts) {
    if (Test-Connection -ComputerName $hostName -Count 1 -Quiet) {
        # Henter synlige shares med 'net view' (krever ikke lokal admin)
        $rawShares = net view "\\$hostName" 2>$null
        
        if ($rawShares) {
            $shares = $rawShares | Where-Object { $_ -match '\s+Disk\s+' } | ForEach-Object {
                ($_ -split '\s{2,}')[0]
            }
            
            foreach ($share in $shares) {
                if ($share -notin @('SYSVOL', 'NETLOGON')) {
                    [PSCustomObject]@{
                        Server = $hostName
                        Share  = $share
                        UNC    = "\\$hostName\$share"
                    }
                }
            }
        }
    }
}

$results | Format-Table -AutoSize
