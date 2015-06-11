var express = require('express');
var router = express.Router();
var store = require('./../lib/quest-store');

router.get('/', function(req, res) {
  store.getQuests(function(err, quests) {
    if (err) {
      console.log(err);
      return res.send({
        err: err.message
      });
    }
    res.send({
      quests: quests
    });
  });
});

router.post('/', function(req, res) {
  store.newQuest(req.body.questName, function(err, quest) {
    if (err) {
      console.log(err);
      return res.send({err: err.message});
    }
    res.send(quest);
  });
});

router.delete('/', function(req, res) {
  store.deleteQuests(req.body.ids, function(err) {
    if (err) {
      console.log(err);
      return res.send({
        err: err.message
      });
    }
    res.send({});
  });
});

router.post('/import', function(req, res) {
  var file = req.body.file.split('base64,')[1];
  store.importQuest(file, function(err, token) {
    if (err) res.send({
      err: err.message
    });
    res.send(token);
  });
});

router.get('/:questId/source', function(req, res) {
  const {questId} = req.params;
  store.getSrc(questId, (err, src) => {
    if (err) res.status(500).send(err.message);
    else res.send(src);
  });
});

router.get('/:questId/all', function(req, res) {
  store.exportQuest(req.params.questId, function(err, file) {
    if (err) {
      console.log(err);
      return res.send({
        err: err.message
      });
    }
    res.download(file);
  });
});

router.put('/:questId/source', (req, res) => {
  const {questId} = req.params;
  const {value} = req.body;
  store.updateQuestSrc(questId, value, err => {
    if (err) res.status(500).send(err.message);
    else res.status(200).send();
  });
});

router.put('/:questId', function(req, res) {
  store.updateQuestSrc(req.params.questId, req.body.src, function(err) {
    if (err) {
      console.log(err);
      return res.send({
        err: err.message
      });
    }
    res.send({});
  });
});

router.get('/:questId/run', function(req, res) {
  store.getRuns(req.params.questId, function(err, runs) {
    if (err) {
      console.log(err);
      return res.send({
        err: err.message
      });
    }
    res.send({
      runs: runs
    });
  });
});

router.post('/:questId/run', function(req, res) {
  store.newRun(req.params.questId, function(err, run) {
    if (err) {
      console.log(err);
      return res.send({
        err: err.message
      });
    }
    res.send(run);
  });
});

router.delete('/:questId/run', function(req, res) {
  var questId = req.params.questId;
  var runIds = req.body.ids;
  store.deleteRuns(questId, runIds, function(err) {
    if (err) {
      console.log(err);
      return res.send({
        err: err.message
      });
    }
    res.send({
      ids: runIds
    });
  });
});

router.get('/:questId/run/:runId', function(req, res) {
  var questId = req.params.questId;
  var runId = req.params.runId;
  store.getRun(questId, runId, function(err, run) {
    if (err) {
      console.log(err);
      return res.send({
        err: err.message
      });
    }
    res.send(run);
  });
});

router.get('/:questId/run/:runId/src', (req, res) => {
  const {questId, runId} = req.params;
  store.getRunSrc(questId, runId, (err, src) => {
    if (err) res.status(500).send(err.message);
    else res.send(src);
  });
});

router.put('/:questId/run/:runId/annotation', (req, res) => {
  const {questId, runId} = req.params;
  const {value} = req.body;
  const location = req.originalUrl;
  store.setAnnotation(questId, runId, value, err => {
    if (err) res.status(500).send(err.message);
    else res.status(200).send();
  });
});

router.get('/:questId/run/:runId/annotation', (req, res) => {
  const {questId, runId} = req.params;
  store.getAnnotation(questId, runId, (err, annotation) => {
    if (err) res.status(500).send(err.message);
    else res.send(annotation);
  });
});

router.get('/:questId/run/:runId/plot', (req, res) => {
  const {questId, runId} = req.params;
  store.getPlots(questId, runId, (err, plotList) => {
    if (err) res.status(500).send(err.message);
    else res.send(plotList);
  });
});

router.get('/:questId/run/:runId/console', function(req, res) {
  var questId = req.params.questId;
  var runId = req.params.runId;
  store.getRunOutput(questId, runId, function(err, output) {
    if (err) {
      console.log(err);
      return res.send({
        err: err.message
      });
    }
    res.send({
      output: output
    });
  });
});

router.get('/:questId/run/:runId/plot/:plotName', function(req, res) {
  var questId = req.params.questId;
  var runId = req.params.runId;
  var plotName = decodeURIComponent(req.params.plotName);
  store.getPlot(questId, runId, plotName, function(err, plot) {
    if (err) {
      console.log(err);
      return res.send({
        err: err.message
      });
    }
    res.send(plot);
  });
});

module.exports = router;
