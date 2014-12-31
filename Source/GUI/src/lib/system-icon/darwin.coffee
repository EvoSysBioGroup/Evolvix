open = require './open'
clipboard = require 'copy-paste'
{join} = require 'path'
$ = require 'NodObjC'

ROOT_PATH = join __dirname, '..', '..', '..'
QUEST_PATH = join ROOT_PATH, 'quests'
LOGO_PATH = join ROOT_PATH, 'public', 'img',  'logo-xs.tiff'
[URL, VERSION] = process.argv[2...]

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
  open URL
AppDelegate.addMethod 'openQuestDirectory:', 'v@:@', ->
  open QUEST_PATH
AppDelegate.addMethod 'copyAddress:', 'v@:@', ->
  clipboard.copy URL
AppDelegate.addMethod 'applicationDidFinishLaunching:', 'v@:@', ->
  systemStatusBar = $.NSStatusBar 'systemStatusBar'
  statusMenu = systemStatusBar 'statusItemWithLength', 22
  menu = $.NSMenu('alloc')('init') 'autorelease'
  menu 'addItem', newMenuItem('Open in browser', 'openInBrowser:')
  menu 'addItem', newMenuItem('Copy address', 'copyAddress:')
  menu 'addItem', newMenuItem('Open quest folder', 'openQuestDirectory:')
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
