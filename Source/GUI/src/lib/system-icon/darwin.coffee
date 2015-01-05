open = require '../open'
clipboard = require 'copy-paste'
{join} = require 'path'
fs = require 'fs'
$ = require 'NodObjC'

ROOT_PATH = join __dirname, '..', '..', '..'
QUEST_PATH = join ROOT_PATH, 'quests'
LOGO_PATH = join ROOT_PATH, 'public', 'img',  'logo-xs.tiff'
[URL, VERSION] = process.argv[2...]

log = fs.createReadStream '../../../log.txt'
log.on 'data', (data) ->
  clipboard.copy data

$.framework 'Cocoa'

loadImage = (path) ->
  img = $.NSImage('alloc') 'initWithContentsOfFile', $(path)
  img 'setTemplate', true
  return img

newMenuItem = (name, action = 'nil', shortcut = '') ->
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
  menu 'addItem', newMenuItem("Evolvix v#{VERSION}")
  menu 'addItem', newMenuItem("Running at #{URL}")
  menu 'addItem', newMenuItem('Open in Browser', 'openInBrowser:')
  menu 'addItem', newMenuItem('Copy Address', 'copyAddress:')
  menu 'addItem', newMenuItem('Open Quest Folder', 'openQuestDirectory:')
  menu 'addItem', newMenuItem('Quit Evolvix', 'terminate:')
  statusMenu 'setImage', loadImage(LOGO_PATH)
  statusMenu 'setHighlightMode', true
  statusMenu 'setMenu', menu
  statusMenu 'retain'

AppDelegate.register()
app 'setDelegate', AppDelegate('alloc')('init')
app 'activateIgnoringOtherApps', true
app 'run'
pool 'release'
