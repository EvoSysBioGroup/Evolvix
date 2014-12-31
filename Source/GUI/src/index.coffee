bodyParser = require 'body-parser'
systemIcon = require './lib/system-icon'
findPort = require 'find-port'
express = require 'express'
logger = require 'morgan'
{join} = require 'path'
store = require './lib/quest-store'
open = require './lib/open'
api = require './routes/api'

{VERSION} = require './../package.json'

ROOT_PATH = join __dirname, '..'
PUBLIC_PATH = join ROOT_PATH, 'public'
SCRIPT_PATH = join ROOT_PATH, 'build', 'public'
VIEW_PATH = join ROOT_PATH, 'views'

app = express()

app.set 'views', VIEW_PATH
app.set 'view engine', 'jade'

app.use logger 'dev'
app.use bodyParser.json()
app.use bodyParser.urlencoded limit: '500mb', extended: true

app.use '/js', express.static(SCRIPT_PATH)
app.use express.static(PUBLIC_PATH)
app.use '/quest', api

app.get '/', (req, res) ->
  res.render 'landing'

app.get '/:questId', (req, res) ->
  {questId} = req.params
  store.getQuest questId, (err, info) ->
    if err? or not info? then res.render 'error'
    else res.render 'editor', info

app.get('/:questId/:runId', function (req, res) {
  {questId, runId} = req.params
  store.getQuest questId, (err, questInfo) ->
    store.getRun questId, runId, (err, run) ->
      if err? or not run? then res.render 'error'
      else if run.status is 'complete' then res.render 'viewer', {run}
      else if run.status is 'running' then res.render 'running', {run}
      else res.render 'run-failed', {run}

# catch 404 and forward to error handler
app.use (req, res, next) ->
  err = new Error 'Not Found'
  err.status = 404;
  next err

app.use (err, req, res, next) ->
  res.status err.status ? 500
  res.render 'error',
    message: err.message
    error: err

findPort 5000, 5100, (ports) ->
  port = ports[0]
  throw new Error 'No ports available' if not port?
  url = 'http://localhost:#{port}/start'
  systemIcon url, VERSION, ->
    process.title = 'Evolvix';
    app.listen port, ->
      open url
