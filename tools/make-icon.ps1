#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# Draws the default icon of qjsfx (user, 2026-12-08: idea "A", a "q" and a
# spark on a round square in the blues of the themes; its drawing in SVG:
# app/resources/qjsfx.svg) and writes what the build uses:
#   - app/resources/qjsfx.ico: the icon of the executables (qjsfx.rc,
#     compiled by windres), every size Windows asks for, as PNG;
#   - app/default_icon_png.cpp: the PNG of the window's icon at 16, 32, 64
#     and 256 pixels as byte arrays (window_icon.cpp gives them to SDL).
# The outputs are in the repository: run it only to change the icon.
#
#   powershell -NoProfile -File tools/make-icon.ps1
Add-Type -AssemblyName System.Drawing
$root = Split-Path -Parent $PSScriptRoot

# The sizes of the .ico (those Windows uses in the shell and the taskbar),
# and those of the window's icon.
$icoSizes = @(16, 20, 24, 32, 40, 48, 64, 128, 256)
$windowSizes = @(16, 32, 64, 256)

# A color from "#rrggbb", with an alpha.
function Get-Color($hex, $alpha = 255) {
    $c = [System.Drawing.ColorTranslator]::FromHtml($hex)
    return [System.Drawing.Color]::FromArgb($alpha, $c.R, $c.G, $c.B)
}

# A rectangle with round corners, as a path.
function New-RoundPath($x, $y, $w, $h, $r) {
    $path = New-Object System.Drawing.Drawing2D.GraphicsPath
    $path.AddArc($x, $y, 2 * $r, 2 * $r, 180, 90)
    $path.AddArc($x + $w - 2 * $r, $y, 2 * $r, 2 * $r, 270, 90)
    $path.AddArc($x + $w - 2 * $r, $y + $h - 2 * $r, 2 * $r, 2 * $r, 0, 90)
    $path.AddArc($x, $y + $h - 2 * $r, 2 * $r, 2 * $r, 90, 90)
    $path.CloseFigure()
    return $path
}

# The icon at 'size' pixels, as the bytes of a PNG: drawn on a grid of 256
# scaled to the size (the coordinates of qjsfx.svg).
function Get-IconPng($size) {
    $bitmap = New-Object System.Drawing.Bitmap $size, $size
    $g = [System.Drawing.Graphics]::FromImage($bitmap)
    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.PixelOffsetMode = [System.Drawing.Drawing2D.PixelOffsetMode]::HighQuality
    $g.Clear([System.Drawing.Color]::Transparent)
    $g.ScaleTransform($size / 256, $size / 256)

    # the round square, its gradient, a faint light edge (from 32 pixels:
    # smaller, it would only blur the edge)
    $square = New-RoundPath 0 0 256 256 56
    $from = New-Object System.Drawing.Point 0, 0
    $to = New-Object System.Drawing.Point 256, 256
    $fill = New-Object System.Drawing.Drawing2D.LinearGradientBrush $from, $to, (Get-Color "#5483B3"), (Get-Color "#052659")
    $g.FillPath($fill, $square)
    if ($size -ge 32) {
        $edge = New-RoundPath 8 8 240 240 50
        $g.DrawPath((New-Object System.Drawing.Pen (Get-Color "#C1E8FF" 46), 4), $edge)
    }

    # the "q": a ring and its stem
    $light = Get-Color "#C1E8FF"
    $g.DrawEllipse((New-Object System.Drawing.Pen $light, 30), 62, 62, 108, 108)
    $stem = New-RoundPath 155 70 30 140 15
    $g.FillPath((New-Object System.Drawing.SolidBrush $light), $stem)

    # the spark: a star of four points
    $spark = New-Object System.Drawing.Drawing2D.GraphicsPath
    $points = @(
        (New-Object System.Drawing.PointF 200, 44), (New-Object System.Drawing.PointF 208, 62),
        (New-Object System.Drawing.PointF 226, 70), (New-Object System.Drawing.PointF 208, 78),
        (New-Object System.Drawing.PointF 200, 96), (New-Object System.Drawing.PointF 192, 78),
        (New-Object System.Drawing.PointF 174, 70), (New-Object System.Drawing.PointF 192, 62)
    )
    $spark.AddPolygon([System.Drawing.PointF[]]$points)
    $g.FillPath((New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::White)), $spark)

    # its PNG bytes
    $stream = New-Object System.IO.MemoryStream
    $bitmap.Save($stream, [System.Drawing.Imaging.ImageFormat]::Png)
    $g.Dispose()
    $bitmap.Dispose()

    # the comma keeps the array whole (PowerShell would return its bytes one
    # by one)
    return ,$stream.ToArray()
}

