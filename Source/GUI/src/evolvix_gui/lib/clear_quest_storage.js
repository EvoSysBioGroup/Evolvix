'use strict';
var path = require('path');
var exec = require('child_process').exec;
var assert = require('assert');
var fs = require('fs');

module.exports = function (callback) {
  var route = [
    __dirname,
    '..',
    '..',
    '..',
    'build',
    'bin',
    'evolvix_server',
    'clear_quest_storage.sh'
  ];
  var clrScript = path.normalize(path.join.apply(null, route));
  exec(clrScript, function (err) {
    assert(!err);
    return callback ? callback() : null;
  });
};
