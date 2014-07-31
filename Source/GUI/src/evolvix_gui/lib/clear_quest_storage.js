var path = require('path');
var exec = require('child_process').exec;
var assert = require('assert');
var fs = require('fs');

module.exports = function (callback) {
  var route = [__dirname, '..', '..', '..', 'build', 'bin', 'evolvix_server'];
  var serverPath = path.normalize(path.join.apply(null, route));
  var clrScript = path.join(serverPath, 'clear_quest_storage.sh');
  exec(clrScript, function(err) {
    assert(!err);
    return callback ? callback() : null;
  });
};
