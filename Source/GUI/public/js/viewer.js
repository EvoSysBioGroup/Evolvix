/** @jsx React.DOM */
/*jshint esnext:true */
var OverlayTrigger = require('react-bootstrap/OverlayTrigger');
var Button = require('react-bootstrap/Button');
var Glyph   = require('react-bootstrap/Glyphicon');
var Popover = require('react-bootstrap/Popover');
var NavItem = require('react-bootstrap/NavItem');
var Navbar = require('./navbar');
var React  = require('react');
var format = require('util').format;
var ace    = require('brace');
var _      = require('lodash');

var [get, put, post, del] = require('./../../../lib/ajax');

var Viewer = React.createClass({
  getInitialState: function () {
    return {
      plot: '',
      annotation: '',
      plotList: []
    };
  },
  setPlot: function (plotName) {
    var questId = this.props.questId;
    var runId = this.props.runId;
    var safeName = encodeURIComponent(plotName);
    var url = format('/quest/%s/run/%s/plot/%s', questId, runId, safeName);
    get(url, null, (data) => {
      if (data.err) return console.log(data.err);
      this.setState(data);
    });
  },
  setAnnotation: function (e) {
    var questId = this.props.questId;
    var runId = this.props.runId;
    var text = this.refs.annotationInput.getDOMNode().value;
    var url = format('/quest/%s/run/%s/annotation', questId, runId);
    post(url, {annotation: text}, (data) => {
      if (data.err) return console.log(data.err);
      e.val = text;
      this.setState({annotation: text});
    });
    e.preventDefault();
  },
  componentDidMount: function () {
    var questId = this.props.questId;
    var runId = this.props.runId;
    var url = format('/quest/%s/run/%s/annotation', questId, runId);
    get(url, null, (data) => {
      if (data.err) return console.log(data.err);
      this.setState(data);
    });
  },
  render: function () {
    var questId = this.props.questId;
    var runId = this.props.runId;
    var url = format('/quest/%s/run/%s', questId, runId);
    return (
      <div>
        <Navbar />
        <div className='container-fluid'>
          <div className='row'>
            <div className='col-xs-3 run-sidebar'>
              <TSList setPlot={this.setPlot} setName={this.setName} url={format('%s/plot', url)} />
              <AnnotationEditor />
            </div>
            <div className='col-xs-9 col-xs-offset-3 main'>
              <div className='row fill main-content'>
                <div className='col-md-6 plot-frame'>
                  <img className='plot' src={this.state.plot} />
                  <ConsoleOutput url={format('%s/console', url)} />
                </div>
                <div className='col-md-6 snapshot-frame'>
                  <SnapShotView url={format('%s/src', url)} />
                </div>
              </div>
            </div>
          </div>
        </div>
      </div>
    );
  }
});

var AnnotationEditor = React.createClass({
  render: function () {
    return React.DOM.div({style:{backgroundColor: 'red'}});
  }
});

var ConsoleOutput = React.createClass({
  getInitialState: () => ({output: ''}),
  componentDidMount: function () {
    get(this.props.url, null, (data) => {
      if (data.err) return console.log(data.err);
      this.setState(data);
    });
  },
  render: function () {
    var rawLog = this.state.output.toString();
    var cleanLog = rawLog.replace(/(.|[\r\n])*=+\s+Parse\sStart\s+=+/, '')
                         .replace(/\s+=+\s+Parse\sEnd\s+=+(.|[\r\n])*$/, '');
    if (cleanLog) return React.DOM.div(null,
      React.DOM.span({className: 'label'}, 'Console Output'),
      React.DOM.pre({className: 'console-well'}, cleanLog)
    );
    else return React.DOM.div();
  }
});

var TSList = React.createClass({
  getInitialState: function () {
    return {plots: []};
  },
  componentDidMount: function () {
    get(this.props.url, null, (data) => {
      if (data.err) return console.log(data.err);
      var sortedPlots = sortPlotList(data.plots);
      if (sortedPlots[0]) this.itemClicked(sortedPlots[0]);
      this.setState({plots: sortedPlots});
    });
  },
  itemClicked: function (plotName) {
    this.props.setPlot(plotName);
  },
  render: function () {
    var plots = _.map(this.state.plots, (name) => {
      var cleanedName = cleanPlotName(name);
      return React.DOM.li(null,
        React.DOM.a({
          href: '#', key: name, onClick: () => this.itemClicked(name)
      }, cleanedName));
    });
    return React.DOM.div({className: 'row'},
      React.DOM.span({className: 'label'}, 'Plots'),
      React.DOM.ul({className: 'nav nav-sidebar'}, plots)
    );
  }
});

var SnapShotView = React.createClass({
  componentDidMount: function () {
    var editor = ace.edit(this.getDOMNode());
    editor.setReadOnly(true);
    editor.setFontSize(10);
    editor.setSession(this.state.doc);
    get(this.props.url, null, (data) => {
      if (data.err) return console.log(data.err);
      this.state.doc.setValue(data.src);
    });
  },
  getInitialState: () => ({doc: new ace.EditSession('')}),
  render: () => React.DOM.div({className: 'editor read-only'})
});

function sortPlotList(plots) {
  return _.chain(plots).groupBy((name) => {
    if (name.match(/Overview/)) return '0';
    if (name.match(/Fixed/)) return '2';
    return '1';
  }).map((item, index) => {
    if (index !== 'overview') {
      return item.sort((a, b) => {
        return parseInt(a.match(/\d+/)) - parseInt(b.match(/\d+/));
      });
    } else return item;
  }).flatten().value();
}

function cleanPlotName(a) {
  return a.replace(/_/g, ' ').replace(/\s\s/g, ' ').replace(/\.png/g, '');
}



React.renderComponent(Viewer({questId: questId, runId: runId}), document.body);
