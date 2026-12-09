# Instala y desinstala el setup.exe en silencio y verifica que no toque archivos ajenos (D-044).
# Uso (en CI o en una maquina descartable): pwsh packaging/probar-setup-windows.ps1 -Setup dist/...-setup.exe
param([Parameter(Mandatory)][string]$Setup)
$ErrorActionPreference = 'Stop'
$Setup = (Resolve-Path $Setup).Path
$base = Join-Path $env:TEMP "nova prueba $PID"
$dir = Join-Path $base 'con espacios'
$ajena = Join-Path $base 'ajena'
$menu = Join-Path $env:APPDATA 'Microsoft\Windows\Start Menu\Programs\PSeInt Nova.lnk'
function Fallo($m) { throw "setup: FALLA, $m" }
function Instalar($destino) {
	(Start-Process $Setup -ArgumentList "/VERYSILENT /SUPPRESSMSGBOXES /NORESTART /DIR=`"$destino`"" -Wait -PassThru).ExitCode
}
function Psc { (Get-ItemProperty 'HKCU:\Software\Classes\.psc' -ErrorAction SilentlyContinue).'(default)' }

New-Item -ItemType Directory -Force $ajena | Out-Null
Set-Content (Join-Path $ajena 'mio.txt') mio
if ((Instalar $ajena) -eq 0) { Fallo 'acepto una carpeta con archivos ajenos' }
if (Test-Path (Join-Path $ajena 'wxPSeInt.exe')) { Fallo 'copio en la carpeta ajena' }

$antes = Psc
if ((Instalar $dir) -ne 0) { Fallo 'no instalo' }
foreach ($f in 'wxPSeInt.exe', 'nova-paquete', 'nova-archivos.txt', 'unins000.exe') {
	if (-not (Test-Path (Join-Path $dir $f))) { Fallo "falta $f" }
}
if (-not (Test-Path $menu)) { Fallo 'falta el acceso del menu Inicio' }
if ((Psc) -ne $antes) { Fallo 'asocio .psc sin pedirlo' }
if ((Instalar $dir) -ne 0) { Fallo 'no reinstalo encima' }

foreach ($f in 'mio.psc', 'ejemplos\mio.psc', 'nuevo.dll', 'x.nova-old', 'help\x.nova-old') { Set-Content (Join-Path $dir $f) y }
Set-Content (Join-Path $base 'fuera') y
Add-Content (Join-Path $dir 'nova-archivos.txt') @('nuevo.dll', '../fuera', 'enlazada/mio.txt') # como tras actualizar
New-Item -ItemType Junction -Path (Join-Path $dir 'enlazada') -Target $ajena | Out-Null
Start-Process (Join-Path $dir 'unins000.exe') -ArgumentList '/VERYSILENT /SUPPRESSMSGBOXES /NORESTART' -Wait
for ($i = 0; $i -lt 60 -and (Test-Path (Join-Path $dir 'unins000.exe')); $i++) { Start-Sleep 1 }
foreach ($f in 'wxPSeInt.exe', 'nova-paquete', 'nuevo.dll', 'x.nova-old', 'help', 'unins000.exe') {
	if (Test-Path (Join-Path $dir $f)) { Fallo "quedo $f" }
}
foreach ($f in 'mio.psc', 'ejemplos\mio.psc') { if (-not (Test-Path (Join-Path $dir $f))) { Fallo "borro $f" } }
if (-not (Test-Path (Join-Path $base 'fuera'))) { Fallo 'borro fuera de la carpeta' }
if (Test-Path $menu) { Fallo 'quedo el acceso del menu Inicio' }
if (-not (Test-Path (Join-Path $ajena 'mio.txt'))) { Fallo 'borro a traves de un enlace' }
[IO.Directory]::Delete((Join-Path $dir 'enlazada'))
Remove-Item -Recurse -Force $base
Write-Host 'setup: ok'
