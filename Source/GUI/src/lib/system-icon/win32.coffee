{copy} = require 'copy-paste'
{join} = require 'path'
open = require './../open'
edge = require 'edge'

ROOT_PATH = join __dirname, '..', '..', '..'
QUEST_PATH = join ROOT_PATH, 'quests'
[URL, VERSION] = process.argv[2...]

edge.func(
  typeName: 'TrayIcon'
  methodName: 'Create'
  references: [
    'WPF\\PresentationCore.dll'
    'WPF\\PresentationFramework.dll'
    'WPF\\WindowsBase.dll'
    'System.Xaml.dll'
    'System.Threading.dll'
    'System.Windows.Forms.dll'
    'System.Drawing.dll'
  ]
  source: '''
    using System.Windows;
    using System.Threading;
    using System.Threading.Tasks;
    using System.Diagnostics;

    using System.Drawing;
    using System.Windows.Forms;

    using System;

    public class TrayIcon {
      public async Task<object> Create(dynamic data) {
        var QUEST_PATH = (string)data.QUEST_PATH;
        var VERSION = (string)data.VERSION;
        var url = (string)data.url;
        var copy = (Func<object, Task<object>>)data.copy;
        var open = (Func<object, Task<object>>)data.open;
        var thread = new Thread(new ThreadStart(() => {
          var app = new System.Windows.Application();
          var trayMenu = new ContextMenu();

          trayMenu.MenuItems.Add("Evolvix v" + VERSION);
          trayMenu.MenuItems[0].enabled = false;
          
          trayMenu.MenuItems.Add("Open in browser", (x, y) => {
            open(url);
          });

          trayMenu.MenuItems.Add("Copy address", (x, y) => {
            copy(url);
          });

          trayMenu.MenuItems.Add("Open quest directory", (x, y) => {
            open(QUEST_PATH);
          });

          trayMenu.MenuItems.Add("Quit", (x, y) => {
            Process.GetCurrentProcess().Kill();
          });

          var trayIcon  = new NotifyIcon();
          trayIcon.Text = "Evolvix";
          trayIcon.Icon = Icon.ExtractAssociatedIcon("public\\img\\logo-xs-alt.ico");

          trayIcon.ContextMenu = trayMenu;
          trayIcon.Visible     = true;

          app.Run();
        }));
        thread.TrySetApartmentState(ApartmentState.STA);
        thread.Start();
        return null;
      }
    }'''
) {QUEST_PATH, VERSION, copy, open, url}
