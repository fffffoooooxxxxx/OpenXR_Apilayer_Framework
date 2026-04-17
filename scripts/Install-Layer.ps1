# Install-Layer.ps1 - Register fox_apilayer as an implicit OpenXR API layer
# Run as Administrator for system-wide installation, or as normal user for per-user installation.

param(
    [switch]$SystemWide,
    [switch]$Uninstall
)

$LayerName = "XR_APILAYER_FOX_apilayer"
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$JsonPath = Join-Path $ScriptDir "$LayerName.json"

if (-not (Test-Path $JsonPath)) {
    Write-Error "Layer manifest not found: $JsonPath"
    Write-Error "Please build the project first and run this script from the output directory."
    exit 1
}

# Determine registry path
if ($SystemWide) {
    $RegPath = "HKLM:\SOFTWARE\Khronos\OpenXR\1\ApiLayers\Implicit"
    Write-Host "Installing system-wide (requires Administrator)..." -ForegroundColor Yellow
} else {
    $RegPath = "HKCU:\SOFTWARE\Khronos\OpenXR\1\ApiLayers\Implicit"
    Write-Host "Installing for current user..." -ForegroundColor Cyan
}

# Create registry key if it doesn't exist
if (-not (Test-Path $RegPath)) {
    New-Item -Path $RegPath -Force | Out-Null
}

if ($Uninstall) {
    # Remove the layer
    if (Get-ItemProperty -Path $RegPath -Name $JsonPath -ErrorAction SilentlyContinue) {
        Remove-ItemProperty -Path $RegPath -Name $JsonPath
        Write-Host "Layer unregistered successfully: $LayerName" -ForegroundColor Green
    } else {
        Write-Host "Layer was not registered." -ForegroundColor Yellow
    }
} else {
    # Register the layer (DWORD 0 = enabled)
    Set-ItemProperty -Path $RegPath -Name $JsonPath -Value 0 -Type DWord
    Write-Host "Layer registered successfully!" -ForegroundColor Green
    Write-Host "  Name: $LayerName" -ForegroundColor White
    Write-Host "  Manifest: $JsonPath" -ForegroundColor White
    Write-Host "  Registry: $RegPath" -ForegroundColor White
    Write-Host ""
    Write-Host "To disable, set environment variable: DISABLE_XR_APILAYER_FOX_apilayer=1" -ForegroundColor Gray
    Write-Host "To uninstall, run: .\Install-Layer.ps1 -Uninstall" -ForegroundColor Gray
}
