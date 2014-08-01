/*jslint node:true*/
/*global describe, it, before, beforeEach, after, afterEach */

var ServerProxy = require('./../evolvix_server_proxy');
var should = require('should');
var assert = require('assert');
var clearDB = require('./../clear_quest_storage');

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

  describe('#createQuest', function() {
    beforeEach(clearDB);
    afterEach(clearDB);

    it('should return valid quest r/w keys', function(done) {
      var proxy = new ServerProxy(ADDR, function(messageData) {
        assert(!messageData.err);
        proxy.createQuest('myName', 'myQuestName', function(messageData) {
          console.log(messageData.err);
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

  describe('#getQuest', function() {
    beforeEach(clearDB);
    afterEach(clearDB);
    it('should return an err if the requested quest doesnt exist', function () {
      var proxy = new ServerProxy(ADDR, function(messageData) {
        proxy.getQuest('badReadkey', function (data) {
          assert(data.err);
        });
      });
    });

    it('should ');
  });
});
