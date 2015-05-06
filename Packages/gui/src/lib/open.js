const {exec} = require('child_process');
const os = require('os');

module.exports = (arg) => {
  const platform = os.platform();
  const command = (platform === 'darwin') ? 'open'
              : (platform === 'win32') ? 'start'
              : (platform === 'linux') ? 'xdg-open'
              : null;
  if (!command) throw new Error('Unsupported Platform');
  exec(`${command} ${arg}`);
};
