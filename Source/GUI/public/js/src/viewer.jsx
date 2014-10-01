/** @jsx React.DOM */
var Viewer = React.createClass({
  getInitialState: function () {
    return {
      plot: '',
      annotation: '',
      plotList: []
    };
  },
  setPlot: function (plotName) {
    var safeName = encodeURIComponent(plotName);
    $.ajax({
      url: ['/quest', this.props.questId,
            'run', this.props.runId,
            'plot', safeName].join('/'),
      success: function (data) {
        if (data.err) console.log(data.err);
        else this.setState(data);
        console.log(data.plot);
      }.bind(this),
      error: function (xhr, status, err) {
        console.log(this.props.url, status, err.toString());
      }.bind(this)
    });
  },
  setAnnotation: function (e) {
    var text = this.refs.annotationInput.getDOMNode().value;
    $.ajax({
      url: ['/quest', this.props.questId,
            'run', this.props.runId,
            'annotation'].join('/'),
      type: 'post',
      data: {annotation: text},
      success: function (data) {
        if (data.err) console.log(data.err);
        else {
          e.val = text;
          this.setState({annotation: text});
        }
      }.bind(this),
      error: function (xhr, status, err) {
        console.log(this.props.url, status, err.toString());
      }.bind(this)
    });
    e.preventDefault();
  },
  componentDidMount: function () {
    $.ajax({
      url: ['/quest', this.props.questId,
            'run', this.props.runId,
            'annotation'].join('/'),
      success: function (data) {
        if (data.err) console.log(data.err);
        else this.setState(data);
      }.bind(this),
      error: function (xhr, status, err) {
        console.log(this.props.url, status, err.toString());
      }.bind(this)
    });
  },
  render: function () {
    var url = [
      '/quest', this.props.questId,
      'run', this.props.runId
    ].join('/');
    return (
      <div>
        <div className='navbar navbar-inverse navbar-fixed-top'>
          <div className='navbar-header'>
          <button type='button' className='navbar-toggle collapsed'
                  data-toggle='collapse' data-target='.navbar-collapse'>
            <span className='icon-bar'></span>
            <span className='icon-bar'></span>
            <span className='icon-bar'></span>
          </button>
            <a href='/' className='navbar-brand'><i className='fa fa-home'/>&nbsp;Evolvix</a>
          </div>
          <div className='navbar-collapse collapse'>
            <p className='navbar-text annotation-bar'>{this.state.annotation}</p>
            <ul className='nav navbar-nav navbar-right'>
              <li><a href='/docs' target='_blank'>Help</a></li>
              <li><a /></li>
            </ul>
            <form className='navbar-form navbar-right annotate-form' onSubmit={this.setAnnotation}>
              <div className="form-group">
                <input name='val' type="text" ref='annotationInput' className="form-control" placeholder='Annotation' />
              </div>
              <button type="submit" className="btn btn-default">Set</button>
            </form>
          </div>
        </div>
        <div className='container-fluid'>
          <div className='row'>
            <div className='col-sm-3 col-md-2 run-sidebar'>
            <TSList setPlot={this.setPlot} setName={this.setName} url={[url, 'plot'].join('/')} />
            </div>
            <div className='col-sm-9 col-sm-offset-3 col-md-10 col-md-offset-2 main'>
              <div className='row fill main-content'>
                <div className='col-md-6 plot-frame'>
                  <img className='plot' src={this.state.plot} />
                  <ConsoleOutput url={[url, 'console'].join('/')} />
                </div>
                <div className='col-md-6 snapshot-frame'>
                  <SnapShotView url={[url, 'src'].join('/')} />
                </div>
              </div>
            </div>
          </div>
        </div>
      </div>
    );
  }
});

var ConsoleOutput = React.createClass({
  getInitialState: function () {
    return {
      output: ''
    };
  },
  componentDidMount: function () {
    $.ajax({
      url: this.props.url,
      success: function (data) {
        if (data.err) console.log(data.err);
        else this.setState(data);
      }.bind(this),
      error: function (xhr, status, err) {
        console.log(this.props.url, status, err.toString());
      }.bind(this)
    });
  },
  render: function () {
    var rawLog = this.state.output.toString();
    var cleanLog = rawLog.replace(/(.|[\r\n])*=+\s+Parse\sStart\s+=+/, '')
                         .replace(/\s+=+\s+Parse\sEnd\s+=+(.|[\r\n])*$/, '');
    if (cleanLog) {
      return (
        <div>
          <span className='label'>Console Output</span>
          <pre className='console-well'>{cleanLog}</pre>
        </div>
      );
    } else {
      return <div />
    }
  }
});

var TSList = React.createClass({
  getInitialState: function () {
    return {plots: []};
  },
  componentDidMount: function () {
    $.ajax({
      url: this.props.url,
      success: function (data) {
        if (data.err) console.log(data.err);
        else {
          var sortedPlots = _.chain(data.plots).groupBy(function (name) {
            if (name.match(/Overview/)) return '0';
            if (name.match(/Fixed/)) return '2';
            return '1';
          }).map(function (item, index) {
            if (index !== 'overview') {
              return item.sort(function (a, b) {
                var aVal = parseInt(a.match(/\d+/));
                var bVal = parseInt(b.match(/\d+/));
                return aVal - bVal;
              });
            } else return item;
          }).flatten().value();
          if (sortedPlots[0]) this.itemClicked(sortedPlots[0]);
          this.setState({plots: sortedPlots});
        }
      }.bind(this),
      error: function (xhr, status, err) {
        console.log(this.props.url, status, err.toString());
      }.bind(this)
    });
  },
  itemClicked: function (plotName) {
    this.props.setPlot(plotName);
  },
  render: function () {

    var plots = _.map(this.state.plots, function (plotName) {
      var cleanPlotName = plotName.replace(/_/g, ' ')
                                  .replace(/\s\s/g, ' ')
                                  .replace(/\.png/g, '');
      return (
        <li>
          <a href='#' key={plotName} onClick={this.itemClicked.bind(null, plotName)}>{cleanPlotName}</a>
        </li>
      );
    }.bind(this));
    return (
      <div>
        <span className='label'>Plots</span>
        <ul className='nav nav-sidebar'>
          {plots}
        </ul>
      </div>
    );
  }
});

var SnapShotView = React.createClass({
  getInitialState: function () {
    return {doc: new ace.EditSession('')};
  },
  componentDidMount: function () {
    var editor = ace.edit(this.getDOMNode());
    editor.setReadOnly(true);
    editor.setFontSize(10);
    editor.setSession(this.state.doc);
    $.ajax({
      url: this.props.url,
      success: function (data) {
        if (data.err) console.log(data.err);
        else {
          this.state.doc.setValue(data.src);
        }
      }.bind(this),
      error: function (xhr, status, err) {
        console.log(this.props.url, status, err.toString());
      }.bind(this)
    });
  },
  render: function () {
    return (
      <div className='editor read-only' />
    );
  }
});



React.renderComponent(<Viewer questId={questId} runId={runId} />, document.body);
