var express = require('express');
var path = require('path');
var favicon = require('serve-favicon');
var logger = require('morgan');
var cookieParser = require('cookie-parser');
var bodyParser = require('body-parser');
var store = require(path.join(__dirname, 'lib', 'quest-store'));

var api = require(path.join(__dirname, 'routes', 'api'));
var app = express();

app.set('views', path.join(__dirname, 'views'));
app.set('view engine', 'jade');

//  app.use(favicon(path.join(__dirname, 'favicon')));
app.use(logger('dev'));
app.use(bodyParser.json());
app.use(bodyParser.urlencoded({
  limit: '500mb',
  extended: true
}));
app.use(cookieParser());
app.use(express.static(path.join(__dirname, 'public')));

app.use('/quest', api);

app.get('/start', function (req, res) {
  res.render('start');
});

app.get('/', function (req, res) {
  res.render('landing');
});

app.get('/:questId', function (req, res) {
  store.hasQuest(req.params.questId, function (err, exists) {
    if (!exists || err) {
      res.render('error');
    } else {
      res.render('editor', {id: req.params.questId});
    }
  });
});

app.get('/:questId/:runId', function (req, res) {
  var questId = req.params.questId;
  var runId = req.params.runId;
  store.hasRun(questId, runId, function (err, exists) {
    if (err || !exists) return res.render('error');
    store.isRunComplete(questId, runId, function (err, isComplete) {
      if (err) return res.render('error');
      if (!isComplete) return res.render('running');
      res.render('viewer', {
        questId: req.params.questId,
        runId: req.params.runId
      });
    });
  });
});

// catch 404 and forward to error handler
app.use(function (req, res, next) {
  var err = new Error('Not Found');
  err.status = 404;
  next(err);
});

// development error handler
// will print stacktrace
if (app.get('env') === 'development') {
  app.use(function (err, req, res, next) {
    res.status(err.status || 500);
    res.render('error', {
      message: err.message,
      error: err
    });
  });
}

// production error handler
// no stacktraces leaked to user
app.use(function (err, req, res, next) {
  res.status(err.status || 500);
  res.render('error', {
    message: err.message,
    error: {}
  });
});

module.exports = app;
