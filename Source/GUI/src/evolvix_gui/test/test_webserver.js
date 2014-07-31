/* jslint node: true, esnext: true*/
/* globals describe, it */

var should  = require('should');
var assert  = require('assert');
var request = require('superagent');
var clearDB = require('./../lib/clear_quest_storage');
var app     = require('./../app');

const PORT     = 2525;
const HOSTNAME = 'localhost';
const ADDRESS  = [HOSTNAME, PORT].join(':');
const QUEST_ADDRESS = ADDRESS + '/quest';

describe('Evolvix Server', function () {
  app.listen(PORT);
  describe('GET /', function () {
    beforeEach(clearDB);
    afterEach(clearDB);
    it('should respond to a get request at the root URL', function (done) {
      request.get(ADDRESS).end(function (err, res) {
        assert(!err);
        res.statusCode.should.equal(200);
        done();
      });
    });
    it('should respond with a 404 for requests to a bad url', function (done) {
      request.get(ADDRESS + '/no_page_here').end(function (err, res) {
        assert(!err);
        res.statusCode.should.equal(404);
        done();
      });
    });
  });
  describe('POST /quest', function () {
    beforeEach(clearDB);
    afterEach(clearDB);
    it('should respond with an error if paramaters are bad', function (done) {
      request.post(QUEST_ADDRESS).send({bad: 'params'}).end(function (err, res) {
        assert(!err);
        res.statusCode.should.equal(200);
        assert(res.body.err);
        done();
      });
    });
    it('should respond with an error if the paramaters are illegal', function (done) {
      var params = {
        userName: 'way_too_long_way_too_long_way_too_long_way_too_long',
        questName: 'valid'
      };
      request.post(QUEST_ADDRESS).send(params).end(function (err, res) {
        assert(!err);
        res.statusCode.should.equal(200);
        assert(res.body.err);
        done();
      });
    });
    it('should respond with an error if the paramaters are illegal', function (done) {
      var params = {
        userName: 'in  %%  valid',
        questName: 'valid'
      };
      request.post(QUEST_ADDRESS).send(params).end(function (err, res) {
        assert(!err);
        res.statusCode.should.equal(200);
        assert(res.body.err);
        done();
      });
    });
    it('should call createQuest if paramaters are valid', function (done) {
      var params = {questName: 'valid_quest_name', userName: 'validUserName'};
      request.post(QUEST_ADDRESS).send(params).end(function (err, res) {
        assert(!err);
        res.statusCode.should.equal(200);
        console.log(res.body.err);
        assert(res.body.readKey);
        assert(res.body.writeKey);
        done();
      });
    });
  });
  describe('GET /quest/:readKey', function () {
    beforeEach(clearDB);
    afterEach(clearDB);
    it('should retrieve a quest having the specified read key', function (done) {
      var params = {questName: 'valid_quest_name', userName: 'validUserName'};
      request.post(QUEST_ADDRESS).send(params).end(function (err, res) {
        assert(!err);
        var readKey = res.body.readKey;
        var writeKey = res.body.writeKey;
        request.get([QUEST_ADDRESS, readKey].join('/')).end(function (err, res) {
          assert(!err);
          res.statusCode.should.equal(200);
          assert(!res.body.err);
          res.body.content.should.equal('');
          done();
        });
      });
    });
    it('should respond with an error if the readKey is invalid', function (done) {
      var readKey = 'h1e2r3p4d5e6r7p9';
      request.get([QUEST_ADDRESS, readKey].join('/')).end(function (err, res) {
        assert(!err);
        res.statusCode.should.equal(200);
        assert(res.body.err);
        console.log(res.body.err);
        done();
      });
    });
    it('should respond with an error if the readKey is malformed', function (done) {
      var readKey = 'B@D @DDRE$$';
      request.get([QUEST_ADDRESS, readKey].join('/')).end(function (err, res) {
        assert(!err);
        res.statusCode.should.equal(200);
        assert(res.body.err);
        console.log(res.body.err);
        done();
      });
    });
  });
  describe('PUT /quest/:readKey', function () {
    beforeEach(clearDB);
    afterEach(clearDB);

    function createValidQuest(callback) {
      var params = {questName: 'valid_quest_name', userName: 'validUserName'};
      request.post(QUEST_ADDRESS).send(params).end(function (err, res) {
        assert(!err);
        res.statusCode.should.equal(200);
        assert(res.body.readKey);
        assert(res.body.writeKey);
        callback(res.body.readKey, res.body.writeKey);
      });
    }

    it('should update a quest provided valid read and write keys', function (done) {
      createValidQuest(function (readKey, writeKey) {
        var data = {writeKey: writeKey, content: 'Im a quest. Deal with it.'};
        request.put([QUEST_ADDRESS, readKey].join('/')).send(data).end(function (err, res) {
          assert(!err);
          res.statusCode.should.equal(200);
          assert(!res.body.err);
          done();
        });
      });
    });
    it('should respond with an error if the write key is incorrect', function (done) {
      createValidQuest(function (readKey, writeKey) {
        var data = {writeKey: 'badKey', content: 'Im a quest. Deal with it.'};
        request.put([QUEST_ADDRESS, readKey].join('/')).send(data).end(function (err, res) {
          assert(!err);
          res.statusCode.should.equal(200);
          console.log(res.body);
          assert(res.body.err);
          done();
        });
      });
    });
    it('should respond with an error if the read key is incorrect', function (done) {
      createValidQuest(function (readKey, writeKey) {
        var data = {writeKey: writeKey, content: 'Im a quest. Deal with it.'};
        request.put([QUEST_ADDRESS, 'wrongKey'].join('/')).send(data).end(function (err, res) {
          assert(!err);
          res.statusCode.should.equal(200);
          assert(res.body.err);
          done();
        });
      });
    });

    it('should respond with an error if the body is missing a write key', function (done) {
      createValidQuest(function (readKey, writeKey) {
        var data = {content: 'Im a quest. Deal with it.'};
        request.put([QUEST_ADDRESS, readKey].join('/')).send(data).end(function (err, res) {
          assert(!err);
          res.statusCode.should.equal(200);
          assert(res.body.err);
          done();
        });
      });
    });

    it('should respond with an error if the body is missing a content field', function (done) {
      createValidQuest(function (readKey, writeKey) {
        var data = {writeKey: writeKey};
        request.put([QUEST_ADDRESS, readKey].join('/')).send(data).end(function (err, res) {
          assert(!err);
          res.statusCode.should.equal(200);
          assert(res.body.err);
          done();
        });
      });
    });

    it('should respond with an error if the content is of the wrong type', function (done) {
      createValidQuest(function (readKey, writeKey) {
        var data = {writeKey: writeKey, content: 88};
        request.put([QUEST_ADDRESS, readKey].join('/')).send(data).end(function (err, res) {
          assert(!err);
          res.statusCode.should.equal(200);
          assert(res.body.err);
          done();
        });
      });
    });
  });
});
