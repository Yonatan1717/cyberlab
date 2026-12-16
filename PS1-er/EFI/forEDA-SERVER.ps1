$partition = Get-Partition -DiskNumber 0 -PartitionNumber 2
if (-not $partition.DriveLetter) {
    Set-Partition -DiskNumber 0 -PartitionNumber 2 -NewDriveLetter G
    $letter = "G:"
} else {
    $letter = $partition.DriveLetter + ":"
}

Copy-Item -Path .\boot_hello_text.efi -Destination $letter\EFI\boot\bootx64.efi
Copy-Item -Path .\boot_hello_text.efi -Destination $letter\EFI\Microsoft\Boot\bootmgfw.efi