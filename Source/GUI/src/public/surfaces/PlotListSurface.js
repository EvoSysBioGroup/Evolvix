require('./../styles/PlotListSurface.css');
var Surface = require('famous/src/core/Surface');
var React = require('react/addons');
var _ = require('lodash');

var PlotList = React.createClass({
  sortPlots: function (plots) {
    return _.chain(plots).groupBy(function (name) {
      if (name.match(/Overview/)) return '0';
      if (name.match(/Fixed/)) return '2';
      return '1';
    }).map(function (item, index) {
      if (index !== 'overview') return item.sort(function (a, b) {
        return parseInt(a.match(/\d+/)) - parseInt(b.match(/\d+/));
      });
      else return item;
    }).flatten().value();
  },
  getInitialState: function () {
    var sortedPlots = this.sortPlots(this.props.run.plots);
    return {plots: sortedPlots, selected: -1};
  },
  getUrl: function (i) {
    var info = {
      plot: this.state.plots[i],
      rId: this.props.run.id,
      qId: this.props.run.questId
    };
    return _.template('/quest/${qId}/run/${rId}/plot/${plot}', info);
  },
  componentDidMount: function () {
    this.props.eventHandler.on('next', this.setNext);
    this.props.eventHandler.on('previous', this.setPrevious);
    this.setSelectedPlot(0);
  },
  setSelectedPlot: function (i) {
    var handler = this.props.eventHandler;
    this.setState({selected: i}, function () {
      handler.emit('plot-selected', this.getUrl(i));
    });
  },
  setNext: function () {
    var selected = this.state.selected;
    var len = this.state.plots.length;
    if (++selected < len) this.setSelectedPlot(selected);
  },
  setPrevious: function () {
    var selected = this.state.selected;
    if (--selected > -1) this.setSelectedPlot(selected);
  },
  render: function () {
    var handlePlotSelected = this.props.handlePlotSelected;
    var items = this.state.plots.map(function (plot, i) {
      return new PlotListItem({
        imgSrc: this.getUrl(i),
        name: plot,
        isSelected: (i === this.state.selected),
        onClick: function () {
          this.setSelectedPlot(i);
        }.bind(this)
      });
    }.bind(this));
    return React.DOM.ul(null, items);
  }
});

var PlotListItem = React.createClass({
  getCleanName: function () {
    return this.props.name.replace(/_/g, ' ').replace(/.png/, '');
  },
  componentDidUpdate: function() {
    if (this.props.isSelected) {
      var el = this.getDOMNode();
      var parent = el.parentNode.parentNode;
      var elRect = el.getBoundingClientRect();
      var parRect = parent.getBoundingClientRect();
      if (elRect.top < 50) parent.scrollTop = el.offsetTop;
      else if (elRect.bottom > parRect.height) el.scrollIntoView(false);
    }
  },
  render: function () {
    var cx = React.addons.classSet;
    var classes = cx({'plot-list-item': true, selected: this.props.isSelected});
    return React.DOM.li({onClick: this.props.onClick, className: classes},
      React.DOM.div(null, this.getCleanName()),
      React.DOM.img({src: this.props.imgSrc})
    );
  }
});

function PlotListSurface(options) {
  Surface.apply(this, arguments);
  this._run = options.run;
}

PlotListSurface.prototype = Object.create(Surface.prototype);
PlotListSurface.prototype.constructor = PlotListSurface;
PlotListSurface.prototype.elementClass = ['famous-surface', 'plot-list'];

PlotListSurface.prototype.deploy = function (target) {
  var component = PlotList({run: this._run, eventHandler: this});
  React.renderComponent(component, target);
};

module.exports = PlotListSurface;
