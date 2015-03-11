const path = require('path');
const edge = require('edge');

const [ , , url, version] = process.argv;

edge.func({
  source: path.join(__dirname, 'tray-icon.cs'),
  references: [
    'WPF\\PresentationFramework.dll',
    'WPF\\PresentationCore.dll',
    'WPF\\WindowsBase.dll',
    'System.Windows.Forms.dll',
    'System.Threading.dll',
    'System.Drawing.dll',
    'System.Xaml.dll'
  ]
})({version, url});
