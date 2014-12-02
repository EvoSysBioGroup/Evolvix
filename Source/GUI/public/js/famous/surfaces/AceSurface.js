var Surface = require('famous/core/Surface');
var ace = require('brace');

function AceSurface(options) {
  Surface.apply(this, arguments);
  if (options && options.content) this._content = options.content;
  if (options && options.readOnly) this.elementClass.push('read-only');
}

AceSurface.prototype = Object.create(Surface.prototype);
AceSurface.prototype.constructor = AceSurface;
AceSurface.prototype.elementClass = ['famous-surface'];

AceSurface.prototype.deploy = function (target) {
  this._editor = ace.edit(target);
  this._editor.setValue(this._content);
  this._editor.moveCursorTo(0, 0);
  this._editor.setReadOnly(this.elementClass.indexOf('read-only') >= 0);
};

AceSurface.prototype.commit = function (context) {
  var oldSize = this._size ? this._size : [];
  var newSize = context.size ? context.size : [];
  var triggerResize = (oldSize[0] !== newSize[0] || oldSize[1] !== newSize[1]);
  var result = Surface.prototype.commit.apply(this, arguments);
  if (triggerResize) this._editor.resize(true);
  return result;
};

module.exports = AceSurface;
