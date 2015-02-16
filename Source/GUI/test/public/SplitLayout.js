var chai = require('chai');
var assert = chai.assert;
var expect = chai.expect;

describe('SplitLayout', function () {
  require('famous-polyfills');
  require('famous/src/core/famous.css');
  var SplitLayout = require('./../../src/public/surfaces/SplitLayout');
  var Engine = require('famous/src/core/Engine');
  var Surface = require('famous/src/core/Surface');
  var Timer = require('famous/src/utilities/Timer');
  var a, b, context, layout;

  before(function (done) {
    a = new Surface({classes:['a']});
    b = new Surface({classes:['b']});
    context = Engine.createContext();
    layout = new SplitLayout({size: [500, 500], duration: 0});
    layout.sequenceFrom([a, b]);
    layout.on('deploy', done);
    context.add(layout);
  });
  it('should add an SplitLayout to the DOM', function () {
    assert(document.querySelector('.split-layout'));
    assert(document.querySelector('.a'));
    assert(document.querySelector('.b'));
  });
  it('should have two equal width surfaces', function () {
    expect(a.getSize()).to.eql(b.getSize());
  });
  it('should respond to toggling the left surface', function (done) {
    layout.emit('toggle-left');
    Timer.after(function () {
      expect(a.getSize()).to.eql([500, 0]);
      expect(b.getSize()).to.eql([500, 500]);
      done();
    }, 2);
  });
  it('should not toggle the right surface when left is inactive', function (d) {
    layout.emit('toggle-right');
    Timer.after(function () {
      expect(a.getSize()).to.eql([500, 0]);
      expect(b.getSize()).to.eql([500, 500]);
      d();
    }, 2);
  });
  it('should respond to toggling the right surface', function (done) {
    layout.emit('toggle-left');
    layout.emit('toggle-right');
    Timer.after(function () {
      expect(a.getSize()).to.eql([500, 500]);
      expect(b.getSize()).to.eql([500, 0]);
      done();
    }, 2);
  });
  it('should not toggle the left surface when right is inactive', function (d) {
    layout.emit('toggle-left');
    Timer.after(function () {
      expect(a.getSize()).to.eql([500, 500]);
      expect(b.getSize()).to.eql([500, 0]);
      d();
    }, 2);
  });
  it('should rotate when triggered', function (done) {
    layout.emit('toggle-right');
    layout.emit('rotate');
    Timer.after(function () {
      expect(a.getSize()).to.eql([250, 500]);
      expect(b.getSize()).to.eql([250, 500]);
      done();
    }, 2);
  });
});
