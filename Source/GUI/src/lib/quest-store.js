var path = require('path');
var fs = require('fs-extra');
var os = require('os');
var exec = require('child_process').exec;
var mime = require('mime');
var uuid = require('uuid').v1;
var tar = require('tar-fs');
var Buffer = require('buffer').Buffer;
var StringStream = require('./string-stream');

var base32chars = 'abcdefghijklmnopqrstuvqxyz234567';
var ROOT_DIR = path.join(__dirname, '..', '..');
var WIN_E_BIN = path.join(ROOT_DIR, 'bin', 'win32', 'Evolvix.exe');
var MAC_E_BIN = path.join(ROOT_DIR, 'bin', 'darwin', 'Evolvix');
var LIN_E_BIN = path.join(ROOT_DIR, 'bin', 'linux', 'Evolvix');

var questsDir = path.join(ROOT_DIR, 'quests');
var tmpDir = path.join(ROOT_DIR, 'tmp');


var questNamePattern = /^[a-z0-9_]{1,50}$/i;
var isValidQuestName = questNamePattern.test.bind(questNamePattern);

function createRatchet(clicks, callback) { var i = 0;
  return function () { if (++i >= clicks) return callback(); };
}

function getInfo(filePath, callback) {
  var infoPath = path.join(filePath, 'info.json');
  fs.readJSON(infoPath, 'utf8', callback);
}

function updateInfo(filePath, data, callback) {
  var infoPath = path.join(filePath, 'info.json');
  getInfo(filePath, function (err, info) {
    if (err) return callback(err);
    for (var i in data) info[i] = data[i];
    fs.writeJSON(infoPath, info, callback);
  });
}

function newQuest(questName, callback) {
  var questId = uuid();
  var dirName = [questId, questName].join('-');
  var questPath = path.join(questsDir, dirName);
  var info = {id: questId, name: questName};
  if (!isValidQuestName(questName))
    return callback(new Error('invalid quest name'));
  fs.mkdir(questPath, function (err) {
    if (err) return callback(err);
    var infoPath = path.join(questPath, 'info.json');
    var srcPath  = path.join(questPath, 'src');
    var runsPath = path.join(questPath, 'runs');
    fs.writeJSON(infoPath, info, function (err) {
      if (err) return callback(err);
      fs.writeFile(srcPath, '', function (err) {
        if (err) return callback(err);
        fs.mkdir(runsPath, function (err) {
          callback(err, info);
        });
      });
    });
  });
}

function importQuest(fileString, callback) {
  var buffer = new Buffer(fileString, 'base64');
  var fileStream = new StringStream(buffer.toString('ascii'));
  var tarSink = tar.extract(tmpDir);
  fileStream.pipe(tarSink);
  tarSink.on('error', console.log.bind(console));
  fileStream.on('end', function () {
    var infoPath = path.join(tmpDir, 'info.json');
    fs.readJSON(infoPath, function (err, info) {
      if (err) return callback(err);
      newQuest(info.name, function (err, token) {
        if (err) return callback(err);
        getQuestDirName(token.id, function (err, dirName) {
          if (err) return callback(err);
          var newRunsPath = path.join(questsDir, dirName, 'runs');
          var oldRunsPath = path.join(tmpDir, 'runs');
          var newSrcPath = path.join(questsDir, dirName, 'src');
          var oldSrcPath = path.join(tmpDir, 'src');
          fs.copy(oldRunsPath, newRunsPath, function (err) {
            if (err) return callback(err);
            fs.copy(oldSrcPath, newSrcPath, function (err) {
              return callback(err, token);
            });
          });
        });
      });
    });
  });
  fileStream.resume();
}

function exportQuest(questId, callback) {
  getQuestDirName(questId, function (err, dirName) {
    if (err) return callback(err);
    var questPath = path.join(questsDir, dirName);
    var infoPath = path.join(questPath, 'info.json');
    fs.readJSON(infoPath, function (err, info) {
      if (err) return callback(err);
      var fileName = [info.name, 'quest'].join('.');
      var filePath = path.join(tmpDir, fileName);
      var writeStream = fs.createWriteStream(filePath);
      writeStream.on('finish', function () {
        callback(null, filePath);
      });
      tar.pack(questPath).pipe(writeStream);
    });
  });
}

