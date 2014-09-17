var express = require('express');
var path = require('path');
var router = express.Router();
var store = require(path.join('..', 'lib', 'quest-store'));

router.get('/', function (req, res) {
  store.getQuests(function (err, quests) {
    if (err) return res.send({err: err.message});
    res.send({quests: quests});
  });
});

router.post('/', function (req, res) {
  console.log(req.body);
  store.newQuest(req.body.questName, function (err, quest) {
    if (err) return res.send({err: err.message});
    res.send(quest);
  });
});

router.delete('/', function (req, res) {
  store.deleteQuests(req.body.ids, function (err) {
    if (err) return res.send({err: err.message});
    res.send({});
  });
});

router.post('/import', function (req, res) {
  var file = req.body.file.split('base64,')[1];
  store.importQuest(file, function (err, token) {
    if (err) res.send({err: err.message});
    res.send(token);
  });
});

router.get('/:questId', function (req, res) {
  store.getSrc(req.params.questId, function (err, src) {
    if (err) return res.send({err: err.message});
    res.send({src: src});
  });
});

router.get('/:questId/all', function (req, res) {
  store.exportQuest(req.params.questId, function (err, file) {
    if (err) return res.send({err: err.message});
    res.download(file);
  });
});

router.put('/:questId', function (req, res) {
  store.updateQuestSrc(req.params.questId, req.body.src, function (err) {
    if (err) return res.send({err: err.message});
    res.send({});
  });
});

router.get('/:questId/run', function (req, res) {
  store.getRuns(req.params.questId, function (err, runs) {
    if (err) return res.send({err: err.message});
    res.send({runs: runs});
  });
});

router.post('/:questId/run', function (req, res) {
  store.newRun(req.params.questId, function (err, run) {
    if (err) return res.send({err: err.message});
    res.send(run);
  });
});

router.delete('/:questId/run', function (req, res) {
  var questId = req.params.questId;
  var runIds = req.body.ids;
  store.deleteRuns(questId, runIds, function (err) {
    if (err) return res.send({err: err.message});
    res.send({ids: runIds});
  });
});

router.get('/:questId/run/:runId/src', function (req, res) {
  var questId = req.params.questId;
  var runId = req.params.runId;
  store.getRunSrc(questId, runId, function (err, src) {
    if (err) return res.send({err: err.message});
    res.send({src: src});
  });
});

router.post('/:questId/run/:runId/annotation', function (req, res) {
  var questId = req.params.questId;
  var runId = req.params.runId;
  var annotation = req.body.annotation;
  store.setAnnotation(questId, runId, annotation, function (err) {
    if (err) return res.send({err: err.message});
    res.send({});
  });
});

router.get('/:questId/run/:runId/annotation', function (req, res) {
  var questId = req.params.questId;
  var runId = req.params.runId;
  store.getAnnotation(questId, runId, function (err, text) {
    if (err) return res.send({err: err.message});
    res.send({annotation: text});
  });
});

router.get('/:questId/run/:runId/plot', function (req, res) {
  var questId = req.params.questId;
  var runId = req.params.runId;
  store.getPlots(questId, runId, function (err, plotList) {
    if (err) return res.send({err: err.message});
    res.send({plots: plotList});
  });
});

router.get('/:questId/run/:runId/console', function (req, res) {
  var questId = req.params.questId;
  var runId = req.params.runId;
  store.getRunOutput(questId, runId, function (err, output) {
    if (err) return res.send({err: err.message});
    res.send({output: output});
  });
});

router.get('/:questId/run/:runId/plot/:plotName', function (req, res) {
  var questId = req.params.questId;
  var runId = req.params.runId;
  var plotName = decodeURIComponent(req.params.plotName);
  store.getPlot(questId, runId, plotName, function (err, plot) {
    if (err) return res.send({err: err.message});
    res.send({plot: plot});
  });
});

module.exports = router;
