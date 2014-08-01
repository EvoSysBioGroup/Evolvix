'use strict';
var _ = require('underscore');
var assert = require('assert');
var EPS = require('./../lib/evolvix_server_proxy');

var proxy = new EPS('localhost:5555', 1000, function (data) {
  if (data.err) {
    throw new Error(data.err);
  }
});

var PARAM_ERR = {err: 'invalid parameters'};

function hasProperties(obj, props) {
  return props.every(global.hasOwnProperty.bind(obj));
}

module.exports = {
  '/': {
    post: function (req, res) {
      var userName = req.body.userName;
      var questName = req.body.questName;
      console.log(req.body);
        proxy.createQuest(userName, questName, function (payload) {
          res.send(payload);
        });
    //  }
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
      var writeKey = req.body.writeKey;
      var content = req.body.content;

        proxy.updateQuest(readKey, writeKey, content, function (payload) {
          res.send(payload);
        });
    }
  },
  '/:readKey/run': {
    post: function () {
      // var readKey = req.params.readKey;
      // var writeKey = req.body.writeKey;

    }
  }
};
