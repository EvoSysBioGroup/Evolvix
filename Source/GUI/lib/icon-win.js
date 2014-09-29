var path = require('path');
var edge = require('edge');

var external = edge.func({
	source: path.join(__dirname, 'tray-icon.cs'),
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

module.exports = function (url, callback) {
	external({
		url: url,
		callback: callback
	}, function (err) {
		if (err) throw err;
	});
};
