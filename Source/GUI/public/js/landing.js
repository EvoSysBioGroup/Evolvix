/** @jsx React.DOM */
/*jshint esnext:true */
var React = require('react/addons');
var NavItem = require('react-bootstrap/NavItem');
var ListGroup = require('react-bootstrap/ListGroup');
var ListGroupItem = require('react-bootstrap/ListGroupItem');
var Button = require('react-bootstrap/Button');
var Glyph = require('react-bootstrap/Glyphicon');
var Navbar = require('./navbar');
var NewQuestForm = require('./new-quest-form');
var _ = require('lodash');

var ajax = require('./../../../lib/ajax');
var get = ajax.get;
var put = ajax.put;
var post = ajax.post;
var del = ajax.del;

console.log(require('ajax-promise'));

/*
  var uuid = require('uuid').v1;
  var util = require('util');
  var key  = require('keymaster');
  var ace  = require('brace');
  var _    = require('lodash');
*/

var Landing = React.createClass({
  handleImport: function () {
    var fileInput = document.createElement('input');
    fileInput.setAttribute('type', 'file');
    fileInput.onchange = function (e) {
      var file = e.target.files[0];
      var reader = new FileReader();
      reader.onload = function () {
        var data = reader.result;
        post('/quest/import', {file: data}, function (data) {
          this.refs.questList.componentDidMount();
        }.bind(this));
      }.bind(this);
      reader.readAsDataURL(file);
    }.bind(this);
    fileInput.click();
  },
  render: function () {
    return React.DOM.div(null,
      Navbar(null, NavItem({onSelect: this.handleImport}, "Import")),
      React.DOM.div({className: "container-fluid"},
        React.DOM.div({className: "row"},
          React.DOM.ul({className: "nav nav-pills "},
            React.DOM.li(null,
              React.DOM.a({href: "/docs"},
                React.DOM.i({style: {fontSize: '72px', display: 'table-cell'}, className: "fa fa-book"}),
                React.DOM.span({style: {display: 'table-cell',
                              verticalAlign: 'middle'}
                }, " Read the Evolvix documentation")
              )
            ),
            React.DOM.li(null,
              React.DOM.a({href: "http://evolvix.org", target: "_blank"},
                React.DOM.i({style: {fontSize: '72px', display: 'table-cell'}, className: "fa fa-bookmark-o"}),
                React.DOM.span({style: {display: 'table-cell',
                              verticalAlign: 'middle'}
                }, " Visit the Evolvix website")
              )
            )
          ),
          NewQuestForm(null),
          QuestList({ref: "questList", url: "/quest"})
        )
      )
    );
  }
});

/**
 * Needs to be passed a url prop.
 * GET request on the url needs to return an object of form {quests: []}
 */
var QuestList = React.createClass({
  getInitialState: function () {
    return {quests: []};
  },
  deleteQuests: function () {
    var checkedQuests = _.where(this.state.quests, {checked: true});
    var rest = _.difference(this.state.quests, checkedQuests);
    del(this.props.url, {ids: _.pluck(checkedQuests, 'id')}, function (data) {
      if (data.err) return console.log(data.err);
      this.setState({quests: rest});
    }.bind(this));
  },
  componentDidMount: function () {
    get(this.props.url, {}, function (data) {
      this.setState(data);
    }.bind(this));
  },
  render: function () {
    var quests = _.map(this.state.quests, function (quest) {
      return QuestListItem({quest: quest, key: quest.id});
    }.bind(this));
    return React.DOM.div(null,
      React.DOM.p({className: 'label'}, 'Your quests:'), React.DOM.br(),
      Button({onClick: this.deleteQuests},
        Glyph({glyph: 'trash'}), 'Delete'),
      ListGroup(null, quests)
    );
  }
});

var QuestListItem = React.createClass({
  setChecked: function () {
    this.props.quest.checked = !this.props.quest.checked;
  },
  render: function () {
    var options = {
      type: 'checkbox',
      onChange: this.setChecked,
      checked: this.props.checked
    };
    return ListGroupItem(null,
      React.DOM.input(options),
      React.DOM.a({href: this.props.key}, this.props.quest.name)
    );
  }
});

React.renderComponent(Landing(null), document.body);
