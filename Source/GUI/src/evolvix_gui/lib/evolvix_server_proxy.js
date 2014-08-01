/*jslint node: true */
'use strict';

var util = require('util');
var eventEmitter = require('events').EventEmitter;
var zmq = require('zmq');
var _ = require('underscore');
var assert = require('assert');
var Message = require('./message');

function EvolvixServerProxy() {
  var self = this;

  var addr = 0;
  this.timeout = 100; //default timeout
  this.connectionCallback = null;

  var getNextTransactionID = _.uniqueId;

  try {
    processArgs(arguments);
  } catch (err) {
    if (self.connectionCallback) {
      self.connectionCallback({err: err});
      return;
    }
    throw err;
  }

  setupSocket();

  try {
    connect(self.connectionCallback);
  } catch (err) {
    self.connectionCallback({err: err});
    return;
  }

  function processArgs(args) {
    if (args.length < 2) {
      throw new Error('EvolvixServerProxy called with too few arguments');
    }

    //connectionCallback should be checked for validity before anything else
    //may get called later on
    self.connectionCallback = args[args.length - 1];
    if (typeof self.connectionCallback !== 'function') {
      throw new Error('Connection callback must be a valid function');
    }

    addr = args[0];
    if (typeof addr !== 'string') {
      throw new Error('Address must be a string');
    }

    if (args.length === 3) {
      self.timeout = args[1];
      if (typeof self.timeout !== 'number' || self.timeout < 0) {
        throw new Error('Timeout must be >= 0');
      }
    }
  }

  function setupSocket() {
    self.sock = zmq.socket('dealer');
    self.sock.setsockopt(zmq.options.linger, 0);
    self.sock.on('message', function handleIncomingMessage() {
      var message = new Message(_.toArray(arguments));
      self.emit(message.transactionID, message.data);
    });
  }

  function sendMessage(type, data, callback) {
    var message = new Message(getNextTransactionID(), type, data);
    var timer = setTimeout(function () {
      self.removeAllListeners(message.transactionID);
      callback({err: 'timeout reached'});
    }, self.timeout);

    var cb = function () {
      clearTimeout(timer);
      callback.apply(null, arguments);
    };

    self.once(message.transactionID, cb);

    try {
      self.sock.send(message.serialize());
    } catch (e) {
      return cb({err: e.message});
    }
  }

  function connect(callback) {
    console.log('connecting to the Evolvix server...');
    self.sock.connect('tcp://' + addr);
    sendMessage('conn', {}, callback);
  }

  this.createQuest = function (userName, questName, callback) {
    console.log('creating a quest...');
    var data = {
      userName: userName,
      questName: questName
    };
    sendMessage('createQuest', data, callback);
  };

  this.getQuest = function (readKey, callback) {
    console.log('retrieving selected quest:', readKey);
    var data = {readKey: readKey};
    sendMessage('getQuest', data, callback);
  };

  this.updateQuest = function (readKey, writeKey, content, callback) {
    console.log('updating content of selected quest:', readKey);
    var data = {
      readKey: readKey,
      writeKey: writeKey,
      content: content
    };
    sendMessage('updateQuest', data, callback);
  };
}

util.inherits(EvolvixServerProxy, eventEmitter);

module.exports = EvolvixServerProxy;
