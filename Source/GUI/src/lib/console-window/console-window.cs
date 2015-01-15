using System.Threading.Tasks;
using System.Windows.Forms;
using System;

public class Startup {
  public async Task<object> Invoke(dynamic data) {
    var form = new Form();
    form.Text = "Evolvix Console";
    var textBox = new TextBox();
    string str;
    textBox.Dock = DockStyle.Fill;
    textBox.Multiline = true;
    textBox.ScrollBars = ScrollBars.Vertical;

    form.Controls.Add(textBox);
    textBox.Text = "";
    textBox.ReadOnly = true;
    Task.Run(() => {
      while ((str = Console.ReadLine()) != null) {
        textBox.AppendText(str + "\r\n");
      }
    });

    form.ShowDialog();
    return null;
  }
}
