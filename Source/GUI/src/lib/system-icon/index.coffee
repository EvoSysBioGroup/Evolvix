{platform} = require 'os'
{fork} = require 'child_process'

module.exports = (url, callback) ->
  child = switch platform()
    when 'darwin' then fork './darwin', [url]
    when 'win32' then fork './win32', [url]
  child?.on 'exit', process.exit
  callback?()
