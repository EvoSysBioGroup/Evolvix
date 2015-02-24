const path = require('path');
const edge = require('edge');

edge.func({
  source: path.join(__dirname, 'console-window.cs'),
  references: [
  'WPF\\PresentationFramework.dll',
  'WPF\\PresentationCore.dll',
  'WPF\\WindowsBase.dll',
  'System.Windows.Forms.dll',
  'System.Threading.dll',
  'System.Drawing.dll',
  'System.Xaml.dll'
  ]
})();
