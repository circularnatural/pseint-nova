# Genera iconos planos para la barra de herramientas de PSeInt en una COPIA de la carpeta imgs.
# Los originales de Program Files no se modifican.
Add-Type -AssemblyName System.Drawing
$origen  = "C:\Program Files (x86)\PSeInt\imgs"
$destino = Join-Path $env:USERPROFILE "pseint\imgs-modernos"
if (-not (Test-Path $destino)) { Copy-Item $origen $destino -Recurse }

$tinta = "#334155"; $azul = "#2563EB"; $verde = "#16A34A"; $rojo = "#DC2626"; $ambar = "#F59E0B"; $blanco = "#FFFFFF"

function Get-Color($hex) { [Drawing.ColorTranslator]::FromHtml($hex) }
function New-Pen($c, $w = 2) {
    $p = New-Object Drawing.Pen (Get-Color $c), $w
    $p.StartCap = 'Round'; $p.EndCap = 'Round'; $p.LineJoin = 'Round'; $p
}
function Get-Points([double[]]$v) {
    $l = for ($i = 0; $i -lt $v.Count; $i += 2) { New-Object Drawing.PointF $v[$i], $v[$i + 1] }
    , [Drawing.PointF[]]$l
}
# Todas las coordenadas usan una grilla de 24 x 24
function Add-Line($c, [double[]]$v, $w = 2) { $g.DrawLines((New-Pen $c $w), (Get-Points $v)) }
function Add-Shape($c, [double[]]$v, $w = 2) { $g.DrawPolygon((New-Pen $c $w), (Get-Points $v)) }
function Add-Fill($c, [double[]]$v) {
    $pts = Get-Points $v
    $g.FillPolygon((New-Object Drawing.SolidBrush (Get-Color $c)), $pts)
    $g.DrawPolygon((New-Pen $c 1.5), $pts)
}
function Add-Circle($c, $x, $y, $r, $w = 2) { $g.DrawEllipse((New-Pen $c $w), [single]($x - $r), [single]($y - $r), [single](2 * $r), [single](2 * $r)) }
function Add-Dot($c, $x, $y, $r) { $g.FillEllipse((New-Object Drawing.SolidBrush (Get-Color $c)), [single]($x - $r), [single]($y - $r), [single](2 * $r), [single](2 * $r)) }
function Add-Arc($c, $x, $y, $r, $desde, $barrido) { $g.DrawArc((New-Pen $c), [single]($x - $r), [single]($y - $r), [single](2 * $r), [single](2 * $r), [single]$desde, [single]$barrido) }
function Add-Disk { Add-Shape $tinta @(4,4, 16,4, 20,8, 20,20, 4,20); Add-Line $tinta @(8,4, 8,9, 15,9, 15,4); Add-Line $tinta @(7,20, 7,13, 17,13, 17,20) }
function Add-Lens { Add-Circle $tinta 10 10 6; Add-Line $tinta @(14.5,14.5, 20,20) 2.5 }

