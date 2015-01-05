{platform} = require 'os'
{fork} = require 'child_process'
{join} = require 'path'

module.exports = (url, version, callback) ->
  child = switch platform()
    when 'darwin' then fork join(__dirname, 'darwin'), [url, version]
    when 'win32' then fork join(__dirname, 'win32'), [url, version]
  child?.on 'exit', process.exit
  callback?()
