var exec = require('child_process').exec;
var platform = require('os').platform();

module.exports = function (url) {
  var cmd = (platform === 'darwin') ? 'open'
          : (platform === 'win32')  ? 'start'
          : (platform === 'linux')  ? 'xdg-open'
          : null;
  if (!cmd) throw new Error('Unsupported platform');
  exec([cmd, url].join(' '), function () {});
};
