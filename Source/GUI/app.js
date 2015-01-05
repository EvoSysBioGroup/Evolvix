var log = require('fs').createWriteStream('./log.txt');
var main = require('child_process')
  .fork(require('path')
    .join(__dirname, 'build'), [], {silent: true});

main.stdout.pipe(log);
main.stdout.pipe(process.stdout);
