var InputSurface = require('famous/surfaces/InputSurface');
var _ = require('lodash');

function NavItemSurface(options) {
  options.type = 'button';
  options.size = [(options.width) ? options.width : 50, undefined];
  InputSurface.apply(this, arguments);
  if (options.isBrand) this.classList = ['brand'].concat(this.classList);
  if (options.isIcon) this.classList = ['icon'].concat(this.classList);
  apple = this;
  this.on('active', function () {
    this._element.classList.remove('inactive');
  }.bind(this));
  this.on('inactive', function () {
    this._element.classList.add('inactive');
  }.bind(this));
}

NavItemSurface.prototype = Object.create(InputSurface.prototype);
NavItemSurface.prototype.constructor = NavItemSurface;
NavItemSurface.prototype.elementClass = ['famous-surface', 'nav-item'];

module.exports = NavItemSurface;
