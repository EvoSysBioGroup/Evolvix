'use strict';
var path = require('path');
var fs = require('fs-extra');
var os = require('os');
var exec = require('child_process').exec;
var mime = require('mime');
var util = require('util');
var async = require('async');
var _ = require('underscore');

var base32chars = 'abcdefghijklmnopqrstuvqxyz234567';
var questsDir = path.join(__dirname, '..', 'quests');

var WIN_RUN_SCRIPT = path.join(__dirname, '..', 'bin', 'win', 'run_quest.bat');
var MAC_RUN_SCRIPT = path.join(__dirname, '..', 'bin', 'mac', 'run_quest.sh');

var idPattern   = /^[a-z2-7]+$/;
var namePattern = /^[a-z0-9_]{1,50}$/i;
var questDirPattern = /^[a-z0-9&_-]+$/i;
var notHiddenPattern = /^[^.]/;
var isValidId   = idPattern.test.bind(idPattern);
var isValidName = namePattern.test.bind(namePattern);
var isValidDirName = namePattern.test.bind(questDirPattern);
var isNotHidden = notHiddenPattern.test.bind(notHiddenPattern);

function generateUUID() {
  var idBase = '00000000000000000000000';
  return idBase.split('').map(function () {
    return base32chars[Math.floor(Math.random() * 32)];
  }).join('');
}

function safeParse(str) {
  try {
    return JSON.parse(str);
  } catch (e) {
    return;
  }
}

