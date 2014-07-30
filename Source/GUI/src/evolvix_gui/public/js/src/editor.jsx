/** @jsx React.DOM */
var React = require('react');
var $ = require('jquery');
var Ace = require('brace');

var Editor = React.createClass({
  getText: function (callback) {
    var editor = this.state.editor;
    if (!callback || typeof callback !== 'function') {
      return;
    } else if (!editor) {
      callback(new Error('Editor has not been initialized'));
    } else {
      callback(null, editor.getValue());
    }
  },
  setText: function (content) {
    var editor = this.state.editor;
    if (!editor) {
      throw new Error('Editor has not been initialized');
    } else {
      editor.setValue(content);
    }
  },
  loadQuestFile: function (callback) {
    if (!callback || typeof callback !== 'function') {
      return;
    }
    $.get(['/quest', this.props.readKey].join('/'), callback);
  },
  componentDidMount: function () {
    var editor = Ace.edit(this.getDOMNode());
    var self = this;
    this.setState({editor: editor}, function () {
      this.loadQuestFile(function (data) {
        self.setText(data.content);
      });
    });
  },
  render: function () {
    return (
      <div></div>
    );
  }
});

editor = React.renderComponent(<Editor readKey='sdfsdf' />, document.body);

module.exports = Editor;
