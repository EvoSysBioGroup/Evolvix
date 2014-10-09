var util = require('util');
var Stream = require('stream');

function StringStream(str) {
  this.data = str;
}

util.inherits(StringStream, Stream);

StringStream.prototype.resume = function () {
  this.emit('data', this.data);
  this.emit('end');
  this.emit('close');
};

StringStream.prototype.pause = function () {
};

StringStream.prototype.destroy = function () {
  delete this.data;
};

module.exports = StringStream;