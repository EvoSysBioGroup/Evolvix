const {fork} = require('child_process');
const path = require('path');
const os = require('os');


module.exports = (url, version) => {
  const platform = os.platform();
  const CHILD_PATH = path.join(__dirname, platform);

  if (platform === 'darwin' || platform === 'win32' || platform === 'linux') {
    const child = fork(CHILD_PATH, [url, version], {silent: true});
    child.on('message', (message) => {
      if (message.type === 'console') process.emit('console');
    });
    child.stdout.on('data', (data) => {
      if (data.toString().match(/console/i)) process.emit('console');;
    });
    child.on('exit', process.exit);
  }
}
