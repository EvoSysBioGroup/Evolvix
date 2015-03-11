using System.Windows;
using System.Threading;
using System.Threading.Tasks;
using System.Diagnostics;

using System.Drawing;
using System.Windows.Forms;

using System;

public class Startup {
  public async Task<object> Invoke(dynamic data) {
    var version = (string)data.version;
    var url = (string)data.url;

    var app = new System.Windows.Application();
    var trayIcon = new NotifyIcon();
    var trayMenu = new ContextMenu();

    trayIcon.Text = "Evolvix";
    trayIcon.Icon = Icon.ExtractAssociatedIcon("public\\img\\logo-xs-alt.ico");
    trayIcon.ContextMenu = trayMenu;
    trayIcon.Visible = true;

    var versionItem = new MenuItem(string.Format("Evolvix v{0}", version));
    versionItem.Enabled = false;
    trayMenu.MenuItems.Add(versionItem);

    var urlItem = new MenuItem(string.Format("Running at {0}", url));
    urlItem.Enabled = false;
    trayMenu.MenuItems.Add(urlItem);

    trayMenu.MenuItems.Add("Open in browser", (x, y) => {
      Process.Start(url);
    });

    trayMenu.MenuItems.Add("Copy Address", (x, y) => {
      Thread thread = new Thread(() => System.Windows.Forms.Clipboard.SetText(url));
      thread.SetApartmentState(ApartmentState.STA);
      thread.Start();
      thread.Join();
    });

    trayMenu.MenuItems.Add("Open Console", (x, y) => {
      Console.WriteLine("console");
    });

    trayMenu.MenuItems.Add("Open Quest Folder", (x, y) => {
      Process.Start(".\\quests");
    });

    trayMenu.MenuItems.Add("Quit", (x, y) => {
      Process.GetCurrentProcess().Kill();
    });

    app.Run();
    return null;
  }
}
