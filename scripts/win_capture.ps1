# Saves a picture of one window, found by title. Only that window is captured, not the desktop.
param([string]$Title, [string]$Out, [int]$TimeoutSeconds = 100)

Add-Type -ReferencedAssemblies System.Drawing @"
using System;
using System.Drawing;
using System.Runtime.InteropServices;
using System.Text;

public static class Capture
{
    delegate bool Visitor(IntPtr window, IntPtr data);
    [StructLayout(LayoutKind.Sequential)] struct Rect { public int L, T, R, B; }
    [DllImport("user32.dll")] static extern bool EnumWindows(Visitor visitor, IntPtr data);
    [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetWindowText(IntPtr window, StringBuilder text, int size);
    [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr window);
    [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr window, out Rect rect);
    [DllImport("user32.dll")] static extern bool PrintWindow(IntPtr window, IntPtr dc, uint flags);
    [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();

    public static IntPtr Find(string title)
    {
        var found = IntPtr.Zero;
        EnumWindows((window, data) =>
        {
            var text = new StringBuilder(256);
            GetWindowText(window, text, 256);
            if (IsWindowVisible(window) && text.ToString().StartsWith(title)) { found = window; return false; }
            return true;
        }, IntPtr.Zero);
        return found;
    }

    public static string Save(IntPtr window, string path)
    {
        Rect r;
        GetWindowRect(window, out r);
        using (var image = new Bitmap(r.R - r.L, r.B - r.T))
        {
            using (var g = Graphics.FromImage(image))
            {
                var dc = g.GetHdc();
                PrintWindow(window, dc, 2);   // 2: include Direct2D content
                g.ReleaseHdc(dc);
            }
            image.Save(path);
            return image.Width + "x" + image.Height;
        }
    }
}
"@

[void][Capture]::SetProcessDPIAware()
$end = (Get-Date).AddSeconds($TimeoutSeconds)
while ((Get-Date) -lt $end) {
    $window = [Capture]::Find($Title)
    if ($window -ne [IntPtr]::Zero) {
        Start-Sleep -Milliseconds 1500    # let the editor finish its first frames
        Write-Output "captured window: $([Capture]::Save($window, $Out))"
        exit 0
    }
    Start-Sleep -Milliseconds 200
}
Write-Output "no window titled '$Title' appeared"
exit 1
