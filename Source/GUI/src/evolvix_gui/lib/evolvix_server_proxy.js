/*jslint node: true */
'use strict';

var util = require('util');
var eventEmitter = require('events').EventEmitter;
var zmq = require('zmq');
var _ = require('underscore');
var assert = require('assert');
var Message = require('./message');

function EvolvixServerProxy(/* address, [timeout], callback */) {
  var self = this;

  var addr = 0;
  this.timeout = 100; //default timeout
  this.connectionCallback = null;

  var getNextTransactionID = _.uniqueId;

  try {
    processArgs(arguments);
  } catch(err) {
    if(self.connectionCallback) {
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

  function sendMessage(message, callback) {
    var timer = setTimeout(function () {
      self.removeAllListeners(message.transactionID);
      callback({err: 'timeout reached'});
    }, self.timeout);

    self.once(message.transactionID, function () {
      clearTimeout(timer);
      callback.apply(null, arguments);
    });
    self.sock.send(message.serialize());
  }

  function connect(callback) {
    console.log('connecting to the Evolvix server...');
    self.sock.connect('tcp://' + addr);
    var message = new Message(getNextTransactionID(), 'conn', {});
    sendMessage(message, callback);
  }

  this.createQuest = function createQuest(userName, questName, callback) {
    console.log('creating a quest...');
    var data = {
      userName: userName,
      questName: questName
    };
    var message = new Message(getNextTransactionID(), 'createQuest', data);
    sendMessage(message, callback);
  };

  this.getQuest = function getQuest(readKey, callback) {
    console.log('retrieving selected quest:', readKey);
    var data = {readKey: readKey};
    var message = new Message(getNextTransactionID(), 'getQuest', data);
    sendMessage(message, callback);
  };

  this.updateQuest = function updateQuest(readKey, writeKey, content, callback) {
    console.log('updating content of selected quest:', readKey);
    var data = {
      readKey: readKey,
      writeKey: writeKey,
      content: content
    };
    var message = new Message(getNextTransactionID(), 'updateQuest', data);
    sendMessage(message, callback);
  };
}

util.inherits(EvolvixServerProxy, eventEmitter);

module.exports = EvolvixServerProxy;
