var ContainerSurface = require('famous/src/surfaces/ContainerSurface');
var FlexibleLayout = require('famous/src/views/FlexibleLayout');

function SplitLayout(options) {
  options = options || {};
  var duration = (typeof options.duration === 'number') ? options.duration : 200;
  ContainerSurface.apply(this, arguments);
  this.direction = options.direction || 1;
  this.ratios = [1, 1];
  this.layout = new FlexibleLayout({
    direction: this.direction, ratios: this.ratios,
    transition: {curve: 'easeInOut', duration: duration}
  });
  this.on('toggle-left', function (callback) {
    if (this.ratios[1] === 1) {
      this.ratios[0] = (this.ratios[0] + 1) % 2;
      this.layout.setRatios(this.ratios);
      if (callback) return callback(this.ratios[0]);
    }
  });
  this.on('toggle-right', function (callback) {
    if (this.ratios[0] === 1) {
      this.ratios[1] = (this.ratios[1] + 1) % 2;
      this.layout.setRatios(this.ratios);
      if (callback) return callback(this.ratios[1]);
    }
  });
  this.on('rotate', function (callback) {
    this.direction = (this.direction + 1) % 2;
    this.layout.setOptions({direction: this.direction});
    if (callback) return callback(this.direction);
  });
  this.add(this.layout);
}
SplitLayout.prototype = Object.create(ContainerSurface.prototype);
SplitLayout.prototype.constructor = SplitLayout;
SplitLayout.prototype.elementClass = ['famous-surface', 'split-layout'];

SplitLayout.prototype.sequenceFrom = function (surfaces) {
  this.layout.sequenceFrom(surfaces);
};

module.exports = SplitLayout;
