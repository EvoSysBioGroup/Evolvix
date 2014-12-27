launchBrowser = require './launch-browser'
clipboard = require 'copy-paste'
{join} = require 'path'
$ = require 'NodObjC'

LOGO_PATH = join __dirname, '..', 'public', 'img',  'logo-xs.tiff'
URL = process.argv[2]

$.framework 'Cocoa'

loadImage = (path) ->
  img = $.NSImage('alloc') 'initWithContentsOfFile', $(path)
  img 'setTemplate', true
  return img

newMenuItem = (name, action, shortcut = '') ->
  $.NSMenuItem('alloc')(
    'initWithTitle', $(name),
    'action', action,
    'keyEquivalent', $(shortcut)
  ) 'autorelease'

pool = $.NSAutoreleasePool('alloc') 'init'
app = $.NSApplication 'sharedApplication'
AppDelegate = $.NSObject.extend 'AppDelegate'
AppDelegate.addMethod 'openInBrowser:', 'v@:@', ->
  launchBrowser URL
AppDelegate.addMethod 'copyAddress:', 'v@:@', ->
  clipboard.copy URL
AppDelegate.addMethod 'applicationDidFinishLaunching:', 'v@:@', ->
  systemStatusBar = $.NSStatusBar 'systemStatusBar'
  statusMenu = systemStatusBar 'statusItemWithLength', 22
  menu = $.NSMenu('alloc')('init') 'autorelease'
  menu 'addItem', newMenuItem('Open in browser', 'openInBrowser:')
  menu 'addItem', newMenuItem('Copy address', 'copyAddress:')
  menu 'addItem', newMenuItem('Quit', 'terminate:')
  statusMenu 'setImage', loadImage(LOGO_PATH)
  statusMenu 'setHighlightMode', true
  statusMenu 'setMenu', menu
  statusMenu 'retain'

AppDelegate.register()
app 'setDelegate', AppDelegate('alloc')('init')
app 'activateIgnoringOtherApps', true
app 'run'
pool 'release'
