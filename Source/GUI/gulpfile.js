var browserify = require('browserify');
var streamify = require('gulp-streamify');
var six2five = require('6to5ify');
var mochify = require('mochify');
var devnull = require('dev-null');
var traceur = require('gulp-traceur');
var source = require('vinyl-source-stream');
var coffee = require('gulp-coffee');
var gulpif = require('gulp-if');
var uglify = require('gulp-uglify');
var async = require('async');
var glob = require('glob');
var gulp = require('gulp');
var path = require('path');
var sh = require('shelljs');
var _ = require('lodash');

var PLATFORM = require('os').platform();

var ROOT_DIR = path.join(__dirname);
var PACKAGE_DIR = path.join(ROOT_DIR, '..', '..', 'Packages');

function reactify(file) {
  return require('reactify')(file, {es6: true});
}

gulp.task('test', function (callback) {
  glob('./test/public/*.js', function (err, tests) {
    async.each(tests, function (test, callback) {
      // this needs to suppress the streaming output since it can interleave
      // with other parallel running tests. It collects the output at the end
      // and prints it out all together
      mochify(test, {
        transform: ['cssify'], output: devnull(), reporter: 'spec',
        phantomjs: './node_modules/.bin/phantomjs'
      }).bundle(function (err, output) {
        console.log(output.toString());
        return callback();
      });
    }, callback);
  });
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
    sh.exec('vcbuild.bat nosign release');
    sh.cp(path.join(node_dir, 'Release', 'node.exe'), target);
  }
  sh.popd();
  callback();
});

gulp.task('browserify', function (callback) {
  glob('./src/public/*.js', function (err, files) {
    if (err) throw err;
    async.each(files, function (file, callback) {
      var base_name = path.basename(file);
      browserify({debug: true})
        .transform(six2five)
        .require(file, {entry: true})
        .bundle()
        .pipe(source(base_name))
        // .pipe(streamify(uglify()))
        .pipe(gulp.dest('./build/public'))
        .on('end', callback);
    }, callback);
  });
});

gulp.task('build', function () {
  gulp.src(['./src/**', '!./src/public/**'])
    .pipe(gulpif(/[.]coffee$/, coffee()))
    .pipe(gulpif(/[.]js$/, traceur()))
    .pipe(gulp.dest('./build'));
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
      'install'
    ].join(' '));
    sh.exec([
      path.join('bin', PLATFORM, 'node', 'bin', 'node'),
      path.join('bin', PLATFORM, 'node', 'lib', 'node_modules', 'npm', 'cli.js'),
      'install NodObjC'
    ].join(' '));
  }
});
