'use strict';

var ProtoBuf = require('protobufjs');
var path = require('path');
var pathToProto = path.join.apply(null, [
  __dirname,
  '..',
  '..',
  'protobuf',
  'ProtoDict.proto'
]);
var builder = ProtoBuf.loadProtoFile(pathToProto);
var evolvix = builder.build('evolvix');
var ProtoDict = evolvix.ProtoDict;
var _ = require('underscore');

function Message() {
  var self = this;
  this.transactionID = null;
  this.functionID = null;
  this.data = {};

  var args = _.chain(arguments)
              .toArray().flatten()
              .value();

  if (checkTypes(args, [_.isString, _.isString, _.isObject])) {
    this.data = args[2];
  } else if (checkTypes(args, [Buffer.isBuffer, Buffer.isBuffer, Buffer.isBuffer])) {
    var dict = ProtoDict.decode(args[2]);

    this.data = _.object(dict.keyValuePairs.map(function (pair) {
      return [pair.key, pair[pair.type]];
    }));
  } else {
    throw new Error('invalid arguments');
  }

  this.transactionID = args[0].toString();
  this.functionID = args[1].toString();

  function checkTypes(args, typeCheckers) {
    if (args.length !== typeCheckers.length) {
      return false;
    }
    return args.every(function (obj, i) {
      return typeCheckers[i](obj);
    });
  }

  self.serialize = function (sock) {
    var dictionary = _.map(self.data, function (value, key) {
      return createProtoBufKeyValue(key, value);
    });

    var protoBuf = new ProtoDict(dictionary);
    return [self.transactionID, self.functionID, protoBuf.toBuffer()];
  };

  function createProtoBufKeyValue(key, value) {
    var valType = typeof value;
    var protoBufType = '';

    switch (valType) {
      case 'string':
        protoBufType = 'str';
        break;
      case 'number':
        protoBufType = 'dbl';
        break;
      default:
        throw new Error('attempted to add invalid type to a message');
    }

    var keyValuePair = {
      key: key,
      type: protoBufType
    };

    keyValuePair[protoBufType] = value;
    return keyValuePair;
  }
}

module.exports = Message;
