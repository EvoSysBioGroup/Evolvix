{platform} = require 'os'
{fork} = require 'child_process'

module.exports = (url, version, callback) ->
  child = switch platform()
    when 'darwin' then fork './darwin', arguments[...2]
    when 'win32' then fork './win32', arguments[...2]
  child?.on 'exit', process.exit
  callback?()
