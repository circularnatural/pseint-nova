# Genera iconos planos para la barra de herramientas de PSeInt en una COPIA de la carpeta imgs.
# Los originales de Program Files no se modifican.
Add-Type -AssemblyName System.Drawing
$origen  = "C:\Program Files (x86)\PSeInt\imgs"
$destino = "C:\Dev\pseint-nitido\app\imgs-hd"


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


# ---- Imagenes en alta resolucion (4x) para la interfaz compilada ----
function Save-Scaled($img, $w, $h, $archivo) {
    $b = New-Object Drawing.Bitmap ([int]$w), ([int]$h)
    $g2 = [Drawing.Graphics]::FromImage($b)
    $g2.InterpolationMode = 'HighQualityBicubic'; $g2.PixelOffsetMode = 'HighQuality'
    $at = New-Object Drawing.Imaging.ImageAttributes; $at.SetWrapMode('TileFlipXY')
    $r = New-Object Drawing.Rectangle 0, 0, ([int]$w), ([int]$h)
    $g2.DrawImage($img, $r, 0, 0, $img.Width, $img.Height, [Drawing.GraphicsUnit]::Pixel, $at)
    $g2.Dispose(); $b.Save($archivo, [Drawing.Imaging.ImageFormat]::Png); $b.Dispose()
}
# Dibuja en una grilla de ancho x alto logicos y guarda a 4x
function Save-Drawing($dibujo, $ancho, $alto, $grilla, $archivo) {
    $b = New-Object Drawing.Bitmap ([int]($ancho * 4)), ([int]($alto * 4))
    $script:g = [Drawing.Graphics]::FromImage($b)
    $g.SmoothingMode = 'AntiAlias'; $g.TextRenderingHint = 'AntiAliasGridFit'; $g.PixelOffsetMode = 'HighQuality'
    $s = 4 * $alto / $grilla; $g.ScaleTransform($s, $s)
    & $dibujo
    $g.Dispose(); $b.Save($archivo, [Drawing.Imaging.ImageFormat]::Png); $b.Dispose()
}

# 1) base: todas las imagenes originales ampliadas con suavizado
foreach ($a in Get-ChildItem $origen -Recurse -File) {
    $rel = $a.FullName.Substring($origen.Length + 1)
    $salida = Join-Path $destino $rel
    New-Item -ItemType Directory -Force (Split-Path $salida) | Out-Null
    if ($a.Extension -ne '.png' -or $rel -notmatch '\\' -or $rel -like 'flow\*') { Copy-Item $a.FullName $salida -Force; continue }
    $img = [Drawing.Image]::FromFile($a.FullName)
    Save-Scaled $img ($img.Width * 4) ($img.Height * 4) $salida
    $img.Dispose()
}

# 2) iconos vectoriales de barra, menus y dialogos
$alias = @{ pasos = 'paso'; remplazar = 'reemplazar' }
foreach ($carpeta in 'tools\32', 'tools\24', 'menu\24', 'menu\16', 'bot\24', 'bot\16') {
    $tam = [int](Split-Path $carpeta -Leaf)
    foreach ($a in Get-ChildItem (Join-Path $origen $carpeta) -Filter *.png -ErrorAction SilentlyContinue) {
        $n = $a.BaseName; if ($alias[$n]) { $n = $alias[$n] }
        if ($iconos.Contains($n)) { Save-Drawing $iconos[$n] $tam $tam 24 (Join-Path $destino "$carpeta\$($a.Name)") }
    }
}

# 3) diagramas del panel de comandos (misma idea que los originales, redibujados)
$linea = "#8B1E1E"; $negro = "#1F2937"; $azulD = "#1D4ED8"; $fondo = "#FFFFFF"; $f = [string][char]0x2190
function Add-Label($texto, $x, $y, $tam = 8.5, $c = $azulD) {
    $fnt = New-Object Drawing.Font "Segoe UI", ([single]$tam), ([Drawing.FontStyle]::Bold), ([Drawing.GraphicsUnit]::Pixel)
    $fmt = New-Object Drawing.StringFormat ([Drawing.StringFormat]::GenericTypographic)
    $fmt.Alignment = 'Center'; $fmt.LineAlignment = 'Center'
    $g.DrawString($texto, $fnt, (New-Object Drawing.SolidBrush (Get-Color $c)), (New-Object Drawing.PointF ([single]$x), ([single]$y)), $fmt)
}
function Add-Node([double[]]$v) {
    $g.FillPolygon((New-Object Drawing.SolidBrush (Get-Color $fondo)), (Get-Points $v))
    Add-Shape $negro $v 1.1
}
function Add-Box($x, $y, $w, $h) { Add-Node @($x,$y, ($x+$w),$y, ($x+$w),($y+$h), $x,($y+$h)) }
function Add-Diamond($x, $y, $rx, $ry) { Add-Node @($x,($y-$ry), ($x+$rx),$y, $x,($y+$ry), ($x-$rx),$y) }
function Add-Flow([double[]]$v) { Add-Line $linea $v 1.4 }
function Add-Head($x, $y) { Add-Fill $linea @(($x-2.2),($y-3), ($x+2.2),($y-3), $x,$y) }

