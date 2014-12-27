{Readable} = require 'stream'

class StringStream extends Readable
  constructor: (@data) ->
  resume: ->
    @emit 'data', @data
    @emit 'end'
    @emit 'close'
  destroy: ->
    delete @data

module.exports = StringStream;
