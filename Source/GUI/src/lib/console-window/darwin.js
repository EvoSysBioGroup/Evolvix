const $ = require('NodObjC');
// require('uvcf').ref();
$.import('Cocoa');
const WINDOW_SIZE = {x: 800, y: 400};

const pool = $.NSAutoreleasePool('alloc')('init');
const app = $.NSApplication('sharedApplication');

const appName = $('Evolvix Console');

app('setActivationPolicy', $.NSApplicationActivationPolicyAccessory);

const styleMask = $.NSTitledWindowMask |
                  $.NSResizableWindowMask |
                  $.NSClosableWindowMask;
const window = $.NSWindow('alloc')(
  'initWithContentRect', $.NSMakeRect(0, 0, WINDOW_SIZE.x, WINDOW_SIZE.y),
  'styleMask', styleMask,
  'backing', $.NSBackingStoreBuffered,
  'defer', false
)('autorelease');

const SCREEN_SIZE = window('screen')('frame').size;

window('cascadeTopLeftFromPoint', $.NSMakePoint(
  (SCREEN_SIZE.width / 2) - (WINDOW_SIZE.x / 2),
  (SCREEN_SIZE.height / 2) + (WINDOW_SIZE.y / 2))
);
window('setTitle', appName);
window('makeKeyAndOrderFront', window);

const scrollView = $.NSScrollView('alloc')(
  'initWithFrame', window('contentView')('frame')
)('autorelease');
const contentSize = scrollView('contentSize');

scrollView('setBorderType', $.NSNoBorder);
scrollView('setHasVerticalScroller', $.YES);
scrollView('setHasHorizontalScroller', $.NO);
scrollView('setAutoresizingMask', $.NSViewWidthSizable | $.NSViewHeightSizable);

const textView = $.NSTextView('alloc')(
  'initWithFrame', $.NSMakeRect(
    0, 0, contentSize.width, contentSize.height
  )
)('autorelease');
textView('setMinSize', $.NSMakeSize(0, contentSize.height));
textView('setMaxSize', $.NSMakeSize(Number.MAX_VALUE, Number.MAX_VALUE));
textView('setVerticallyResizable', $.YES);
textView('setHorizontallyResizable', $.NO);
textView('setAutoresizingMask', $.NSViewWidthSizable);
textView(
  'setFont', $.NSFont(
    'fontWithName', $('Courier'),
    'size', 12
  )
);
textView('setEditable', $.NO);
textView('textContainer')(
  'setContainerSize', $.NSMakeSize(contentSize.width, Number.MAX_VALUE)
);
textView('textContainer')('setWidthTracksTextView', $.YES);

scrollView('setDocumentView', textView);
window('setContentView', scrollView);
window('makeKeyAndOrderFront', null);
window('makeFirstResponder', textView);

const input = $.NSFileHandle('fileHandleWithStandardInput');

const AppDelegate = $.NSObject.extend('AppDelegate');
AppDelegate.addMethod('applicationDidFinishLaunching:', 'v@:@', (self) => {
  $.NSNotificationCenter('defaultCenter')(
    'addObserver', self,
    'selector', 'updateTextView:',
    'name', $.NSFileHandleReadCompletionNotification,
    'object', input
  );
  input('readInBackgroundAndNotify');
});
AppDelegate.addMethod('updateTextView:', 'v@:@', (self, sel, data) => {
  var str = $.NSString('alloc')(
    'initWithData', data('userInfo')(
      'objectForKey', $('NSFileHandleNotificationDataItem')
    ), 'encoding', $.NSUTF8StringEncoding
  );
  textView('textStorage')('mutableString')('appendString', str);
  input('readInBackgroundAndNotify');
});
AppDelegate.addMethod(
  'applicationShouldTerminateAfterLastWindowClosed:', 'B@:', () => {
    return true;
  }
);

AppDelegate.register();

app('setDelegate', AppDelegate('alloc')('init'));
app('activateIgnoringOtherApps', true);
app('run');
