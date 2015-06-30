var webpack = require('gulp-webpack');
var babel = require('gulp-babel');
var named = require('vinyl-named');
var gulp = require('gulp');
var path = require('path');
var sh = require('shelljs');
var _ = require('lodash');

var PLATFORM = require('os').platform();

var ROOT_DIR = path.join(__dirname);
var PACKAGE_DIR = path.join(ROOT_DIR, '..', '..', 'Packages');

var babel_config = {stage: 0, ignore: '*.cs', optional: ['runtime', 'es7.decorators']};

gulp.task('build-node', function (callback) {
  var target = path.join(ROOT_DIR, 'bin', PLATFORM, 'node');
  var node_dir = path.join(PACKAGE_DIR, 'node', 'node-v0.12.0');
  sh.pushd(node_dir);
  sh.mkdir('-p', target);
  if (PLATFORM === 'linux' || PLATFORM === 'darwin') {
    console.log('a')
    sh.exec(_.template('./configure --prefix=${target}')({target: target}));
    console.log('b')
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

gulp.task('webpack', function () {
  var task = gulp.src('./src/public/index.js')
    .pipe(named())
    .pipe(webpack({
      module: {
        loaders: [
          {loader: 'babel', exclude: /node_modules/, query: babel_config}
        ]
      }
    }))
    .pipe(gulp.dest('./build/public'));
  return new Promise(function (resolve, reject) {
    task.on('end', resolve);
    task.on('error', reject);
  });
});

gulp.task('watch', function () {
  gulp.watch(['./src/public/**/*.js'], ['webpack']);
});

gulp.task('build', function () {
  return Promise.all([
    new Promise(function (resolve, reject) {
      var task = gulp.src('./src/**/*.cs').pipe(gulp.dest('./build'));
      task.on('end', resolve);
      task.on('error', reject);
    }),
    new Promise(function (resolve, reject) {
      var task = gulp.src(['./src/**/*.js', '!./src/public/**'])
        .pipe(babel(babel_config))
        .pipe(gulp.dest('./build'))
      task.on('end', resolve);
      task.on('error', reject);
    })
  ]);
});

gulp.task('bundle', ['build', 'webpack', 'build-node'], function () {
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