module.exports = {
  safeParse: safeParse,
  getQuests: function (callback) {
    this.createIndex(questsDir, function (err, index) {
      if (err) return callback(err);
      return callback(null, _.map(index, _.identity));
    });
  },
  createQuest: function (qname, callback) {
    var id = generateUUID();
    var questPath = path.join(questsDir, [id, qname].join('-'));
    var token = {id: id, name: qname};
    if (!isValidName(qname)) return callback(new Error('invalid quest qname'));
    console.log('creating quest:', qname);
    fs.mkdir(questPath, function (err) {
      var infoPath = path.join(questPath, 'info.json');
      var srcPath  = path.join(questPath, 'src');
      var runsPath = path.join(questPath, 'runs');
      var info = JSON.stringify(token);

      if (err) return callback(err);

      fs.writeFile(infoPath, info, function (err) {
        if (err) return callback(err);
        fs.writeFile(srcPath, '', function (err) {
          if (err) return callback(err);
          fs.mkdir(runsPath, function (err) {
            if (err) return callback(err);
            callback(null, token);
          });
        });
      });
    });
  },
  deleteQuests: function (ids, callback) {
    async.map(ids, function (id, cb) {
      this.getDir(id, function (err, dirName) {
        if (err) return cb(err);
        var questPath = path.join(questsDir, dirName);
        fs.remove(questPath, cb);
      });
    }.bind(this), function (err) {
      callback(err);
    }.bind(this));
  },
  createIndex: function (dir, callback) {
    fs.readdir(dir, function (err, items) {
      if (err) return callback(err);
      async.map(_.filter(items, isValidDirName), function (item, cb) {
        var infoPath = path.join(dir, item, 'info.json');
        fs.readFile(infoPath, 'utf8', cb);
      }, function (err, infos) {
        if (err) return callback(err);
        var index = _.chain(infos).map(safeParse).compact()
                     .indexBy('id').value();
        return callback(null, index);
      });
    });
  },
  hasQuest: function (id, callback) {
    this.createIndex(questsDir ,function (err, index) {
      callback(err, _.isObject(index) && index[id]);
    });
  },
  getDir: function (id, callback) {
    this.createIndex(questsDir ,function (err, index) {
      if (err) return callback(err);
      if (_.isObject(index[id]) && index[id].name) {
        callback(null, [id, index[id].name].join('-'));
      } else {
        callback(new Error('file not found'));
      }
    });
  },
  getRuns: function (id, callback) {
    this.getDir(id, function (err, dirname) {
      if (err) return callback(err);
      this.createIndex(path.join(questsDir, dirname, 'runs'), function (err, index) {
        if (err) return callback(err);
        return callback(null, _.map(index, _.identity));
      });
    }.bind(this));
  },
  getSrc: function (id, callback) {
    this.getDir(id, function (err, dirName) {
      if (err) return callback(err);
      var srcPath = path.join(questsDir, dirName, 'src');
      fs.readFile(srcPath, 'utf8', function (err, src) {
        return callback(err, src);
      });
    });
  },
  updateSrc: function (id, content, callback) {
    this.getDir(id, function (err, dirName) {
      if (err) return callback(err);
      var srcPath = path.join(questsDir, dirName, 'src');
      fs.writeFile(srcPath, content, function (err) {
        return callback(err);
      });
    });
  },
  hasRun: function (questId, runId, callback) {
    this.getDir(questId, function (err, dirname) {
      if (err) return callback(err);
      this.createIndex(path.join(questsDir, dirname, 'runs'), function (err, index) {
        return callback(err, _.isObject(index) && index[runId]);
      });
    }.bind(this));
  },
  deleteRuns: function (questId, runIds, callback) {
    this.getDir(questId, function (err, dirName) {
      if (err) return callback(err);
      if (!runIds || runIds.length < 1) return callback(null, []);
      async.map(runIds, function (runId, cb) {
        this.hasRun(questId, runId, function (err, exists) {
          if (err) return callback(err);
          if (exists) {
            var runPath = path.join(questsDir, dirName, 'runs', runId);
            fs.remove(runPath, cb);
          }
        });
      }.bind(this), function (err) {
        return callback(err);
      });
    }.bind(this));
  },
  startRun: function (id, callback) {
    this.getDir(id, function (err, dirName) {
      if (err) return callback(err);
      var runId = generateUUID();
      var timestamp = new Date().toISOString();
      var token = {
        id: runId,
        timestamp: timestamp,
        annotation: '',
        status: 'running'
      };
      var info = JSON.stringify(token);
      var srcPath = path.join(questsDir, dirName, 'src');
      var runPath = path.join(questsDir, dirName, 'runs', runId);
      var snapshotPath = path.join(runPath, 'src');
      var infoPath = path.join(runPath, 'info.json');
      fs.mkdir(runPath, function (err) {
        if (err) return callback(err);
        fs.writeFile(infoPath, info, function (err) {
          if (err) return callback(err);
          fs.copy(srcPath, snapshotPath, function (err) {
            if (err) return callback(err);
            callback(null, token);
            runQuest(runPath);   // actually run the quest :P
          });
        });
      });
      
    });
  },
  isRunComplete: function (questId, runId, callback) {
    this.getDir(questId, function (err, dirName) {
      if (err) return callback(err);
      var infoPath = path.join(questsDir, dirName, 'runs', runId, 'info.json');
      fs.readFile(infoPath, 'utf8', function (err, infoString) {
        if (err) return callback(err);
        var info = safeParse(infoString);
        return callback(null, info.status === 'complete');
      });
    });
  },
  getRunOutput: function (questId, runId, callback) {
    this.getDir(questId, function (err, dirName) {
      if (err) return callback(err);
      var infoPath = path.join(questsDir, dirName, 'runs', runId, 'info.json');
      fs.readFile(infoPath, 'utf8', function (err, infoString) {
        if (err) return callback(err);
        var info = safeParse(infoString);
        return callback(null, info.log);
      });
    });
  },
  getRunSrc: function (questId, runId, callback) {
    this.getDir(questId, function (err, dirName) {
      if (err) return callback(err);
      var srcPath = path.join(questsDir, dirName, 'runs', runId, 'src');
      fs.readFile(srcPath, 'utf8', function (err, src) {
        return callback(err, src);
      });
    });
  },
  getPlot: function (questId, runId, plotName, callback) {
    this.getDir(questId, function (err, dirName) {
      if (err) return callback(err);
      var plotPath = path.join(questsDir, dirName, 'runs', runId, 'plots', plotName);
      return base64EncodeImage(plotPath, callback);
    });
  },
  getPlotList: function (questId, runId, callback) {
    this.getDir(questId, function (err, dirName) {
      if (err) return callback(err);
      var plotsPath = path.join(questsDir, dirName, 'runs', runId, 'plots');
      fs.readdir(plotsPath, function (err, items) {
        if (err) return callback(err);
        callback(null, items);
      });
    });
  },
  setAnnotation: function (questId, runId, text, callback) {
    this.getDir(questId, function (err, dirName) {
      var infoPath = path.join(questsDir, dirName, 'runs', runId, 'info.json');
      fs.readFile(infoPath, 'utf8', function (err, infoString) {
        if (err) return callback(err);
        var info = safeParse(infoString);
        info.annotation = text;
        fs.writeFile(infoPath, JSON.stringify(info), function (err) {
          return callback(err);
        });
      });
    });
  },
  getAnnotation: function (questId, runId, callback) {
    this.getDir(questId, function (err, dirName) {
      var infoPath = path.join(questsDir, dirName, 'runs', runId, 'info.json');
      fs.readFile(infoPath, 'utf8', function (err, infoString) {
        if (err) return callback(err);
        var info = safeParse(infoString);
        return callback(null, info.annotation);
      });
    });
  }
};

function runQuest(runPath) {
  var srcPath  = path.join(runPath, 'src');
  var infoPath = path.join(runPath, 'info.json');
  var platform = os.platform();
  var runScript;

  if (platform === 'darwin') {
    runScript = MAC_RUN_SCRIPT;
  } else if (platform === 'win32') {
    runScript = WIN_RUN_SCRIPT;
  }
  
  exec([runScript, runPath].join(' '), function (err, stdout, stderr) {
    fs.readFile(infoPath, 'utf8', function (err, infoString) {
      if (err) return err;
      var info = safeParse(infoString);
      info.status = 'complete';
      info.log = stdout;
      fs.writeFile(infoPath, JSON.stringify(info), function (err) {
        if (err) return err;
      });
    });
  });
}

function base64EncodeImage(path, callback) {
  fs.readFile(path, function (err, content) {
    if (err) return callback(err);
    var data = content.toString('base64');
    var encodedImg = util.format("data:%s;base64,%s", mime.lookup(path), data);
    return callback(null, encodedImg);
  });
}