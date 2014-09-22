var path = require('path');
var edge = require('edge');

var trayiconCS = path.join(__dirname, 'tray-icon.cs')

module.exports = edge.func({
	source: trayiconCS,
	references: [
		'WPF\\PresentationCore.dll',
		'WPF\\PresentationFramework.dll',
		'WPF\\WindowsBase.dll',
		'System.Xaml.dll',
		'System.Threading.dll',
    'System.Windows.Forms.dll',
    'System.Drawing.dll'
	]
});
