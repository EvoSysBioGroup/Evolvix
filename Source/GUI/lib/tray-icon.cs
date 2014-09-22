using System.Windows;
using System.Threading;
using System.Threading.Tasks;
using System.Diagnostics;

using System.Drawing;
using System.Windows.Forms;

using System;

public class Startup {
  public async Task<object> Invoke(dynamic data) {
    var callback = (Func<object, Task<object>>)data.callback;
    var port = (int)data.port;
    makeTrayIcon(port);
    await callback(null);
    return null;
  }

	public void makeTrayIcon(int port) {
		var ts = new ThreadStart(() => {
			var app = new System.Windows.Application();
      var trayMenu = new ContextMenu();
      
      trayMenu.MenuItems.Add("Open in browser", (x,y) => {
        Process.Start("http://localhost:" + port);
      });

      trayMenu.MenuItems.Add("Quit", (x,y) => {
        Process.GetCurrentProcess().Kill();
      });
 
      var trayIcon  = new NotifyIcon();
      trayIcon.Text = "Evolvix";
      trayIcon.Icon = Icon.ExtractAssociatedIcon("public\\img\\logo-xs-alt.ico");
  
      trayIcon.ContextMenu = trayMenu;
      trayIcon.Visible     = true;
      
			app.Run();
		});

		var thread = new Thread(ts);
		thread.TrySetApartmentState(ApartmentState.STA);
		thread.Start();
	}
}