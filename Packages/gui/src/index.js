require('traceur/bin/traceur-runtime');
const consoleWindow = require('./lib/console-window');
const LogCatcher = require('./lib/log-catcher');
const bodyParser = require('body-parser');
const findPort = require('find-port');
const express = require('express');
const logger = require('morgan');
const store = require('./lib/quest-store');
const icon = require('./lib/system-icon');
const path = require('path');
const open = require('./lib/open');
const api = require('./routes/api');
const fs = require('fs');

const ROOT_PATH = path.join(__dirname, '..');
const PUBLIC_PATH = path.join(ROOT_PATH, 'public');
const SCRIPT_PATH = path.join(ROOT_PATH, 'build', 'public');
const VIEW_PATH = path.join(ROOT_PATH, 'views');
const LOG_PATH = path.join(ROOT_PATH, 'log.txt');

let {version} = require('./../package.json');

let app = express();

let log = fs.createWriteStream(LOG_PATH);
let output = new LogCatcher;
output.pipe(log);

app.set('views', VIEW_PATH);
app.set('view engine', 'jade');

app.use(logger('combined'));

app.use('/js', express.static(SCRIPT_PATH));
app.use(express.static(PUBLIC_PATH));
app.use('/quest', api);

app.get('*', (req, res) => {
  res.render('view', {rendered: 'Hello'});
});

process.on('icon', data => icon(data.url, data.version));
process.on('console', data => consoleWindow(output));

findPort(5000, 5100, (ports) => {
  let port = ports[0];
  if (!port) throw new Error('No ports available');
  let url = `http://localhost:${port}/start`;
  process.emit('icon', {url, version});
  process.title = 'Evolvix'
  app.listen(port, () => {
    open(url);
  });
});
