var chai = require('chai');
var assert = chai.assert;

describe('ConsoleSurface', function () {
  require('famous-polyfills');
  require('famous/src/core/famous.css');
  var ConsoleSurface = require('./../../src/public/surfaces/ConsoleSurface');
  var Engine = require('famous/src/core/Engine');
  var Timer = require('famous/src/utilities/Timer');
  var content = 'sUc1t9ovWV9aCbYgV9RW';
  var context, log;

  before(function (done) {
    context = Engine.createContext();
    log = new ConsoleSurface({log: content});
    log.on('deploy', done);
    context.add(log);
  });
  it('should add an ConsoleSurface to the DOM', function () {
    var el = document.querySelector('.log-surface');
    assert(el);
  });
  it('should display the text passed to it', function () {
    var text_was_displayed = window.find(content);
    assert(text_was_displayed);
  });
});
