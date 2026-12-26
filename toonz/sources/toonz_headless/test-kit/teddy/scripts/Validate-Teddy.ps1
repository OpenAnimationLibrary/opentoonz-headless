# Invoked inside a fresh render folder by Render-Teddy.cmd.
$ErrorActionPreference = 'Stop'
$frames = [int]$env:TEDDY_FRAMES
if ($frames -notin @(1,36)) { throw "Use Render-Teddy.cmd to run this test." }
$size = 768
$step = 12
$tolerance = 4
$palette = @('#201336', '#EB9144', '#FFE8B8', '#7234A5', '#FF5775', '#C8674B')
# Sample one area for each color. The paw and smile must be right side up.
$regions = @{
    '#201336' = @(0,0,66,66)
    '#EB9144' = @(185,160,488,306)
    '#FFE8B8' = @(240,254,474,405)
    '#7234A5' = @(221,332,513,489)
    '#FF5775' = @(322,458,430,566)
    '#C8674B' = @(530,135,753,480)
}

try {
    Add-Type -AssemblyName System.Drawing
    $log = Get-Content -Raw -LiteralPath 'test-log.txt'
    $pattern = 'OpenGL vendor=[^|\r\n]+ \| renderer=[^|\r\n]+ \| version=[^\r\n]+'
    $traces = [regex]::Matches($log, $pattern)
    if ($traces.Count -eq $frames) {
        Write-Output "$frames OpenGL context checks passed."
        Write-Output ($traces[0].Value -replace '^OpenGL vendor=', 'Vendor=')
    } else {
        throw "Expected $frames OpenGL trace records, found $($traces.Count)."
    }

    $files = @(Get-ChildItem -File -Filter '*.png')
    if ($files.Count -ne $frames) { throw "Expected $frames PNGs, found $($files.Count)." }
    $distinct = [Collections.Generic.HashSet[string]]::new([StringComparer]::Ordinal)
    $inks = @{}
    foreach ($hex in $palette) { $inks[$hex] = [Drawing.ColorTranslator]::FromHtml($hex) }

    for ($frame = 1; $frame -le $frames; $frame++) {
        $name = 'Teddy.{0:D4}.png' -f $frame
        $missing = $inks.Clone()
        $image = [Drawing.Bitmap]::new((Join-Path $PWD $name))
        try {
            if ($image.Width -ne $size -or $image.Height -ne $size -or
                $image.RawFormat.Guid -ne [Drawing.Imaging.ImageFormat]::Png.Guid) {
                throw "Expected a $size x $size PNG for $name."
            }
            # Compare sampled image content independently of PNG metadata.
            $sample = [Collections.Generic.List[byte]]::new()
            for ($y = 5; $y -lt $size; $y += $step) {
                for ($x = 5; $x -lt $size; $x += $step) {
                    $p = $image.GetPixel($x, $y)
                    $sample.Add($p.A)
                    if ($p.A -lt 128) { continue }
                    $sample.Add($p.R)
                    $sample.Add($p.G)
                    $sample.Add($p.B)
                    if (!$missing.Count -or $p.A -lt 250) { continue }
                    foreach ($hex in @($missing.Keys)) {
                        $r = $regions[$hex]
                        if ($x -lt $r[0] -or $y -lt $r[1] -or $x -ge $r[2] -or $y -ge $r[3]) { continue }
                        $c = $missing[$hex]
                        if ([Math]::Abs([int]$p.R - $c.R) -le $tolerance -and
                            [Math]::Abs([int]$p.G - $c.G) -le $tolerance -and
                            [Math]::Abs([int]$p.B - $c.B) -le $tolerance) {
                            $missing.Remove($hex)
                        }
                    }
                }
            }
            if ($missing.Count) { throw "Missing opaque colors in $name ($($missing.Keys -join ', '))." }
            $key = [Convert]::ToBase64String($sample.ToArray())
            [void]$distinct.Add($key)
        } finally {
            $image.Dispose()
        }
    }
    Write-Output "Found $frames PNGs at $size x $size with $($distinct.Count) distinct sampled views."
    if ($distinct.Count -lt $frames) { throw "Expected at least $frames distinct sampled views." }
    $level = Get-Item -LiteralPath 'vector/Teddy.pli'
    if ($level.Length -lt 512) { throw "Missing vector level data." }
    Write-Output "PASS. Every frame matches the sample palette $($palette -join ', ')."
    exit 0
} catch {
    Write-Output "FAILED. $($_.Exception.Message)"
    exit 1
}
