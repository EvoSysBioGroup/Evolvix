/** @jsx React.DOM */
/*globals describe, it */
var jsdom  = require("jsdom").jsdom;
var doc = jsdom('');
window = doc.parentWindow;
document = window.document;
navigator = window.navigator;
var should = require('should');
var assert = require('assert');

describe('Landing', function() {
  var React = require('react/addons');
  var Landing = require('../landing.js');
  var TestUtils = React.addons.TestUtils;
  var landing = TestUtils.renderIntoDocument(<Landing />);

  it('should render the landing element into the DOM', function() {
    var frame = TestUtils.findRenderedDOMComponentWithClass(landing, 'landing');
    assert(frame);
  });

  it('should have a new quest form rendered inside the landing', function () {
    var form = TestUtils.findRenderedDOMComponentWithTag(landing, 'form');
    assert(form);
  });

  it('should have a username field with a label and text input', function () {
    var field = TestUtils.findRenderedDOMComponentWithClass(landing, 'user-name-field');
    var el = field.getDOMNode();
    var label = el.getElementsByTagName('label')[0];
    var input = el.getElementsByTagName('input')[0];
    label.textContent.should.equal('User name:');
    assert(input);
    input.type.should.equal('text');
  });

  it('should have a quest name field with a label and text input', function () {
    var field = TestUtils.findRenderedDOMComponentWithClass(landing, 'quest-name-field');
    var el = field.getDOMNode();
    var label = el.getElementsByTagName('label')[0];
    var input = el.getElementsByTagName('input')[0];
    label.textContent.should.equal('Quest name:');
    assert(input);
    input.type.should.equal('text');
  });

  it('should have a submit button', function () {
    var button = TestUtils.findRenderedDOMComponentWithTag(landing, 'button')
      .getDOMNode();
    assert(button);
    button.textContent.should.equal('Create');
  });

  function getFields(callback) {
    var questNameField = TestUtils.findRenderedDOMComponentWithClass(landing, 'quest-name-field')
      .getDOMNode();
    var userNameField = TestUtils.findRenderedDOMComponentWithClass(landing, 'user-name-field')
      .getDOMNode();
    var questNameInput = questNameField.getElementsByTagName('input')[0];
    var userNameInput = userNameField.getElementsByTagName('input')[0];
    callback(questNameField, userNameField, questNameInput, userNameInput);
  }

  function hasClass(el, className) {
    return el.className.split(' ').indexOf(className) >= 0;
  }
  var change = React.addons.TestUtils.Simulate.change;

  it('should give no warnings until users change the inputs', function () {
    getFields(function (qnameField, unameField, qnameInput, unameInput) {
      assert(!hasClass(qnameField, 'has-error'));
      assert(!hasClass(unameField, 'has-error'));
    });
  });

  it('should warn users if inputs are blank after editing', function () {
    getFields(function (qnameField, unameField, qnameInput, unameInput) {
      change(qnameInput);
      change(unameInput);
      assert(hasClass(qnameField, 'has-error'));
      assert(hasClass(unameField, 'has-error'));
    });
  });

  it('should warn users if inputs have illegal characters', function () {
    getFields(function (qnameField, unameField, qnameInput, unameInput) {
      qnameInput.value = 'hello world';
      unameInput.value = '!@#$%;:^&*()';
      change(qnameInput);
      change(unameInput);
      assert(hasClass(qnameField, 'has-error'));
      assert(hasClass(unameField, 'has-error'));
    });
  });

  it('should have the submit button disabled when input is invalid', function () {
    getFields(function (qnameField, unameField, qnameInput, unameInput) {
      var button = TestUtils.findRenderedDOMComponentWithTag(landing, 'button')
        .getDOMNode();
      assert(button.disabled);
    });
  });

  it('should have the create button enabled when valid input is provided', function () {
    getFields(function (qnameField, unameField, qnameInput, unameInput) {
      var button = TestUtils.findRenderedDOMComponentWithTag(landing, 'button')
        .getDOMNode();
      var fields = landing.refs.newQuestForm.state.fields;
      fields[0].valid = true;
      fields[1].valid = true;
      landing.refs.newQuestForm.setState({fields: fields});
      assert(!button.disabled);
    });
  });
});