$diagramas = @{
    escribir = { Add-Flow @(46,3, 46,14); Add-Head 46 14; Add-Flow @(46,38, 46,50); Add-Node @(18,14, 84,14, 74,38, 8,38); Add-Label "'Hola !'" 45 26 12
                 Add-Line $azulD @(74,19, 87,6) 1.6; Add-Line $azulD @(81,6, 87,6, 87,12) 1.6 }
    leer     = { Add-Flow @(46,3, 46,14); Add-Head 46 14; Add-Flow @(46,38, 46,50); Add-Node @(18,14, 84,14, 74,38, 8,38); Add-Label "Dato1" 45 26 12
                 Add-Line $azulD @(76,17, 89,4) 1.6; Add-Line $azulD @(76,11, 76,17, 82,17) 1.6 }
    asignar  = { Add-Flow @(42,4, 42,15); Add-Head 42 15; Add-Flow @(42,37, 42,49); Add-Box 8 15 69 22; Add-Label "A$($f)B+i" 42.5 26 13 }
    si       = { Add-Flow @(49,1, 49,5); Add-Flow @(29,14, 17,14, 17,27); Add-Flow @(69,14, 81,14, 81,27); Add-Flow @(17,41, 17,47, 81,47, 81,41); Add-Flow @(49,47, 49,51)
                 Add-Diamond 49 14 21 10; Add-Label "A>B" 49 14 9; Add-Box 2 27 30 14; Add-Label "M$($f)A" 17 34; Add-Box 66 27 30 14; Add-Label "M$($f)B" 81 34 }
    segun    = { Add-Flow @(14,24, 14,31); Add-Flow @(42,24, 42,31); Add-Flow @(70,24, 70,31); Add-Flow @(14,42, 14,47, 70,47, 70,42); Add-Flow @(42,42, 42,51)
                 Add-Node @(42,1, 70,13, 14,13); Add-Label "dat" 42 9.5 7.5; foreach ($i in 0..2) { Add-Box (1 + $i * 27.7) 13 27.7 11; Add-Label "$($i+1)" (15 + $i * 27.7) 18.5 8 }
                 foreach ($x in 1.5, 29.5, 57.5) { Add-Box $x 31 25 11; Add-Label "N$($f)A" ($x + 12.5) 36.5 7.5 } }
    mientras = { Add-Flow @(30,1, 30,4); Add-Flow @(30,22, 30,28); Add-Head 30 28; Add-Flow @(30,41, 30,45, 5,45, 5,13, 10,13); Add-Flow @(50,13, 55,13, 55,49, 30,49, 30,51)
                 Add-Diamond 30 13 20 9; Add-Label "N<10" 30 13 8; Add-Box 12 28 36 13; Add-Label "N$($f)N+1" 30 34.5 8 }
    repetir  = { Add-Flow @(30,1, 30,8); Add-Head 30 8; Add-Flow @(30,21, 30,28); Add-Flow @(10,37, 4,37, 4,4, 30,4); Add-Flow @(30,46, 30,51)
                 Add-Box 12 8 36 13; Add-Label "N$($f)N+1" 30 14.5 8; Add-Diamond 30 37 20 9; Add-Label "N=10" 30 37 8 }
    para     = { Add-Flow @(18,10, 18,3, 60,3, 60,8); Add-Head 60 8; Add-Flow @(60,22, 60,31); Add-Head 60 31; Add-Flow @(60,44, 60,49, 18,49, 18,44)
                 Add-Circle $negro 18 27 17 1.1; Add-Line $negro @(1,27, 35,27) 1.1; Add-Line $negro @(18,27, 18,44) 1.1
                 Add-Label "i" 18 18.5 10; Add-Label "1" 10 34.5 9; Add-Label "N" 26 34.5 9
                 Add-Node @(50,8, 77,8, 70,22, 43,22); Add-Label "B" 60 15 9; Add-Box 41 31 38 13; Add-Label "A[i]$($f)B" 60 37.5 8.5 }
    funcion  = { $p = New-Object Drawing.Drawing2D.GraphicsPath; $p.AddArc(6,14,24,24,90,180); $p.AddArc(55,14,24,24,270,180); $p.CloseFigure(); $g.DrawPath((New-Pen $negro 1.1), $p)
                 Add-Label "y$($f)f(x)" 42.5 26 13; Add-Flow @(42,38, 42,49); Add-Head 42 49 }
}
foreach ($n in $diagramas.Keys) {
    $a = Join-Path $origen "inst\52\$n.png"; if (-not (Test-Path $a)) { continue }
    $img = [Drawing.Image]::FromFile($a); $w = $img.Width; $img.Dispose()
    Save-Drawing $diagramas[$n] $w 52 52 (Join-Path $destino "inst\52\$n.png")
}

# 4) pestanas laterales
$pestanas = @{
    commands = { Add-Shape $ambar @(12,3, 21,12, 12,21, 3,12) 2.2 }
    vars     = { Add-Label "x=" 12 11 16 $verde }
    opers    = { Add-Line $tinta @(7,3, 7,11); Add-Line $tinta @(3,7, 11,7); Add-Line $azul @(14,7, 21,7); Add-Line $tinta @(4,15, 10,21); Add-Line $tinta @(10,15, 4,21); Add-Line $azul @(14,16, 21,16); Add-Line $azul @(14,20, 21,20) }
    debug    = { Add-Fill $verde @(4,5, 13,12, 4,19); Add-Line $verde @(18,5, 18,19) 3 }
}
foreach ($n in $pestanas.Keys) { foreach ($t in 24, 16) {
    $a = Join-Path $destino "panels\$t"; if (Test-Path $a) { Save-Drawing $pestanas[$n] $t $t 24 (Join-Path $a "$n.png") } } }
"Imagenes en alta resolucion generadas en $destino"
