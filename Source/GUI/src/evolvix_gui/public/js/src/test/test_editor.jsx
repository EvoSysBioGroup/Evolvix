/** @jsx React.DOM */

var jsdom  = require("jsdom").jsdom;
var doc = jsdom('');
window = doc.parentWindow;
document = window.document;
navigator = window.navigator;
var should = require('should');
var assert = require('assert');

describe('Editor', function () {
  var React = require('react/addons');
  var Editor = require('../editor.js');
  var TestUtils = React.addons.TestUtils;
  var editor = <Editor />;
  TestUtils.renderIntoDocument(editor);

  it('should render an element', function () {
    assert(editor);
  });
});
