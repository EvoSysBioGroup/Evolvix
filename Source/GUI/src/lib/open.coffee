{exec} = require 'child_process'
{platform} = require 'os'

module.exports = (arg) ->
  command = switch platform()
    when 'darwin' then 'open'
    when 'win32' then 'start'
    when 'linux' then 'xdg-open'
    else throw new Error 'Unsupported Platform'
  exec '#{command} #{arg}'
