/* jslint node: true */

var express = require('express');
var router = express.Router();
var quest = require('./quest');
var _ = require('underscore');

function generateRoutes(routes) {
  var subrouter = express.Router();
  _.map(routes, function (types, path) {
    _.map(types, function (response, type) {
      subrouter[type](path, response);
    });
  });
  return subrouter;
}

router.get('/', function (req, res) {
  res.render('landing');
});

router.use('/quest', generateRoutes(quest));

module.exports = router;
