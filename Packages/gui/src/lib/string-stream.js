let {Readable} = require('stream');

class StringStream extends Readable {
  constructor(data) {
    super();
    this.data = data;
  }
  resume() {
    this.emit('data', this.data);
    this.emit('end');
    this.emit('close');
  }
  destroy() {
    delete this.data;
  }
}

module.exports = StringStream;