function getQuests(callback) {
  fs.readdir(questsDir, function (err, files) {
    if (err) return callback(err);
    var quests = [];
    var ratchet = createRatchet(files.length, function () {
      callback(null, quests);
    });
    files.map(function (file) {
      var filePath = path.join(questsDir, file);
      getInfo(filePath, function (err, info) {
        if (err) console.log(err);
        else quests.push(info);
        ratchet();
      });
    });
  });
}

function getQuest(questId, callback) {
  getQuests(function (err, quests) {
    if (err) return callback(err);
    var quest = quests.filter(function (quest) {
      return quest.id === questId;
    });
    if (quest.length < 1) {
      callback(new Error('Quest not found'));
    } else if (quest.length > 1) {
      callback(new Error(['Duplicate quests of ID:', questId].join(' ')));
    } else {
      callback(null, quest[0]);
    }
  });
}

function deleteQuest(questId, callback) {
  getQuestDirName(questId, function (err, dirName) {
    if (err) return callback(err);
    var questPath = path.join(questsDir, dirName);
    fs.remove(questPath, callback);
  });
}

function deleteQuests(questIds, callback) {
  var errs = [];
  ratchet = createRatchet(questIds.length, callback.bind(null, errs));
  questIds.map(function (questId) {
    deleteQuest(questId, function (err) {
      if (err) errs.push(questId);
      ratchet();
    });
  });
}

function hasQuest(questId, callback) {
  getQuest(questId, function (err, quest) {
    callback(err, !!quest);
  });
}

function getQuestDirName(questId, callback) {
  getQuest(questId, function (err, quest) {
    if (err) return callback(err);
    callback(null, [quest.id, quest.name].join('-'));
  });
}

function getQuestSrc(questId, callback) {
  getQuestDirName(questId, function (err, dirName) {
    if (err) return callback(err);
    var srcPath = path.join(questsDir, dirName, 'src');
    fs.readFile(srcPath, 'utf8', callback);
  });
}

function updateQuestSrc(questId, content, callback) {
  getQuestDirName(questId, function (err, dirName) {
    if (err) return callback(err);
    var srcPath = path.join(questsDir, dirName, 'src');
    fs.writeFile(srcPath, content, callback);
  });
}

function newRun(questId, callback) {
  getQuestDirName(questId, function (err, dirName) {
    if (err) return callback(err);
    var runId = uuid();
    var timestamp = new Date().toISOString();
    var info = {
      id: runId,
      timestamp: timestamp,
      annotation: '',
      status: 'running'
    };
    var srcPath = path.join(questsDir, dirName, 'src');
    var runPath = path.join(questsDir, dirName, 'runs', runId);
    var snapshotPath = path.join(runPath, 'src');
    var infoPath = path.join(runPath, 'info.json');
    fs.mkdir(runPath, function (err) {
      if (err) return callback(err);
      fs.writeJSON(infoPath, info, function (err) {
        if (err) return callback(err);
        fs.copy(srcPath, snapshotPath, function (err) {
          if (err) return callback(err);
          callback(null, info);
          runQuest(runPath);
        });
      });
    });
  });
}

function getRuns(questId, callback) {
  getQuestDirName(questId, function (err, dirName) {
    if (err) return callback(err);
    var runsPath = path.join(questsDir, dirName, 'runs');
    fs.readdir(runsPath, function (err, files) {
      if (err) return callback(err);
      var runs = [];
      var ratchet = createRatchet(files.length, callback.bind(null, null, runs));
      files.map(function (file) {
        var filePath = path.join(runsPath, file);
        getInfo(filePath, function (err, info) {
          if (err) console.log(err);
          else runs.push(info);
          ratchet();
        });
      });
    });
  });
}

function getRun(questId, runId, callback) {
  getRuns(questId, function (err, runs) {
    if (err) return callback(err);
    var run = runs.filter(function (run) {
      return run.id === runId;
    })[0];
    if (!run) return callback(new Error('Run not found'));
    getRunSrc(questId, runId, function (err, src) {
      if (err) return callback(err);
      getPlots(questId, runId, function (err, plots) {
        if (err) return callback(err);
        run.source = src;
        run.plots = plots;
        run.questId = questId;
        callback(null, run);
      });
    });
  });
}

