var chai = require('chai');
var assert = chai.assert;
var expect = chai.expect;

describe('NavItemSurface', function () {
  require('famous-polyfills');
  var NavItemSurface = require('./../../src/public/surfaces/NavItemSurface');
  var Engine = require('famous/src/core/Engine');
  var Timer = require('famous/src/utilities/Timer');
  var context, brand, icon, normal;

  function createRatchet(times, done) {
    var i = 0;
    return function () {if (++i >= times) done();};
  }

  before(function (done) {
    var ratchet = createRatchet(3, done);
    context = Engine.createContext();
    icon = new NavItemSurface({value: 'I', isIcon: true});
    brand = new NavItemSurface({value: 'brand', isBrand: true});
    normal = new NavItemSurface({value: 'normal'});
    icon.on('deploy', ratchet);
    brand.on('deploy', ratchet);
    normal.on('deploy', ratchet);
    context.add(icon);
    context.add(brand);
    context.add(normal);
  });
  it('should add all of the NavItemSurfaces to the DOM', function () {
    var numNavItems = document.querySelectorAll('.nav-item').length;
    expect(numNavItems).to.equal(3);
  });
  it('should apply the correct css selectors to the nav-items', function () {
    var numIcons = document.querySelectorAll('.icon').length;
    var numBrands = document.querySelectorAll('.brand').length;
    expect(numIcons).to.equal(1);
    expect(numBrands).to.equal(1);
  });
  it('should respond to clicks', function (done) {
    var ratchet = createRatchet(3, done);
    icon.on('click', ratchet);
    brand.on('click', ratchet);
    normal.on('click', ratchet);

    icon._currentTarget.click();
    brand._currentTarget.click();
    normal._currentTarget.click();
  });
  it('should respond to active/inactive toggling', function (done) {
    icon.emit('inactive');
    brand.emit('inactive');
    normal.emit('inactive');
    Timer.after(function () {
      var numInactive = document.querySelectorAll('.inactive').length;
      expect(numInactive).to.equal(3);
      icon.emit('active');
      brand.emit('active');
      normal.emit('active');
      done();
    },2);
  });
  it('should update the content when changed', function (done) {
    icon.setValue('rgnCRBVoNprf6uQ7KWyz');
    brand.setValue('LuGccmQ7VBE1ggua135n');
    normal.setValue('UcJudrr6NLO32Te0ePqr');
    Timer.after(function () {
      expect(icon._currentTarget.value).to.equal('rgnCRBVoNprf6uQ7KWyz');
      expect(brand._currentTarget.value).to.equal('LuGccmQ7VBE1ggua135n');
      expect(normal._currentTarget.value).to.equal('UcJudrr6NLO32Te0ePqr');
      done();
    }, 2);
  });
});
