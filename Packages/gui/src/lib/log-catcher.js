import {Readable} from 'stream';

export default class LogCatcher extends Readable {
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
