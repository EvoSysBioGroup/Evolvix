var platform = require('os').platform();
var exec = require('child_process').execFile;
var path = require('path');
var runPath = 'hi';


var bin = path.join(__dirname, '..', 'bin', platform, 'Evolvix');

bin += (platform === 'win32') ? '.exe' : '';

exec(bin, ['-q', ], {encoding: 'binary'}, function () {

});
