var spawn = require('child_process').spawn;
var platform = require('os').platform();

module.exports = function (url) {
  var cmd = (platform === 'darwin') ? 'open'
          : (platform === 'win32')  ? 'start'
          : (platform === 'linux')  ? 'xdg-open'
          : null;
  if (!cmd) throw new Error('Unsupported platform');
  spawn(cmd, [url]);
};
