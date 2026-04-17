# Uninstall-Layer.ps1 - Unregister fox_apilayer from OpenXR API layers

param(
    [switch]$SystemWide
)

$LayerName = "XR_APILAYER_FOX_apilayer"
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$JsonPath = Join-Path $ScriptDir "$LayerName.json"

$removed = $false

# Try user-level
$UserRegPath = "HKCU:\SOFTWARE\Khronos\OpenXR\1\ApiLayers\Implicit"
if (Test-Path $UserRegPath) {
    $props = Get-ItemProperty -Path $UserRegPath -ErrorAction SilentlyContinue
    if ($props.PSObject.Properties.Name -contains $JsonPath) {
        Remove-ItemProperty -Path $UserRegPath -Name $JsonPath
        Write-Host "Removed user-level registration." -ForegroundColor Green
        $removed = $true
    }
}

# Try system-level
if ($SystemWide) {
    $SysRegPath = "HKLM:\SOFTWARE\Khronos\OpenXR\1\ApiLayers\Implicit"
    if (Test-Path $SysRegPath) {
        $props = Get-ItemProperty -Path $SysRegPath -ErrorAction SilentlyContinue
        if ($props.PSObject.Properties.Name -contains $JsonPath) {
            Remove-ItemProperty -Path $SysRegPath -Name $JsonPath
            Write-Host "Removed system-level registration." -ForegroundColor Green
            $removed = $true
        }
    }
}

if (-not $removed) {
    Write-Host "Layer was not registered." -ForegroundColor Yellow
} else {
    Write-Host "Layer $LayerName uninstalled successfully." -ForegroundColor Green
}
