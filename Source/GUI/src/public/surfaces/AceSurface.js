require('./../styles/AceSurface.css');
var Surface = require('famous/src/core/Surface');
var ace = require('brace');
var _ = require('lodash');

function AceSurface(options) {
  Surface.apply(this, arguments);
  if (options && options.content) this.content = options.content;
  if (options && options.readOnly) this._readOnly = true;
  this._aceDirty = true;
}

AceSurface.prototype = Object.create(Surface.prototype);
AceSurface.prototype.constructor = AceSurface;
AceSurface.prototype.elementClass = ['famous-surface', 'ace-surface'];

AceSurface.prototype.deploy = function (target) {
  this._editor = ace.edit(target);
  this._editor.setValue(this.content);
  this._editor.moveCursorTo(0, 0);
};

AceSurface.prototype.commit = function (context) {
  var oldSize = this._size ? this._size : [];
  var newSize = context.size ? context.size : [];
  var sizeDirty = (oldSize[0] !== newSize[0] || oldSize[1] !== newSize[1]);
  Surface.prototype.commit.apply(this, arguments);
  if (sizeDirty) this._editor.resize(true);
  if (this._aceDirty) {
    this._editor.setReadOnly(this._readOnly);
    if (this._readOnly) this.addClass('read-only');
    else this.removeClass('read-only');
  }
};

AceSurface.prototype.setReadOnly = function (readOnly) {
  this._readOnly = readOnly;
  this._aceDirty = true;
};

AceSurface.prototype.setOptions = function (options) {
  if (!options) return;
  if (typeof options.readOnly === 'boolean') this.setReadOnly(options.readOnly);
  Surface.prototype.setOptions.apply(this, arguments);
};

module.exports = AceSurface;
