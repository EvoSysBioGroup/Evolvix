var mochify = require('mochify');
var devnull = require('dev-null');
var fs = require('fs');
var gulp = require('gulp');

function test(path) {
  return mochify(path, {
    transform: ['famousify', 'cssify'],
    output: devnull(),
    reporter: 'spec',
    phantomjs: './node_modules/.bin/phantomjs'
  });
}

function createRatchet(num, cumulative) {
  var i = 0;
  return function (err, output) {
    cumulative += output.toString();
    if (++i >= num) console.log(cumulative);
  };
}

gulp.task('test', function () {
  var ratchet = createRatchet(4, '');
  test('./public/js/test/ConsoleSurface.js').bundle(ratchet);
  test('./public/js/test/AceSurface.js').bundle(ratchet);
  test('./public/js/test/NavItemSurface.js').bundle(ratchet);
  test('./public/js/test/SplitLayout.js').bundle(ratchet);
});
