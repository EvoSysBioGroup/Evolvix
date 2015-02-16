var chai = require('chai');
var assert = chai.assert;

describe('AceSurface', function () {
  require('famous-polyfills');
  var AceSurface = require('./../../src/public/surfaces/AceSurface');
  var Engine = require('famous/src/core/Engine');
  var Timer = require('famous/src/utilities/Timer');
  var content = 'sUc1t9ovWV9aCbYgV9RW';
  var context, ace;

  before(function (done) {
    context = Engine.createContext();
    ace = new AceSurface({content: content});
    ace.on('deploy', done);
    context.add(ace);
  });
  it('should add an AceSurface to the DOM', function () {
    var el = document.querySelector('.ace-surface');
    assert(el);
  });
  it('should display the content passed to it', function () {
    var text_was_displayed = window.find(content);
    assert(text_was_displayed);
  });
  it('should be able to change the content', function (done) {
    ace.setContent('hello');
    Timer.after(function () {
      var text_was_displayed = window.find('hello');
      assert(text_was_displayed);
      done();
    }, 2);
  });
  it('should not allow modifications in read-only mode', function (done) {
    ace.setReadOnly(true);
    Timer.after(function () {
      assert(ace._editor.getReadOnly());
      done();
    }, 2);
  });
  it('should change modes by setting options', function (done) {
    ace.setOptions({readOnly: false});
    Timer.after(function () {
      assert(!ace._editor.getReadOnly());
      done();
    }, 2);
  });
});
