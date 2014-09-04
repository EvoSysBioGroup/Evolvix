'use strict';
var express = require('express');
var tar = require('tar-fs');
var path = require('path');
var fs = require('fs-extra');
var store = require(path.join(__dirname, '..', 'lib', 'quest-store'));

var questsDir = path.join(__dirname, '..', 'quests');
var tmpDir    = path.join(__dirname, '..', 'tmp');

var router = express.Router();

router.get('/', function (req, res) {
  store.getQuests(function (err, quests) {
    if (err) return res.send({err: err.message});
    res.send({quests: quests});
  });
});

router.post('/', function (req, res) {
  store.createQuest(req.body.questName, function (err, quest) {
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
  var tmpPath = path.join(tmpDir, 'tmp');
  var buffer = new Buffer(file, 'base64');
  fs.writeFile(tmpPath, buffer, function (err) {
    if (err) return res.send({err: err.message});
    var tarFile = fs.createReadStream(tmpPath);
    tarFile.on('end', function () {
      var infoPath = path.join(tmpDir, 'info.json');
      fs.readFile(infoPath, 'utf8', function (err, content) {
        if (err) return res.send({err: err.message});
        var info = store.safeParse(content);
        if (!info || !info.name) return res.send({err: 'invalid quest'});
        store.createQuest(info.name, function (err, token) {
          if (err) return res.send({err: err.message});
          store.getDir(token.id, function (err, dirName) {
            if (err) return res.send({err: err.message});
            var newRunsPath = path.join(questsDir, dirName, 'runs');
            var oldRunsPath = path.join(tmpDir, 'runs');
            var newSrcPath = path.join(questsDir, dirName, 'src');
            var oldSrcPath = path.join(tmpDir, 'src');
            fs.copy(oldRunsPath, newRunsPath, function (err) {
              if (err) return res.send({err: err.message});
              fs.copy(oldSrcPath, newSrcPath, function (err) {
                if (err) return res.send({err: err.message});
                return res.send(token);
              });
            });
          });
        });
      });
    });
    tarFile.pipe(tar.extract(tmpDir).on('error', function (err) {
      return null;
    }));
  });
});

router.get('/:questId', function (req, res) {
  store.getSrc(req.params.questId, function (err, src) {
    if (err) return res.send({err: err.message});
    res.send({src: src});
  });
});

router.get('/:questId/all', function (req, res) {
  store.getDir(req.params.questId, function (err, dirName) {
    if(err) return res.send({err: err.message});
    var questPath = path.join(questsDir, dirName);
    var infoPath = path.join(questPath, 'info.json');
    fs.readFile(infoPath, 'utf8', function (err, infoString) {
      if (err) return res.send({err: err.message});
      var info = store.safeParse(infoString);
      var fileName = [info.name, 'quest'].join('.');
      var writeStream = fs.createWriteStream(fileName);
      writeStream.on('finish', function () {
        res.download(fileName, function (err) {
          if (err) return console.log(err);
          fs.unlink(fileName, function (err) {
            if (err) return console.log(err);
          });
        });
      });
      tar.pack(questPath).pipe(writeStream);
    });
  });
});

router.put('/:questId', function (req, res) {
  store.updateSrc(req.params.questId, req.body.src, function (err) {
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
  store.startRun(req.params.questId, function (err, run) {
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
  store.getRunSrc(req.params.questId, req.params.runId, function (err, src) {
    if (err) return res.send({err: err.message});
    res.send({src: src});
  });
});

router.post('/:questId/run/:runId/annotation', function (req, res) {
  store.setAnnotation(req.params.questId, req.params.runId, req.body.annotation, function (err) {
    if (err) return res.send({err: err.message});
    res.send({});
  })
});

router.get('/:questId/run/:runId/annotation', function (req, res) {
  store.getAnnotation(req.params.questId, req.params.runId, function (err, text) {
    if (err) return res.send({err: err.message});
    res.send({annotation: text});
  })
});

router.get('/:questId/run/:runId/plot', function (req, res) {
  store.getPlotList(req.params.questId, req.params.runId, function (err, plotList) {
    if (err) return res.send({err: err.message});
    res.send({plots: plotList});
  });
});

router.get('/:questId/run/:runId/console', function (req, res) {
  store.getRunOutput(req.params.questId, req.params.runId, function (err, output) {
    if (err) return res.send({err: err.message});
    res.send({output: output});
  });
});

router.get('/:questId/run/:runId/plot/:plotName', function (req, res) {
  var params = req.params;
  var plotName = decodeURIComponent(params.plotName);
  store.getPlot(params.questId, params.runId, plotName, function (err, plot) {
    if (err) return res.send({err: err.message});
    res.send({plot: plot});
  });
});

module.exports = router;
