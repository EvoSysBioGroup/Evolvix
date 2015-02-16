require('./styles');
require('famous-polyfills');
var NavItemSurface = require('./surfaces/NavItemSurface');
var NavbarSurface = require('./surfaces/NavbarSurface');
var HeaderFooter = require('famous/src/views/HeaderFooterLayout');
var ImageSurface = require('famous/src/surfaces/ImageSurface');
var Transform = require('famous/src/core/Transform');
var Modifier = require('famous/src/core/Modifier');
var Surface = require('famous/src/core/Surface');
var Engine = require('famous/src/core/Engine');

var ajax = require('ajax-promise');
var open = require('./util/open-link');
var _ = require('lodash');

var mainContext = Engine.createContext();

var message = new Surface({
  classes: ['message'], content: 'Your quest is still running...'
});

var messageMod = new Modifier({
  size: [500, 50], origin: [0.5, 0.5], align: [0.5, 0.1]
});

var logo = new ImageSurface({
  size: [240, 240], classes: ['logo'], content: '/img/logo.png'
});

var initialTime = Date.now();
var centerSpinModifier = new Modifier({
  origin: [0.5, 0.5], align: [0.5, 0.5],
  transform : function () {
    return Transform.multiply(
      Transform.rotateZ(-(Math.PI / 4)),
      Transform.rotateY(0.0008 * (Date.now() - initialTime))
    );
  }
});

var brand = new NavItemSurface({value: 'Evolvix', width: 120, isBrand: true});
var help = new NavItemSurface({value: 'Help'});

brand.on('click', open('/'));
help.on('click', open('/docs'));

var navbar = new NavbarSurface({size: [undefined, 50]});
navbar.sequenceFrom([brand, help]);

var app = new HeaderFooter;

app.header.add(navbar);
app.content.add(messageMod).add(message);
app.content.add(centerSpinModifier).add(logo);

mainContext.add(app);

setInterval(function () {
  var url = _.template('/quest/${questId}/run/${id}', run);
  ajax.get(url).then(function (res) {
    if (res.status !== 'running') location.reload();
  });
}, 2500);
