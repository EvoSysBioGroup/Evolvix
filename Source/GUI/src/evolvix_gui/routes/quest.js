/* jshint node: true */
var _ = require('underscore');
var assert = require('assert');
var eps = require('./../lib/evolvix_server_proxy');


var NAME_REGEX = /^[a-z0-9_]+$/i;
var USER_NAME_MAX = 50;
var QUEST_NAME_MAX = 100;


var proxy = new eps('localhost:5555', 1000, function (data) {
  if (data.err) throw new Error(data.err);
});

var isValidQuestName = makeValidator(function (qname) {
  return NAME_REGEX.test(qname);
}, function (qname) {
  return qname.length <= QUEST_NAME_MAX;
});

var isValidUserName = makeValidator(function (uname) {
  return NAME_REGEX.test(uname);
}, function (uname) {
  return uname.length <= USER_NAME_MAX;
});


module.exports = {
  '/': {
    post: function (req, res) {
      var data = req.body;
      if (!hasProperties(data, ['questName', 'userName'])) {
        res.send({err: 'Attempted to create quest with invalid parameters'});
      } else if (!isValidUserName(data.userName) ||
                 !isValidQuestName(data.questName)) {
        res.send({err: 'Attempted to create quest with illegal names'});
      } else {
        proxy.createQuest(data.userName, data.questName, function (payload) {
          res.send(payload);
        });
      }
    }
  },
  '/:readKey': {
    get: function (req, res) {
      var readKey = req.params.readKey;
      proxy.getQuest(readKey, function (payload) {
        res.send(payload);
      });
    },
    put: function (req, res) {
      var readKey = req.params.readKey;
      var body = req.body;
      if (!hasProperties(body, ['writeKey', 'content'])) {
        res.send({err: 'Insufficient paramaters'});
      } else {
        proxy.updateQuest(readKey, body.writeKey, body.content, function (payload) {
          res.send(payload);
        });
      }
    }
  }
};

function makeValidator( /* validators */ ) {
  var validators = _.toArray(arguments);
  return function (obj) {
    return validators.every(function (validator) {
      return validator(obj);
    });
  };
}

function hasProperties(obj, props) {
  return props.every(hasOwnProperty.bind(obj));
}
