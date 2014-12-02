/** @jsx React.DOM */
/*jshint esnext:true */
var React = require('react');
var NavItem = require('react-bootstrap/NavItem');
var Navbar = require('./navbar');
var uuid = require('uuid').v1;
var util = require('util');
var key  = require('keymaster');
var ace  = require('brace');
var _    = require('lodash');

var ajax = require('./../../../lib/ajax');
var get = ajax.get;
var put = ajax.put;
var post = ajax.post;
var del = ajax.del;

var Editor = React.createClass({
  handleSave: function () {
    this.refs.textArea.save();
  },
  handleRun: function () {
    this.refs.textArea.save(function () {
      this.refs.runList.run();
    }.bind(this));
  },
  componentDidMount: function () {
    document.addEventListener('keydown', function (e) {
      var platform = navigator.platform;
      var modifier = platform.match('Mac') ? e.metaKey : e.ctrlKey;
      if (e.keyCode === 83 && superKeyDown) { // 83 === S key
        e.preventDefault();
        this.refs.textArea.save();
      }
    }.bind(this));
  },
  render: function () {
    var url = util.format('/quest/%s', this.props.id);
    return React.DOM.div(null,
      Navbar(null,
        NavItem({onSelect: this.handleSave}, "Save"),
        NavItem({onSelect: this.handleRun}, "Run"),
        NavItem({href: util.format('%s/all', url)}, "Export")
      ),
      React.DOM.div({className: "container-fluid"},
        React.DOM.div({className: "row"},
          React.DOM.div({className: "col-sm-3 col-md-2 sidebar"},
            RunList({ref: "runList", id: this.props.id, url: util.format('%s/run', url)})
          ),
          React.DOM.div({className: "col-sm-9 col-sm-offset-3 col-md-10 col-md-offset-2 main"},
            TextAreaFrame({ref: "textArea", url: url})
          )
        )
      )
    );
  }
});

var RunList = React.createClass({
  getInitialState: function () {
    return {runs: []};
  },
  run: function () {
    post(this.props.url, {id: this.props.id}, function (run) {
      if (run.err) return console.log(run.err);
      var runs = sortRuns(this.state.runs, run);
      this.setState({runs: runs}, function () {
        openRun(this.props.id, run.id);
      }.bind(this));
    }.bind(this));
  },
  componentDidMount: function () {
    get(this.props.url, null, function (data) {
      if (data.err) return console.log(data.err);
      this.setState({runs: sortRuns(data.runs)});
    }.bind(this));
  },
  deleteRuns: function () {
    var checkedRuns = _.where(this.state.runs, {checked: true});
    var rest = _.difference(this.state.runs, checkedRuns);
    var checkedIds = _.pluck(checkedRuns, 'id');
    del(this.props.url, {ids: checkedIds}, function (data) {
      if (data.err) return console.log(data.err);
      this.setState({runs: rest});
    }.bind(this));
  },
  render: function () {
    var runs = _.map(this.state.runs, function (run) {
      return RunListItem({id: this.props.id, key: run.id, run: run});
    }.bind(this));
    return React.DOM.div(null,
      React.DOM.div({className: 'nav run-nav'},
        React.DOM.span({className: 'label'}, 'Runs'),
        React.DOM.button({type: "button", className: "btn btn-default pull-right", onClick: this.deleteRuns},
          React.DOM.span({className: "glyphicon glyphicon-trash"}), " Delete"
        )
      ),
      React.DOM.ul({className: 'list-group checked-list-box'}, runs)
    );
  }
});

var RunListItem = React.createClass({
  handleCheck: function () {
    this.props.run.checked = !this.props.run.checked;
  },
  handleClick: function () {
    openRun(this.props.id, this.props.key);
  },
  render: function () {
    var cleanedTimestamp = this.props.run.timestamp.split('T').join(' - ').split('.')[0];
    return React.DOM.li({className: 'list-group-item', 'data-checked': true},
      React.DOM.input({type: 'checkbox', onChange: this.handleCheck, checked: this.props.run.checked}),
      React.DOM.a({href: '#', onClick: this.handleClick}, cleanedTimestamp),
      React.DOM.p({className: 'annotation'}, this.props.run.annotation)
    );
  }
});


var TextAreaFrame = React.createClass({
  getInitialState: function (){
    return {doc: new ace.EditSession('')};
  },
  save: function (callback) {
    var src = this.state.doc.getValue();
    put(this.props.url, {src: src}, function (data) {
      if (data.err) console.log(data.err);
      if (callback) callback();
    }.bind(this));
  },
  componentDidMount: function () {
    var editor = ace.edit(this.getDOMNode());
    editor.setSession(this.state.doc);

    get(this.props.url, null, function (data) {
      if (data.err) return console.log(data.err);
      this.state.doc.setValue(data.src);
    }.bind(this));
  },
  render: function () {
    return React.DOM.div({className: 'editor'});
  }
});

function openRun(questId, runId) {
  // get Window height, make room for taskbar or menubar. 48 ought to do it.
  var popupHeight = window.screen.height - 48;
  var url = util.format('/%s/%s', questId, runId);
  var options = [
    'toolbar=0', 'location=0', 'menubar=0', 'width=866',
    util.format('height=%d', popupHeight)
  ].join();
  open(url, uuid(), options);
}

function sortRuns() {
  var runs = _.flatten(arguments);
  return _.sortBy(runs, 'timestamp').reverse();
}

React.renderComponent(Editor({id: id}), document.body);
