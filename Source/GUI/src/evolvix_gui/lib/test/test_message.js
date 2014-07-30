/* jslint node: true */
/*global describe, it, before, beforeEach, after, afterEach */

var ProtoBuf = require('protobufjs');
var builder = ProtoBuf.loadProtoFile('./../../protobuf/ProtoDict.proto');
var evolvix = builder.build('evolvix');
var ProtoDict = evolvix.ProtoDict;

var Message = require('../message');
var should = require('should');
var assert = require('assert');

describe('Message', function () {
    it('should throw if given anything other than a one or three arguments', function () {
        (function () {
            new Message();
        }).should.throw();

        (function () {
            new Message('arg1', 'arg2');
        }).should.throw();
    });

    it('should throw if not given an array', function () {
        (function () {
            new Message(1);
        }).should.throw();
    });

    it('should throw if given invalid protocol buffer binary data', function () {
        (function () {
            new Message([new Buffer(1), new Buffer(1), new Buffer(1)]);
        }).should.throw();
    });

    it('should throw if array contains incorrect types', function () {
        (function () {
            new Message(['a', 1, 2]);
        }).should.throw();
    });

    it('should construct when receiving message parts from socket', function () {
        var dictionary = new ProtoDict({
            keyValuePairs: []
        });

        var keyValuePair = {
            key: 'myKey',
            type: 'str',
            str: 'myString'
        };

        dictionary.keyValuePairs.push(keyValuePair);

        var transactionIDBuf = new Buffer('myTransactionID');
        var functionIDBuf = new Buffer('myFunctionID');
        var message = new Message([transactionIDBuf, functionIDBuf, dictionary.toBuffer()]);

        message.transactionID.should.equal('myTransactionID');
        message.functionID.should.equal('myFunctionID');
        message.data.myKey.should.equal('myString');
        Object.keys(message.data).length.should.equal(1);
    });

    it('should serialize', function () {
        var message = new Message('myTransactionID', 'myFunctionID', {
          myKey: 1,
          otherKey: 'myString'
        });

        var keyValuePairs = [
            {key:'myKey', type:'dbl', dbl:1},
            {key:'otherKey', type:'str', str:'myString'}
        ];

        var sock = new MockSocket('myTransactionID', 'myFunctionID', keyValuePairs)
        sock.send(message.serialize());
    });

    it('should send empty data', function() {
        var message = new Message('myTransactionID', 'myFunctionID', {});
        var sock = new MockSocket('myTransactionID', 'myFunctionID', []);
        sock.send(message.serialize());
    });
});

function MockSocket(transactionID, functionID, data) {
    this.send = function (messageParts) {
        messageParts[0].should.equal(transactionID);
        messageParts[1].should.equal(functionID);

        var keyValuePairs = ProtoDict.decode(messageParts[2]).keyValuePairs;
        keyValuePairs.length.should.equal(data.length);

        data.map(function(pair, index) {
            var valType = pair.type;
            pair.key.should.equal(data[index].key);
            pair[valType].should.equal(data[index][valType]);
            valType.should.equal(data[index].type);
        });
    };
}
