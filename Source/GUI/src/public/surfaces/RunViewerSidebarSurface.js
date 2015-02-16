var ContainerSurface = require('famous/src/surfaces/ContainerSurface');
var TextareaSurface = require('famous/src/surfaces/TextareaSurface');
var PlotListSurface = require('./PlotListSurface');
var FlexibleLayout = require('famous/src/views/FlexibleLayout');
var EventFilter = require('famous/src/events/EventFilter');
var Transform = require('famous/src/core/Transform');
var LightBox = require('famous/src/views/Lightbox');
var Surface = require('famous/src/core/Surface');
var ajax = require('ajax-promise');
var _ = require('lodash');

var INACTIVE = [1, true, 0];
var ACTIVE   = [2, true, 1];

function RunViewerSidebarSurface(options) {
  this._run = options.run;
  this._active = false;
  ContainerSurface.apply(this, arguments);
  this.layout = new FlexibleLayout({
    transition: {curve: 'easeInOut', duration: 200},
    direction: 1,
    ratios: INACTIVE
  });

  this.plotList = new PlotListSurface({run: this._run});
  this.annotation = new AnnotationSurface({run: this._run});
  this.divider = new SidebarDividerSurface({size: [undefined, 24]});

  this.plotList.pipe(filter('plot-selected')).pipe(this._eventOutput);
  this.pipe(filter('next', 'previous')).pipe(this.plotList._eventOutput);
  this.annotation.pipe(filter('error', 'success')).pipe(this.divider._eventOutput);

  this.divider.on('click', this.toggle.bind(this));
  this.on('focus', this.focus.bind(this));
  this.on('blur', this.blur.bind(this));

  this.layout.sequenceFrom([this.plotList, this.divider, this.annotation]);
  this.add(this.layout);
}

RunViewerSidebarSurface.prototype = Object.create(ContainerSurface.prototype);
RunViewerSidebarSurface.prototype.constructor = RunViewerSidebarSurface;
RunViewerSidebarSurface.prototype.elementClass = ['famous-surface', 'sidebar'];
RunViewerSidebarSurface.prototype.blur = function () {
  this._active = false;
  this.layout.setRatios(INACTIVE);
  this.annotation.blur();
};
RunViewerSidebarSurface.prototype.focus = function () {
  this._active = true;
  this.layout.setRatios(ACTIVE);
  this.annotation.focus();
};
RunViewerSidebarSurface.prototype.toggle = function () {
  if (this._active) this.blur();
  else this.focus();
};

function AnnotationSurface(options) {
  this._run = options.run;
  options.value = this._run.annotation;
  TextareaSurface.apply(this, arguments);
  this.on('input', this._handleUpdate(1500));
}

AnnotationSurface.prototype = Object.create(TextareaSurface.prototype);
AnnotationSurface.prototype.constructor = AnnotationSurface;
AnnotationSurface.prototype.elementClass = ['famous-surface', 'annotation'];
AnnotationSurface.prototype._handleUpdate = function (interval) {
  var url = _.template('/quest/${questId}/run/${id}/annotation', run);
  var timeout;
  return function () {
    clearTimeout(timeout);
    timeout = setTimeout(function () {
      ajax.post(url, {annotation: this.getValue()}).then(function () {
        this.emit('success');
      }.bind(this)).catch(function () {
        this.emit('error');
      }.bind(this));
    }.bind(this), interval);
  }.bind(this);
};

function SidebarDividerSurface(options) {
  var _default = new Surface({classes: ['default']});
  var _error = new Surface({classes: ['error']});
  var _success = new Surface({classes: ['success']});
  ContainerSurface.apply(this, arguments);
  this.view = new LightBox({
    inTransform: Transform.rotateX(Math.PI),
    outTransform: Transform.rotateX(Math.PI),
    inOrigin: [0.5, 0.5], outOrigin: [0.5, 0.5],
    inTransition: {duration: 300, curve: 'linear'},
    outTransition: {duration: 300, curve: 'linear'},
    overlap: true
  });
  var flash = function (surface, time) {
    return function () {
      this.view.show(surface);
      setTimeout(function () {
        this.view.show(_default);
      }.bind(this), time);
    }.bind(this);
  }.bind(this);

  this.on('success', flash(_success, 1500));
  this.on('error', flash(_error, 1500));

  this.view.show(_default);
  this.add(this.view);
}

SidebarDividerSurface.prototype = Object.create(ContainerSurface.prototype);
SidebarDividerSurface.prototype.constructor = SidebarDividerSurface;
SidebarDividerSurface.prototype.elementClass = ['famous-surface', 'sidebar-divider'];

module.exports = RunViewerSidebarSurface;

function filter() {
  var terms = _.toArray(arguments);
  return new EventFilter(function (type) {
    return terms.some(equals(type));
  });
}

function equals(a) {
  return function (b) {
    return a === b;
  };
}
