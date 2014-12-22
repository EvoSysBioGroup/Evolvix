var launchBrowser = require('./lib/launch-browser');
var bodyParser = require('body-parser');
var systemIcon = require('./lib/system-icon');
var findPort = require('find-port');
var express = require('express');
var logger = require('morgan');
var store = require('./lib/quest-store');
var path = require('path');
var api = require('./routes/api');
var _ = require('lodash');

var app = express();

var ROOT_PATH = path.join(__dirname, '..');

var PUBLIC_PATH = path.join(ROOT_PATH, 'public');
var SCRIPT_PATH = path.join(ROOT_PATH, 'build', 'public');
var VIEW_PATH = path.join(ROOT_PATH, 'views')

app.set('views', VIEW_PATH);
app.set('view engine', 'jade');

app.use(logger('dev'));
app.use(bodyParser.json());
app.use(bodyParser.urlencoded({limit: '500mb', extended: true}));

app.use('/js', express.static(SCRIPT_PATH));
app.use(express.static(PUBLIC_PATH));

app.use('/quest', api);

app.get('/', function (req, res) {
  res.render('landing');
});


app.get('/:questId', function (req, res) {
  store.getQuest(req.params.questId, function (err, info) {
    if (err || !info) res.render('error');
    else res.render('editor', {id: info.id, name: info.name});
  });
});

app.get('/:questId/:runId', function (req, res) {
  var questId = req.params.questId;
  var runId = req.params.runId;
  store.getQuest(questId, function (err, questInfo) {
    store.getRun(questId, runId, function (err, run) {
      if (err || !run) res.render('error');
      else if (run.status === 'complete') res.render('viewer', {run: run});
      else if (run.status === 'running') res.render('running', {run: run});
      else res.render('run-failed', {run: run});
    });
  });
});

// catch 404 and forward to error handler
app.use(function (req, res, next) {
  var err = new Error('Not Found');
  err.status = 404;
  next(err);
});

app.use(function (err, req, res, next) {
  res.status(err.status || 500);
  res.render('error', {
    message: err.message,
    error: err
  });
});

findPort(5000, 5100, function (ports) {
  if (!ports[0]) throw new Error('No ports available');
  var port = ports[0];
  var url = _.template('http://localhost:${port}/start', {port: port});

  systemIcon(url, function () {
    process.title = 'Evolvix';
    app.listen(port, function () {
      launchBrowser(url);
    });
  });
});