function hasRun(questId, runId, callback) {
  getRun(questId, runId, function (err, run) {
    callback(err, !!run);
  });
}

function deleteRun(questId, runId, callback) {
  getQuestDirName(questId, function (err, dirName) {
    if (err) return callback(err);
    var runPath = path.join(questsDir, dirName, 'runs', runId);
    fs.remove(runPath, callback);
  });
}

function deleteRuns(questId, runIds, callback) {
  var errs = [];
  ratchet = createRatchet(runIds.length, callback.bind(null, errs));
  runIds.map(function (runId) {
    deleteRun(questId, runId, function (err) {
      if (err) errs.push(runId);
      ratchet();
    });
  });
}

function isRunComplete(questId, runId, callback) {
  getRun(questId, runId, function (err, run) {
    if (err) return callback(err);
    callback(null, run.status === 'complete');
  });
}

function getRunLog(questId, runId, callback) {
  getRun(questId, runId, function (err, run) {
    if (err) return callback(err);
    callback(null, run.log);
  });
}

function getRunSrc(questId, runId, callback) {
  getQuestDirName(questId, function (err, dirName) {
    if (err) return callback(err);
    var srcPath = path.join(questsDir, dirName, 'runs', runId, 'src');
    fs.readFile(srcPath, 'utf8', callback);
  });
}

function getRunAnnotation(questId, runId, callback) {
  getRun(questId, runId, function (err, run) {
    if (err) return callback(err);
    callback(null, run.annotation);
  });
}

function setRunAnnotation(questId, runId, value, callback) {
  getQuestDirName(questId, function (err, dirName) {
    if (err) return callback(err);
    var runPath = path.join(questsDir, dirName, 'runs', runId);
    updateInfo(runPath, {annotation: value}, callback);
  });
}

function getPlots(questId, runId, callback) {
  getQuestDirName(questId, function (err, dirName) {
    if (err) return callback(err);
    var plotsPath = path.join(questsDir, dirName, 'runs', runId, 'plots');
    fs.readdir(plotsPath, function (err, plots) {
      if (err) return callback(null, []);
      callback(null, plots);
    });
  });
}

function getPlot(questId, runId, plotName, callback) {
  getQuestDirName(questId, function (err, dirName) {
    if (err) return callback(err);
    var plotPath = path.join(questsDir, dirName, 'runs', runId, 'plots', plotName);
    fs.readFile(plotPath, function (err, content) {
      callback(null, content);
    });
  });
}

function runQuest(runPath) {
  var platform = os.platform();
  var bin = (platform === 'darwin') ? MAC_E_BIN
          : (platform === 'linux')  ? LIN_E_BIN
          : WIN_E_BIN;
  var cwd = process.cwd(); /* pushd */
  process.chdir(runPath);  /*       */
  exec([bin, 'src'].join(' '), function (err, stdout, stderr) {
    console.log(err);
    process.chdir(cwd);    /* popd  */
    var info = {log: stdout};
    info.status = err ? 'error' : 'complete';
    updateInfo(runPath, info, function (err) {
      if (err) return err;
    });
  });
}

function base64EncodeImage(path, callback) {
  fs.readFile(path, function (err, content) {
    if (err) return callback(err);
    var data = content.toString('base64');
    var encodedImg = ['data:', mime.lookup(path), ';base64,', data].join('');
    return callback(null, encodedImg);
  });
}

module.exports = {
  getQuests: getQuests,
  newQuest: newQuest,
  importQuest: importQuest,
  exportQuest: exportQuest,
  deleteQuests: deleteQuests,
  getQuest: getQuest,
  hasQuest: hasQuest,
  getRuns: getRuns,
  getSrc: getQuestSrc,
  updateQuestSrc: updateQuestSrc,
  getRun: getRun,
  hasRun: hasRun,
  deleteRuns: deleteRuns,
  newRun: newRun,
  isRunComplete: isRunComplete,
  getRunOutput: getRunLog,
  getRunSrc: getRunSrc,
  getPlot: getPlot,
  getPlots: getPlots,
  setAnnotation: setRunAnnotation,
  getAnnotation: getRunAnnotation
};
