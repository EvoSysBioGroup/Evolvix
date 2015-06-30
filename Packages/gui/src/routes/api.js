import BodyParser from 'body-parser';
import {Router} from 'express';

import store from './../lib/quest-store';

const router = new Router();

const text_parser = BodyParser.text();
const raw_parser = BodyParser.raw({limit: '20mb'});
const url_parser = BodyParser.urlencoded({extended: false});

router.get('/', (req, res) => {
  store.getQuests((err, quests) => {
    if (err) res.status(404).send(err.message);
    else res.send(quests);
  });
});

router.post('/', url_parser, (req, res) => {
  const {questName} = req.body;
  store.newQuest(questName, (err, quest) => {
    if (err) res.status(500).send(err.message);
    else res.redirect(`/${quest.questId}`);
  });
});

router.post('/:questName\.:ext?', raw_parser, (req, res) => {
  const {questName} = req.params;
  const file = req.body;
  store.importQuest(file, (err, quest) => {
    if (err) res.status(500).send(err.message);
    else res.send(quest);
  });
});

router.delete('/:questId', (req, res) => {
  const {questId} = req.params;
  store.deleteQuest(questId, (err) => {
    if (err) res.status(500).send(err.message);
    else res.send();
  });
});

router.get('/:questId/source', (req, res) => {
  const {questId} = req.params;
  store.getSrc(questId, (err, src) => {
    if (err) res.status(500).send(err.message);
    else res.send(src);
  });
});

router.get('/:questId', (req, res) => {
  const {questId} = req.params;
  store.exportQuest(questId, (err, file) => {
    if (err) res.status(500).send(err.message);
    else res.status(200).download(file);
  });
});

router.put('/:questId/source', text_parser, (req, res) => {
  const {questId} = req.params;
  const value = req.body;
  store.updateQuestSrc(questId, value, err => {
    if (err) res.status(500).send(err.message);
    else res.status(200).send();
  });
});

router.get('/:questId/run', (req, res) => {
  const {questId} = req.params;
  store.getRuns(questId, (err, runs) => {
    if (err) res.status(500).send(err.message);
    else res.send(runs);
  });
});

router.post('/:questId/run', (req, res) => {
  const {questId} = req.params;
  store.newRun(questId, (err, run) => {
    if (err) res.status(500).send(err.message);
    else res.send(run);
  });
});

router.delete('/:questId/run/:runId', (req, res) => {
  const {questId, runId} = req.params;
  store.deleteRun(questId, runId, err => {
    if (err) res.status(500).send(err.message);
    else res.status(200).send();
  });
});

router.get('/:questId/run/:runId', (req, res) => {
  const {questId, runId} = req.params;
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

router.get('/:questId/run/:runId/status', (req, res) => {
  const {questId, runId} = req.params;
  store.getRunStatus(questId, runId, (err, status) => {
    if (err) res.status(500).send(err.message);
    else res.send(status);
  });
});

router.put('/:questId/run/:runId/annotation', text_parser, (req, res) => {
  const {questId, runId} = req.params;
  const value = req.body;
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

router.get('/:questId/run/:runId/console', (req, res) => {
  const {questId, runId} = req.params;
  store.getRunOutput(questId, runId, (err, output) => {
    if (err) res.status(404).send(err.message);
    else res.send(output);
  });
});

router.get('/:questId/run/:runId/plot/:plotName', (req, res) => {
  const {questId, runId} = req.params;
  const plotName = decodeURIComponent(req.params.plotName);
  store.getPlot(questId, runId, plotName, (err, plot) => {
    if (err) res.status(404).send(err.message);
    else res.send(plot);
  });
});

module.exports = router;
