var launchBrowser = require('./launch-browser');
var bodyParser = require('body-parser');
var browserify = require('browserify-middleware');
var systemIcon = require('./system-icon');
var express = require('express');
var logger = require('morgan');
var store = require('./quest-store');
var path = require('path');
var api = require('./../routes/api');
var _ = require('lodash');

var app = express();

var port = process.env.PORT || 3000;
var url = _.template('http://localhost:${port}/start', {port: port});
var publicPath = path.join(__dirname, '..', 'public');

app.set('views', path.join(__dirname, '..', 'views'));
app.set('view engine', 'jade');

app.use(logger('dev'));

app.use(bodyParser.json());
app.use(bodyParser.urlencoded({limit: '500mb', extended: true}));

app.get('/js/editor.js', browserify(path.join(publicPath, 'js', 'editor.js'), {
  cache: true, precompile: true,
//  transform: ['cssify', 'famousify']
}));

app.get('/js/landing.js', browserify(path.join(publicPath, 'js', 'landing.js'), {
  cache: true, precompile: true,
//  transform: ['cssify', 'famousify']
}));

app.get('/js/famous/running.js', browserify(path.join(publicPath, 'js', 'famous', 'running.js'), {
  cache: true, precompile: true,
  transform: ['cssify', 'famousify']
}));

app.get('/js/famous/run-failed.js', browserify(path.join(publicPath, 'js', 'famous', 'run-failed.js'), {
  cache: true, precompile: true,
  transform: ['cssify', 'famousify']
}));

app.get('/js/famous/viewer.js', browserify(path.join(publicPath, 'js', 'famous', 'viewer.js'), {
//  cache: true, precompile: true,
  transform: ['cssify', 'famousify']
}));

app.use(express.static(publicPath));

app.use('/quest', api);

app.get('/test', function (req, res) {
  res.render('test');
});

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

systemIcon(url, function () {
  process.title = 'Evolvix';
  app.listen(port, function () {
    launchBrowser(url);
  });
});
