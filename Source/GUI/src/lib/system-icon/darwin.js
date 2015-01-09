const clipboard = require('copy-paste');
const path = require('path');
const open = require('../open');
const fs = require('fs');
const $ = require('NodObjC');

const ROOT_PATH = path.join(__dirname, '..', '..', '..');
const QUEST_PATH = path.join(ROOT_PATH, 'quests');
const LOGO_PATH = path.join(ROOT_PATH, 'public', 'img',  'logo-xs.tiff');
const [ , ,URL, VERSION] = process.argv;

$.framework('Cocoa');

function loadImage(path) {
  let img = $.NSImage('alloc')('initWithContentsOfFile', $(path));
  img('setTemplate', true);
  return img;
};

function newMenuItem(name, action = 'nil', shortcut = '') {
  return $.NSMenuItem('alloc')(
    'initWithTitle', $(name),
    'action', action,
    'keyEquivalent', $(shortcut)
  )('autorelease');
}

let pool = $.NSAutoreleasePool('alloc')('init');
let app = $.NSApplication('sharedApplication');
let AppDelegate = $.NSObject.extend('AppDelegate');
AppDelegate.addMethod('openInBrowser:', 'v@:@', () => {
  open(URL);
});
AppDelegate.addMethod('openQuestDirectory:', 'v@:@', () => {
  open(QUEST_PATH);
});
AppDelegate.addMethod('openConsole:', 'v@:@', () => {
  process.send({type: 'console'});
});
AppDelegate.addMethod('copyAddress:', 'v@:@', () => {
  clipboard.copy(URL);
});
AppDelegate.addMethod('applicationDidFinishLaunching:', 'v@:@', () => {
  let systemStatusBar = $.NSStatusBar('systemStatusBar');
  let statusMenu = systemStatusBar('statusItemWithLength', 22);
  let menu = $.NSMenu('alloc')('init')('autorelease');
  menu('addItem', newMenuItem(`Evolvix v${VERSION}`));
  menu('addItem', newMenuItem(`Running at ${URL}`));
  menu('addItem', newMenuItem('Open in Browser', 'openInBrowser:'));
  menu('addItem', newMenuItem('Copy Address', 'copyAddress:'));
  menu('addItem', newMenuItem('Open Console', 'openConsole:'));
  menu('addItem', newMenuItem('Open Quest Folder', 'openQuestDirectory:'));
  menu('addItem', newMenuItem('Quit Evolvix', 'terminate:'));
  statusMenu('setImage', loadImage(LOGO_PATH));
  statusMenu('setHighlightMode', true);
  statusMenu('setMenu', menu);
  statusMenu('retain');
});
AppDelegate.register();
app('setDelegate', AppDelegate('alloc')('init'));
app('activateIgnoringOtherApps', true);
app('run');
pool('release');
