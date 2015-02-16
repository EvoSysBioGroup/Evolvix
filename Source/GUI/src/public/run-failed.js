require('./styles');
require('famous-polyfills');
var Engine = require('famous/src/core/Engine');
var Surface = require('famous/src/core/Surface');
var HeaderFooterLayout = require('famous/src/views/HeaderFooterLayout');

var SplitLayout = require('./surfaces/SplitLayout');
var NavbarSurface = require('./surfaces/NavbarSurface');
var NavItemSurface = require('./surfaces/NavItemSurface');
var AceSurface = require('./surfaces/AceSurface');
var ConsoleSurface = require('./surfaces/ConsoleSurface');

var open = require('./util/open-link');

var mainContext = Engine.createContext();

var brand = new NavItemSurface({value: 'Evolvix', width: 120, isBrand: true});
var help = new NavItemSurface({value: 'Help'});

brand.on('click', open('/'));
help.on('click', open('/docs'));

var navbar = new NavbarSurface({size: [undefined, 50]});
navbar.sequenceFrom([brand, help]);

var log = new ConsoleSurface({log: run.log});
var src = new AceSurface({content: run.source, readOnly: true});

var layout = new SplitLayout;
layout.sequenceFrom([log, src]);

var app = new HeaderFooterLayout();

app.header.add(navbar);
app.content.add(layout);
mainContext.add(app);
