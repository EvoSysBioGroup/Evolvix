import {exec} from 'child_process';
import os from 'os';

export default function open(arg) {
  const platform = os.platform();
  const command = (platform === 'darwin') ? 'open'
                : (platform === 'win32') ? 'start'
                : (platform === 'linux') ? 'xdg-open'
                : null;
  if (!command) throw new Error('Unsupported Platform');
  exec(`${command} ${arg}`);
};
