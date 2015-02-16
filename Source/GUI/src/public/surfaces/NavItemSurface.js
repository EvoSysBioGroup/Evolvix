require('./../styles/NavItemSurface.css');
var InputSurface = require('famous/src/surfaces/InputSurface');

function NavItemSurface(options) {
  options.type = 'button';
  options.size = [(options.width) ? options.width : 60, undefined];
  InputSurface.apply(this, arguments);
  if (options.isBrand) this.addClass('brand');
  if (options.isIcon) this.addClass('icon');
  this.on('active', function () {
    this.removeClass('inactive');
  }.bind(this));
  this.on('inactive', function () {
    this.addClass('inactive');
  }.bind(this));
}

NavItemSurface.prototype = Object.create(InputSurface.prototype);
NavItemSurface.prototype.constructor = NavItemSurface;
NavItemSurface.prototype.elementClass = ['famous-surface', 'nav-item'];

module.exports = NavItemSurface;
