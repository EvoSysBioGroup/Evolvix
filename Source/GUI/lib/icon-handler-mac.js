var path = require('path');
var fork = require('child_process').fork;

module.exports = function (url, callback) {
  var uiChild = fork(path.join(__dirname, 'icon-mac.js'), [url]);
  callback();
  uiChild.on('exit', function () {
    process.exit();
  });
};
