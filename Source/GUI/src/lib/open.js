let {exec} = require('child_process');
let os = require('os');

module.exports = (arg) => {
  let platform = os.platform();
  let command = (platform === 'darwin') ? 'open'
              : (platform === 'win32') ? 'start'
              : (platform === 'linux') ? 'xdg-open'
              : null;
  if (!command) throw new Error('Unsupported Platform');
  exec(`${command} ${arg}`);
};
