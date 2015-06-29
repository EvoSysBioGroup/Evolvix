const {Readable} = require('stream');

class LogCatcher extends Readable {
  constructor() {
    const write = process.stdout.write;
    super();
    process.stdout.write = (chunk, encoding, callback) => {
      this.push(chunk);
      write.call(process.stdout, chunk, encoding, callback);
    };
    process.stderr.write = (chunk, encoding, callback) => {
      this.push(chunk);
      write.call(process.stderr, chunk, encoding, callback);
    };
  }
  _read() {}
};
module.exports = LogCatcher;
