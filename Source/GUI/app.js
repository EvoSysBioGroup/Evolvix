
// Status   : Temporary / Testing
// Stability: Experimentlal                 see EDDDa6

// File     : 
// Purpose  : What I mean to say is that      this file does:
//            Start main server in child process to allow redirecting child
//            output to a file and another process.


var log = require('fs').createWriteStream('./log.txt');
var main = require('child_process')
  .fork(require('path')
    .join(__dirname, 'build'), [], {silent: true});

main.stdout.pipe(log);
main.stdout.pipe(process.stdout);
