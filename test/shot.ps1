# Launches the native exe, sends keys (Win32 virtual-key codes) and saves window captures.
#   powershell -File test\shot.ps1 -Out build\shots -Steps "w4000","s:title","k:0x0D","w800","s:menu"
param([string]$Out = "build\shots", [string[]]$Steps, [string]$Exe = (Join-Path $PSScriptRoot "..\Munkiki's Castles.exe"))
Add-Type -AssemblyName System.Drawing
Add-Type @"
using System; using System.Runtime.InteropServices;
public static class W {
  [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr dc, uint f);
  [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
  [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
  [StructLayout(LayoutKind.Sequential)] public struct RECT { public int L, T, R, B; }
}
"@
[W]::SetProcessDPIAware() | Out-Null  # measure the window in real pixels, like the game does
New-Item -ItemType Directory -Force $Out | Out-Null
$p = Start-Process -FilePath $Exe -PassThru
while ($p.MainWindowHandle -eq 0) { Start-Sleep -Milliseconds 100; $p.Refresh() }
$h = $p.MainWindowHandle
foreach ($s in $Steps) {
  if ($s -like "w*") { Start-Sleep -Milliseconds ([int]$s.Substring(1)) }
  elseif ($s -like "k:*") {
    $vk = [IntPtr][Convert]::ToInt32($s.Substring(2), 16)
    [W]::PostMessage($h, 0x100, $vk, [IntPtr]1) | Out-Null; Start-Sleep -Milliseconds 150
    [W]::PostMessage($h, 0x101, $vk, [IntPtr]0xC0000001) | Out-Null; Start-Sleep -Milliseconds 150
  }
  elseif ($s -like "s:*") {
    $r = New-Object W+RECT; [W]::GetClientRect($h, [ref]$r) | Out-Null
    $bmp = New-Object System.Drawing.Bitmap ($r.R - $r.L), ($r.B - $r.T)
    $g = [System.Drawing.Graphics]::FromImage($bmp); $dc = $g.GetHdc()
    [W]::PrintWindow($h, $dc, 3) | Out-Null; $g.ReleaseHdc($dc); $g.Dispose()
    $bmp.Save((Join-Path $Out ($s.Substring(2) + ".png"))); $bmp.Dispose()
  }
}
Stop-Process -Id $p.Id -Force
