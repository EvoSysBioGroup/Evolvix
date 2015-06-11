var browserify = require('gulp-browserify');
var mochify = require('mochify');
var devnull = require('dev-null');
var traceur = require('gulp-traceur');
var coffee = require('gulp-coffee');
var gulpif = require('gulp-if');
var webpack = require('gulp-webpack');
var gulp = require('gulp');
var named = require('vinyl-named');
var path = require('path');
var sh = require('shelljs');
var _ = require('lodash');

var PLATFORM = require('os').platform();

var ROOT_DIR = path.join(__dirname);
var PACKAGE_DIR = path.join(ROOT_DIR, '..', '..', 'Packages');

function testEach(/* ...paths, callback */) {
  var paths = _.initial(arguments);
  var callback = _.last(arguments);
  var len = paths.length;
  var i = 0;
  var cumulative = '';
  paths.forEach(function (path) {
    mochify(path, {
      transform: ['famousify', 'cssify'],
      output: devnull(), reporter: 'spec',
      phantomjs: './node_modules/.bin/phantomjs'
    }).bundle(function (err, output) {
      cumulative += output.toString();
      if (++i >= len) {
        console.log(cumulative);
        return callback();
      }
    });
  });
}


gulp.task('test', function (callback) {
  testEach(
    './test/public/ConsoleSurface.js',
    './test/public/NavItemSurface.js',
    './test/public/SplitLayout.js',
    './test/public/AceSurface.js',
    callback
  );
});

gulp.task('build-node', function (callback) {
  var target = path.join(ROOT_DIR, 'bin', PLATFORM, 'node');
  var node_dir = path.join(PACKAGE_DIR, 'node', '0.10.32');
  sh.pushd(node_dir);
  sh.mkdir('-p', target);
  if (PLATFORM === 'linux' || PLATFORM === 'darwin') {
    sh.exec(_.template('./configure --prefix=${target}', {target: target}));
    sh.exec('make');
    sh.exec('make install');
  } else if (PLATFORM === 'win32') {
    sh.exec('call "%VS120COMNTOOLS%vsvars32.bat"');
    sh.exec('vcbuild.bat nosign release');
    sh.cp(path.join(node_dir, 'Release', 'node.exe'), target);
    sh.cp('-r', path.join(node_dir, 'deps'), target);
  }
  sh.popd();
  callback();
});

gulp.task('webpack', function (callback) {
  gulp.src('./src/public/index.js')
    .pipe(named())
    .pipe(webpack({
      module: {
        loaders: [
          {
            loader: 'babel', exclude: /node_modules/, query: {
              stage: 0, optional: ['runtime', 'es7.decorators']
            }
          }
        ]
      }
    }))
    .pipe(gulp.dest('./build/public'))
    .on('end', callback);
});

gulp.task('watch', function () {
  gulp.watch(['./src/public/**/*.js'], ['webpack']);
});

gulp.task('browserify', function (callback) {
  gulp.src('./src/public/*.js')
    .pipe(browserify({transform: ['famousify', 'cssify']}))
    .pipe(gulp.dest('./build/public/'))
    .on('end', callback);
});

gulp.task('build', function (callback) {
  gulp.src(['./src/**', '!./src/public/**'])
    .pipe(gulpif(/[.]coffee$/, coffee()))
    .pipe(gulpif(/[.]js$/, traceur()))
    .pipe(gulp.dest('./build'))
    .on('end', callback);
});

gulp.task('bundle', ['build', 'browserify', 'build-node'], function () {
  sh.rm('-rf', 'release');
  if (PLATFORM === 'darwin') {
    var res_dir = path.join('release', 'Evolvix.app', 'Contents', 'Resources');
    sh.mkdir('-p', 'release');
    sh.cp('-r', path.join('dist', PLATFORM, 'Evolvix.app'), 'release');
    sh.cp('-r', path.join('dist', 'quests'), res_dir);
    sh.mkdir('-p', path.join(res_dir, 'bin'));
    sh.cp('-r', path.join('bin', PLATFORM), path.join(res_dir, 'bin'));
    sh.cp('-r', path.join('bin', 'scripts'), path.join(res_dir, 'bin'));
    sh.cp('-r', 'build', res_dir);
    sh.cp('-r', 'public', res_dir);
    sh.cp('-r', 'src', res_dir);
    sh.cp('-r', 'views', res_dir);
    sh.cp('package.json', res_dir);
    sh.mkdir('-p', path.join(res_dir, 'tmp'));

    sh.pushd(res_dir);
    sh.ln('-s', 'quests', '../../../quests/');
    sh.exec([
      path.join('bin', PLATFORM, 'node', 'bin', 'node'),
      path.join('bin', PLATFORM, 'node', 'lib', 'node_modules', 'npm', 'cli.js'),
      'install',
      '--production'
    ].join(' '));
    sh.exec([
      path.join('bin', PLATFORM, 'node', 'bin', 'node'),
      path.join('bin', PLATFORM, 'node', 'lib', 'node_modules', 'npm', 'cli.js'),
      'install NodObjC'
    ].join(' '));
  } else if (PLATFORM === 'win32') {
    var res_dir = path.join('release', 'data');
    sh.mkdir('-p', 'release');
    sh.cp('-r', path.join('dist', PLATFORM, '*'), 'release');

    sh.cp('-r', path.join('dist', 'quests'), res_dir);
    sh.mkdir('-p', path.join(res_dir, 'bin'));
    sh.cp('-r', path.join('bin', PLATFORM), path.join(res_dir, 'bin'));
    sh.cp('-r', path.join('bin', 'scripts'), path.join(res_dir, 'bin'));
    sh.cp('-r', 'build', res_dir);
    sh.cp('-r', 'public', res_dir);
    sh.cp('-r', 'views', res_dir);
    sh.cp('package.json', res_dir);
    sh.mkdir('-p', path.join(res_dir, 'tmp'));

    sh.pushd(res_dir);
    sh.ln('-s', 'quests', '../quests');

    sh.exec([
      path.join('bin', PLATFORM, 'node', 'node.exe'),
      path.join('bin', PLATFORM, 'node', 'deps', 'npm', 'cli.js'),
      'install',
      '--production'
    ].join(' '));
    sh.exec([
      path.join('bin', PLATFORM, 'node', 'node.exe'),
      path.join('bin', PLATFORM, 'node', 'deps', 'npm', 'cli.js'),
      'install edge'
    ].join(' '));
  }
});

gulp.task('default', ['webpack', 'watch']);
