var platform = require('os').platform();

var noIcon = function (url, callback) {
  return callback();
};

module.exports = (platform === 'darwin') ? require('./icon-handler-mac')
               : (platform === 'win32')  ? require('./icon-win')
               : noIcon;
