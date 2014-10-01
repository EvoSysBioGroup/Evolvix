var $ = require('NodObjC');
var path = require('path');
var launchBrowser = require('./launch-browser');

var assetPath = path.join(__dirname, '..', 'public', 'img');
var logoPath = path.join(assetPath, 'logo-xs.tiff');
var altLogoPath = path.join(assetPath, 'logo-xs-alt.tiff');

$.framework('Cocoa');

function loadImage(imagePath) {
  return $.NSImage('alloc')('initWithContentsOfFile', $(imagePath));
}

function newMenuItem(name, action, shortcut) {
  shortcut = shortcut || '';
  return $.NSMenuItem('alloc')(
    'initWithTitle', $(name),
    'action', action,
    'keyEquivalent', $(shortcut)
  )('autorelease');
}
// Assign URL to the argument passed when it is forked.
var url = process.argv[2];
// When NodObjC gets it's act together we should be able to use the export directly...
//module.exports = function (url) {
  var pool = $.NSAutoreleasePool('alloc')('init');
  var app  = $.NSApplication('sharedApplication');
  var AppDelegate = $.NSObject.extend('AppDelegate');

  AppDelegate.addMethod('applicationDidFinishLaunching:', 'v@:@', appDidFinishLaunching);
  AppDelegate.addMethod('openInBrowser:', 'v@:@', openInBrowser);
  AppDelegate.register();

  var delegate = AppDelegate('alloc')('init');
  app('setDelegate', delegate);
  app('activateIgnoringOtherApps', true);
  app('run');
  pool('release');

  function appDidFinishLaunching() {
    var systemStatusBar = $.NSStatusBar('systemStatusBar');
    var statusMenu = systemStatusBar('statusItemWithLength', $.NSVariableStatusItemLength);
    var menu = $.NSMenu('alloc')('init')('autorelease');

    menu('addItem', newMenuItem('Open in browser', 'openInBrowser:'));
    menu('addItem', newMenuItem('Quit', 'terminate:'));

    statusMenu('setImage', loadImage(logoPath));
    statusMenu('setAlternateImage', loadImage(altLogoPath));
    statusMenu('setHighlightMode', true);
    statusMenu('setMenu', menu);
    statusMenu('retain');
  }

  function openInBrowser() {
    launchBrowser(url);
  }
//};
