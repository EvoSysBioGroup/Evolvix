var $ = require('NodObjC');
var path = require('path');
var exec = require('child_process').exec;

require('uvcf').ref();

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


module.exports = function (port, callback) {
  port = port || 3000;
  var pool = $.NSAutoreleasePool('alloc')('init');
  var app  = $.NSApplication('sharedApplication');
  var AppDelegate = $.NSObject.extend('AppDelegate');

  AppDelegate.addMethod('applicationDidFinishLaunching:', 'v@:@', appDidFinishLaunching);
  AppDelegate.addMethod('openInBrowser:', 'v@:@', openInBrowser);
  AppDelegate.register();

  callback();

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
    var command = 'open http://localhost:' + port;
    exec(command, function (err, stdout, stderr) {
      if (err) console.log(err);
    }, function (err) {
      console.log(err);
    });
  }
};
