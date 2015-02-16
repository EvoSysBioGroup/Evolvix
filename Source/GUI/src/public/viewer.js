require('./styles');
require('famous-polyfills');
var RunViewerSidebarSurface = require('./surfaces/RunViewerSidebarSurface');
var NavItemSurface = require('./surfaces/NavItemSurface');
var NavbarSurface = require('./surfaces/NavbarSurface');
var SidebarLayout = require('./surfaces/SidebarLayout');
var HeaderFooter = require('famous/src/views/HeaderFooterLayout');
var ImageSurface = require('famous/src/surfaces/ImageSurface');
var SplitLayout = require('./surfaces/SplitLayout');
var AceSurface = require('./surfaces/AceSurface');
var Engine = require('famous/src/core/Engine');
var open = require('./util/open-link');


var mainContext = Engine.createContext();

var navbar = new NavbarSurface({size: [undefined, 50]});

var brand = new NavItemSurface({value: 'Evolvix', width: 120, isBrand: true});
var help = new NavItemSurface({value: 'Help'});
var quest = new NavItemSurface({value: 'Quest', width: 70});
var plots = new NavItemSurface({value: 'Plots', width: 70});
var rotate = new NavItemSurface({classes: ['rotate', 'vert']});

var plot = new ImageSurface({classes: ['plot']});
var source = new AceSurface({content: run.source, readOnly: true});
var split = new SplitLayout;

navbar.sequenceFrom([brand, help], [quest, plots, rotate]);
split.sequenceFrom([plot, source]);

brand.on('click', open('/'));
help.on('click', open('/docs'));

plots.on('click', function (e) {
  split.emit('toggle-left', function (state) {
    plots.emit((state > 0) ? 'active' : 'inactive');
  });
});

quest.on('click', function (e) {
  split.emit('toggle-right', function (state) {
    quest.emit((state > 0) ? 'active' : 'inactive');
  });
});

rotate.on('click', function (e) {
  split.emit('rotate', function (o) {
    rotate.setOptions({classes: ['rotate', (o === 1) ? 'vert' : 'horiz']});
  });
});

var sidebar = new RunViewerSidebarSurface({run: run, size: [240, undefined]});
sidebar.on('plot-selected', plot.setContent.bind(plot));

var layout = new SidebarLayout;
layout.sequenceFrom([sidebar, split]);

Engine.on('keydown', function (event) {
  var inputIsFocused = document.activeElement.classList.contains('annotation');
  var code = event.keyCode;
  var character = String.fromCharCode(code);
  if (/[a-z0-9]/i.test(character) && !event.altKey
    && !event.ctrlKey && !event.metaKey) sidebar.emit('focus');
  else if (code === 27) sidebar.emit('blur');
  else if (!inputIsFocused) if (code === 39 || code === 40) {
    sidebar.emit('next');
    event.preventDefault();
  } else if (code === 37 || code === 38) {
    sidebar.emit('previous');
    event.preventDefault();
  }
});

var app = new HeaderFooter;
app.header.add(navbar);
app.content.add(layout);
mainContext.add(app);
