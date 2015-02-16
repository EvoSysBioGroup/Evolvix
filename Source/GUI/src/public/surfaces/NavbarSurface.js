require('./../styles/NavbarSurface.css');
var ContainerSurface = require('famous/src/surfaces/ContainerSurface');
var FlexibleLayout = require('famous/src/views/FlexibleLayout');
var Surface = require('famous/src/core/Surface');

function NavbarSurface(options) {
  ContainerSurface.apply(this, arguments);
  this.layout = new FlexibleLayout({direction:0});
  this.add(this.layout);
}

NavbarSurface.prototype = Object.create(ContainerSurface.prototype);
NavbarSurface.prototype.constructor = NavbarSurface;
NavbarSurface.prototype.elementClass = ['famous-surface', 'navbar'];

NavbarSurface.prototype.sequenceFrom = function (left, right) {
  left = left || [];
  right = right || [];
  var spacer = new Surface;
  var ratios = left.map(function () {return true;}).concat(1,
    right.map(function () {return true;}));
  this.layout.setRatios(ratios);
  this.layout.sequenceFrom(left.concat(spacer, right));
};

module.exports = NavbarSurface;
