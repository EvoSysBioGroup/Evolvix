var ContainerSurface = require('famous/surfaces/ContainerSurface');
var FlexibleLayout = require('famous/views/FlexibleLayout');

function SidebarLayout(options) {
  ContainerSurface.apply(this, arguments);
  this.layout = new FlexibleLayout({direction: 0, ratios: [true, 1]});
  this.add(this.layout);
}

SidebarLayout.prototype = Object.create(ContainerSurface.prototype);
SidebarLayout.prototype.constructor = SidebarLayout;
SidebarLayout.prototype.elementClass = ['famous-surface'];

SidebarLayout.prototype.sequenceFrom = function (surfaces) {
  this.layout.sequenceFrom(surfaces);
};

module.exports = SidebarLayout;
