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
app.use(bodyParser.json());
app.use(bodyParser.urlencoded({limit: '500mb', extended: true}));

app.use('/js', express.static(SCRIPT_PATH));
app.use(express.static(PUBLIC_PATH));
app.use('/quest', api);

app.get('*', (req, res) => {
  res.render('view', {rendered: 'Hello'});
});

// app.get('/:questId', (req, res) => {
//   let {questId} = req.params;
//   store.getQuest(questId, (err, info) => {
//     if (err || !info) res.render('error');
//     else res.render('editor', info);
//   });
// });
//
// app.get('/:questId/:runId', (req, res) => {
//   let {questId, runId} = req.params;
//   store.getQuest(questId, (err, quest) => {
//     if (err) return res.render('viewer');
//     store.getRun(questId, runId, (err, run) => {
//       console.log('\n\n\n',err,run,'\n\n\n')
//       if (err || !run) res.render('error');
//       else if (run.status === 'complete') res.render('viewer', {questId, runId});
//       else if (run.status === 'running') res.render('running', {run});
//       else res.render('run-failed', {run});
//     });
//   });
// });

app.use((req, res, next) => {
  let err = new Error('Not Found');
  err.status = 404;
  next(err);
});

app.use((err, req, res, next) => {
  res.status(err.status ? err.status : 500);
  res.render('error', {
    message: err.message,
    error: err
  });
});

process.on('icon', (data) => {
  icon(data.url, data.version);
});
process.on('console', (data) => {
  consoleWindow(output);
});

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
