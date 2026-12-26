// Guardian of the Globe - original work. Copyright (c) 2026 EliasM108.
// Licensed under LICENSE-GOTG.md (not MIT). Official source: https://github.com/EliasM108/guardian-of-the-globe
// Origin mark: GOTG-ORIGIN-2026-EM108-7f3a91c4
using System;
using System.Diagnostics;
using System.IO;
using System.Text;
using System.Threading;
using System.Windows.Forms;

internal static class Launcher
{
    [STAThread]
    private static int Main(string[] args)
    {
        string title = "Guardian of the Globe";
        string dir = AppDomain.CurrentDomain.BaseDirectory;
        string script = Path.Combine(dir, "app", "app.ps1");
        if (!File.Exists(script))
        {
            MessageBox.Show("app\\app.ps1 was not found next to this program.", title, MessageBoxButtons.OK, MessageBoxIcon.Error);
            return 1;
        }
        string win = Environment.GetEnvironmentVariable("WINDIR") ?? @"C:\Windows";
        string ps = Path.Combine(win, @"System32\WindowsPowerShell\v1.0\powershell.exe");
        ProcessStartInfo psi = new ProcessStartInfo(ps, "-STA -NoProfile -ExecutionPolicy Bypass -File \"" + script + "\"");
        psi.WorkingDirectory = dir;
        psi.UseShellExecute = false; for (int i = 0; i < args.Length; i++) { string a = args[i]; string v = null; if (a.StartsWith("--disc=")) v = a.Substring(7); else if (a == "--disc" && i + 1 < args.Length) v = args[i + 1]; if (!string.IsNullOrEmpty(v)) psi.EnvironmentVariables["PS2APP_DISC"] = v; }
        psi.CreateNoWindow = true;
        psi.RedirectStandardError = true;
        StringBuilder err = new StringBuilder();
        object gate = new object();
        Process p = new Process();
        p.StartInfo = psi;
        p.ErrorDataReceived += delegate(object s, DataReceivedEventArgs e)
        {
            if (e.Data == null) return;
            lock (gate)
            {
                err.AppendLine(e.Data);
                if (err.Length > 6000) err.Remove(0, err.Length - 4000);
            }
        };
        try { p.Start(); }
        catch (Exception ex)
        {
            MessageBox.Show("Could not start Windows PowerShell:\n" + ex.Message, title, MessageBoxButtons.OK, MessageBoxIcon.Error);
            return 1;
        }
        p.BeginErrorReadLine();
        while (!p.HasExited) Thread.Sleep(250);
        Thread.Sleep(300);
        if (p.ExitCode != 0)
        {
            string text;
            lock (gate) { text = err.ToString().Trim(); }
            if (text.Length > 1500) text = text.Substring(text.Length - 1500);
            MessageBox.Show("The app stopped with an error.\n\n" + text, title, MessageBoxButtons.OK, MessageBoxIcon.Error);
        }
        return p.ExitCode;
    }
}