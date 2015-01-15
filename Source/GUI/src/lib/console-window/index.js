const {fork} = require('child_process');
const path = require('path');
const os = require('os');


module.exports = (output_stream) => {
  const platform = os.platform();
  const CHILD_PATH = path.join(__dirname, platform);
  if (platform === 'darwin' || platform === 'win32') {
    const child = fork(CHILD_PATH, [], {silent: true});
    output_stream.pipe(child.stdin);
  }
}
