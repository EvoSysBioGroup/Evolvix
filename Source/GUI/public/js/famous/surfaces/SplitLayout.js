var ContainerSurface = require('famous/surfaces/ContainerSurface');
var FlexibleLayout = require('famous/views/FlexibleLayout');

function SplitLayout(options) {
  options = options || {};
  ContainerSurface.apply(this, arguments);
  this.direction = options.direction || 1;
  this.ratios = [1, 1];
  this.layout = new FlexibleLayout({
    direction: this.direction, ratios: this.ratios,
    transition: {curve: 'easeInOut', duration: 200}
  });
  this.on('toggle-left', function (callback) {
    if (this.ratios[1] === 1) {
      this.ratios[0] = (this.ratios[0] + 1) % 2;
      this.layout.setRatios(this.ratios);
      return callback(this.ratios[0]);
    }
  });
  this.on('toggle-right', function (callback) {
    if (this.ratios[0] === 1) {
      this.ratios[1] = (this.ratios[1] + 1) % 2;
      this.layout.setRatios(this.ratios);
      return callback(this.ratios[1]);
    }
  });
  this.on('rotate', function (callback) {
    this.direction = (this.direction + 1) % 2;
    this.layout.setOptions({direction: this.direction});
    callback(this.direction);
  });
  this.add(this.layout);
}
SplitLayout.prototype = Object.create(ContainerSurface.prototype);
SplitLayout.prototype.constructor = SplitLayout;

SplitLayout.prototype.sequenceFrom = function (surfaces) {
  this.layout.sequenceFrom(surfaces);
};

module.exports = SplitLayout;
