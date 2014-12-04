require('./styles');
require('./widget.css');
require('famous-polyfills');
var ContainerSurface = require('famous/surfaces/ContainerSurface');
var SequentialLayout = require('famous/views/SequentialLayout');
var InputSurface = require('famous/surfaces/InputSurface');
var Transform = require('famous/core/Transform');
var Modifier = require('famous/core/Modifier');
var Surface = require('famous/core/Surface');
var Engine = require('famous/core/Engine');

var mainContext = Engine.createContext();

var surface = new Surface({
  size: [180, 180], properties: {backgroundColor: 'red'}
});

var container = new ContainerSurface({classes: ['quest-item'], size: [180, 220]});
var layout = new SequentialLayout;

var nameContainer = new ContainerSurface({size: [180, 40]});

var optionsButton = new InputSurface({
  properties: {fontSize: '24px'},
  type: 'button',
  size: [32, 32],
  value: '\u205D'
});
var optionsModifier = new Modifier({
  transform: Transform.translate(4, 4)
});
var nameModifier = new Modifier({
  transform: Transform.translate(40, 0)
});
var name = new Surface({
  content: 'Name', size: [140, 40],
  properties: {
    lineHeight: '40px'
  }
});

nameContainer.add(optionsModifier).add(optionsButton);
nameContainer.add(nameModifier).add(name);


layout.sequenceFrom([surface, nameContainer]);

container.add(layout);
mainContext.add(container);
