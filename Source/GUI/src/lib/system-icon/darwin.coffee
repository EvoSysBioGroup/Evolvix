$ = require 'NodObjC'
{join} = require 'path'
launchBrowser = require './launch-browser'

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

AppDelegate.addMethod 'applicationDidFinishLaunching:', 'v@:@', appDidFinishLaunching
AppDelegate.addMethod 'openInBrowser:', 'v@:@', ->
  launchBrowser URL
AppDelegate.register()

app 'setDelegate', AppDelegate('alloc')('init')
app 'activateIgnoringOtherApps', true
app 'run'
pool 'release'

appDidFinishLaunching = ->
  systemStatusBar = $.NSStatusBar 'systemStatusBar'
  statusMenu = systemStatusBar 'statusItemWithLength', 22
  menu = $.NSMenu('alloc')('init') 'autorelease'
  menu 'addItem', newMenuItem('Open in browser', 'openInBrowser:')
  menu 'addItem', newMenuItem('Quit', 'terminate:')

  statusMenu 'setImage', loadImage(LOGO_PATH)
  statusMenu 'setHighlightMode', true
  statusMenu 'setMenu', menu
  statusMenu 'retain'
