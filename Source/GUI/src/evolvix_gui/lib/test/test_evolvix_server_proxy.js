/*global describe, it, before, beforeEach, after, afterEach */

var ServerProxy = require('../evolvix_server_proxy');
var should = require('should');
var assert = require('assert');
var exec = require('child_process').exec;

var BASE_32_CHARSPACE = 'abcdefghijklmnopqrstuvwxyz234567';

describe('ServerProxy', function() {
  var ADDR = 'localhost:5555';
  var TIMEOUT = 100;

  it('should connect', function(done) {
    new ServerProxy(ADDR, function(messageData) {
      assert(!messageData.err);
      done();
    });
  });

  it('should throw if invalid connection listener given', function() {
    (function() {
      new ServerProxy(ADDR);
    }).should.throw();

    (function() {
      new ServerProxy(ADDR, '');
    }).should.throw();
  });

  it('should timeout if bad port on a valid address is given', function(done) {
    var BAD_ADDR = 'localhost:8888';
    new ServerProxy(BAD_ADDR, function(messageData) {
      assert(messageData.err);
      done();
    });
  });

  it('should timeout if bad address is given', function(done) {
    var BAD_ADDR = 'baddress:5555';
    new ServerProxy(BAD_ADDR, function(messageData) {
      assert(messageData.err);
      done();
    });
  });

  it('should return error if timeout is invalid', function(done) {
    new ServerProxy(ADDR, -1, function(messageData) {
      assert(messageData.err);
      new ServerProxy(ADDR, {}, function(messageData) {
        assert(messageData.err);
        done();
      });
    });
  });

  function flushDB(done) {
    var dbPath = '../../evolvix_server/quest_index.db';
    var sqlPath = '../../evolvix_server/quest_index.sql';
    exec(['rm', dbPath].join(' '), function (err) {
      assert(!err);
      exec(['sqlite3', dbPath, sqlPath].join(' '), function(err) {
        assert(!err);
        done();
      });
    });
  }

  describe('#createQuest', function() {
    var before = flushDB, after  = flushDB;

    it('should return valid quest r/w keys', function(done) {
      var proxy = new ServerProxy(ADDR, function(messageData) {
        assert(!messageData.err);
        proxy.createQuest('myName', 'myQuestName', function(messageData) {
          assert(!messageData.err);
          checkQuestKey(messageData.readKey);
          checkQuestKey(messageData.writeKey);
          done();
        });
      });
    });

    it('should timeout if the connection was unsuccessful', function(done) {
      var proxy = new ServerProxy('localhost:5505', function() {});
      proxy.createQuest('name', 'quest', function(data) {
        assert(data.err);
        done();
      });
    });

    it('should return unique quest r/w keys', function(done) {
      var proxy = new ServerProxy(ADDR, function(messageData) {
        assert(!messageData.err);
        proxy.createQuest('myName', 'quest1', function(messageData1) {
          assert(!messageData.err);
          proxy.createQuest('myName', 'quest2', function(messageData2) {
            messageData1.readKey.should.not.equal(messageData2.readKey);
            messageData1.writeKey.should.not.equal(messageData2.writeKey);
            done();
          });
        });
      });
    });

    function checkQuestKey(key) {
      var regex = new RegExp(["^[", BASE_32_CHARSPACE, "]+$"].join());
      key.should.match(regex);
    }
  });

  describe('#getQuest', function () {
    var before = flushDB, after  = flushDB;

    it('should return a string when called for an existing quest', function (done) {
      var proxy = new ServerProxy(ADDR, function(connectData) {
        proxy.createQuest('myName', 'myQuestName', function(createData) {
          proxy.getQuest(function (getData) {
            assert(!connectData.err && !createData.err && !getData.err);
            assert(typeof getData.content === 'string');
            getData.content.should.be('');
            done();
          });
        });
      });
    });


  });
});