$iconos = [ordered]@{
    nuevo        = { Add-Shape $tinta @(6,3, 14,3, 19,8, 19,21, 6,21); Add-Line $tinta @(14,3, 14,8, 19,8); Add-Line $azul @(9,15, 16,15); Add-Line $azul @(12.5,11.5, 12.5,18.5) }
    abrir        = { Add-Shape $ambar @(3,6, 9,6, 11,8, 20,8, 20,19, 3,19); Add-Line $ambar @(3,11, 20,11) }
    guardar      = { Add-Disk }
    guardar_como = { Add-Disk; Add-Dot $blanco 18 18 5.5; Add-Line $azul @(15,21, 16,17.5, 20.5,13, 22.5,15, 18.5,20, 15,21) 1.8 }
    deshacer     = { Add-Line $azul @(9,5, 4,10, 9,15); Add-Line $azul @(4,10, 14,10); Add-Arc $azul 14 15 5 -90 180; Add-Line $azul @(14,20, 10,20) }
    rehacer      = { Add-Line $azul @(15,5, 20,10, 15,15); Add-Line $azul @(20,10, 10,10); Add-Arc $azul 10 15 5 90 180; Add-Line $azul @(10,20, 14,20) }
    cortar       = { Add-Circle $tinta 6.5 18 3; Add-Circle $tinta 17.5 18 3; Add-Line $tinta @(8.5,15.8, 17,4); Add-Line $tinta @(15.5,15.8, 7,4) }
    copiar       = { Add-Shape $tinta @(9,8, 20,8, 20,21, 9,21); Add-Line $tinta @(5,16, 4,16, 4,3, 15,3, 15,4.5) }
    pegar        = { Add-Line $tinta @(9,5, 5,5, 5,21, 19,21, 19,5, 15,5); Add-Shape $tinta @(9,3, 15,3, 15,7, 9,7); Add-Line $azul @(8.5,12, 15.5,12); Add-Line $azul @(8.5,16, 15.5,16) }
    indentar     = { Add-Line $tinta @(4,5, 20,5); Add-Line $tinta @(12,10, 20,10); Add-Line $tinta @(12,14, 20,14); Add-Line $tinta @(4,19, 20,19); Add-Line $azul @(4,9, 7.5,12, 4,15) }
    annotate     = { Add-Shape $tinta @(3,4, 21,4, 21,17, 11,17, 6,21, 6,17, 3,17); Add-Line $rojo @(12,7.5, 12,11) 2.5; Add-Dot $rojo 12 14 1.4 }
    buscar       = { Add-Lens }
    anterior     = { Add-Lens; Add-Line $azul @(12.5,7.5, 9,10, 12.5,12.5) }
    siguiente    = { Add-Lens; Add-Line $azul @(8,7.5, 11.5,10, 8,12.5) }
    reemplazar   = { Add-Line $tinta @(4,8, 18,8); Add-Line $tinta @(14,4, 18,8, 14,12); Add-Line $azul @(20,16, 6,16); Add-Line $azul @(10,12, 6,16, 10,20) }
    ejecutar     = { Add-Fill $verde @(7,4, 20,12, 7,20) }
    paso         = { Add-Fill $verde @(4,5, 13,12, 4,19); Add-Line $verde @(18,5, 18,19) 3 }
    flujo        = { Add-Shape $azul @(8,2.5, 16,2.5, 16,7.5, 8,7.5); Add-Line $tinta @(12,7.5, 12,10.5); Add-Shape $azul @(12,10.5, 18,15, 12,19.5, 6,15); Add-Line $tinta @(18,15, 21,15, 21,21.5); Add-Line $tinta @(12,19.5, 12,21.5) }
    ayuda        = { Add-Circle $azul 12 12 9; Add-Arc $azul 12 9.5 3 180 225; Add-Line $azul @(14.1,11.6, 12,13.5, 12,14.5); Add-Dot $azul 12 17.5 1.4 }
}

$hechos = 0
foreach ($tam in 24, 32) {
    foreach ($nombre in $iconos.Keys) {
        $archivo = Join-Path $destino "tools\$tam\$nombre.png"
        if (-not (Test-Path $archivo)) { continue }
        $grande = New-Object Drawing.Bitmap 192, 192
        $g = [Drawing.Graphics]::FromImage($grande)
        $g.SmoothingMode = 'AntiAlias'
        $g.ScaleTransform(8, 8)
        & $iconos[$nombre]
        $g.Dispose()
        $chico = New-Object Drawing.Bitmap $tam, $tam
        $g2 = [Drawing.Graphics]::FromImage($chico)
        $g2.InterpolationMode = 'HighQualityBicubic'; $g2.PixelOffsetMode = 'HighQuality'
        $g2.DrawImage($grande, 0, 0, $tam, $tam)
        $g2.Dispose(); $grande.Dispose()
        $chico.Save($archivo, [Drawing.Imaging.ImageFormat]::Png)
        $chico.Dispose()
        $hechos++
    }
}
"Iconos generados: $hechos en $destino"