# ### The .ico #################################################################

# ICONDIR (6 bytes), one ICONDIRENTRY (16 bytes) per size, then the PNGs.
$pngs = @{}
foreach ($size in $icoSizes) {
    $pngs[$size] = Get-IconPng $size
}

$ico = New-Object System.IO.MemoryStream
$writer = New-Object System.IO.BinaryWriter $ico
$writer.Write([UInt16]0)                    # reserved
$writer.Write([UInt16]1)                    # type: icon
$writer.Write([UInt16]$icoSizes.Count)
$offset = 6 + 16 * $icoSizes.Count
foreach ($size in $icoSizes) {
    # 256 is written 0 in the byte of the width and of the height
    $side = if ($size -eq 256) { 0 } else { $size }
    $writer.Write([Byte]$side)
    $writer.Write([Byte]$side)
    $writer.Write([Byte]0)                  # colors in a palette: none
    $writer.Write([Byte]0)                  # reserved
    $writer.Write([UInt16]1)                # planes
    $writer.Write([UInt16]32)               # bits a pixel
    $writer.Write([UInt32]$pngs[$size].Length)
    $writer.Write([UInt32]$offset)
    $offset += $pngs[$size].Length
}

foreach ($size in $icoSizes) {
    $writer.Write($pngs[$size])
}

$writer.Flush()
[System.IO.File]::WriteAllBytes("$root\app\resources\qjsfx.ico", $ico.ToArray())

# ### The window's icon ##########################################################

# A C++ file of byte arrays, 16 bytes a line.
$lines = New-Object System.Collections.Generic.List[string]
$lines.Add("/*          _          __")
$lines.Add(" *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript")
$lines.Add(" * / _`` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5")
$lines.Add(" * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE")
$lines.Add(" *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)")
$lines.Add(" */")
$lines.Add("")
$lines.Add("// Written by tools/make-icon.ps1: do not edit. The default icon of the")
$lines.Add("// window as PNG files, one per size (window_icon.cpp).")
$lines.Add("")
$lines.Add("#include `"window_icon.h`"")
$lines.Add("")
$lines.Add("namespace {")
foreach ($size in $windowSizes) {
    $bytes = Get-IconPng $size
    $lines.Add("")
    $lines.Add("// $size x $size")
    $lines.Add("const uint8_t ICON_$size[] = {")
    for ($i = 0; $i -lt $bytes.Length; $i += 16) {
        $count = [Math]::Min(16, $bytes.Length - $i)
        $chunk = $bytes[$i..($i + $count - 1)] | ForEach-Object { "0x{0:x2}," -f $_ }
        $lines.Add("    " + ($chunk -join " "))
    }
    $lines.Add("};")
}

$lines.Add("")
$lines.Add("} // namespace")
$lines.Add("")
$lines.Add("// The sizes, from the largest (the one SDL is given first).")
$lines.Add("const IconPng DEFAULT_ICON_PNGS[] = {")
foreach ($size in ($windowSizes | Sort-Object -Descending)) {
    $lines.Add("    { ICON_$size, sizeof(ICON_$size) },")
}
$lines.Add("};")
$lines.Add("")
$lines.Add("const int DEFAULT_ICON_PNG_COUNT = (int)(sizeof(DEFAULT_ICON_PNGS) / sizeof(DEFAULT_ICON_PNGS[0]));")
$utf8 = New-Object System.Text.UTF8Encoding $false
[System.IO.File]::WriteAllText("$root\app\default_icon_png.cpp", ($lines -join "`n") + "`n", $utf8)
