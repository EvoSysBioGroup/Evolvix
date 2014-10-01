/** @jsx React.DOM */
var Viewer = React.createClass({displayName: 'Viewer',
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
      React.DOM.div(null, 
        React.DOM.div({className: "navbar navbar-inverse navbar-fixed-top"}, 
          React.DOM.div({className: "navbar-header"}, 
          React.DOM.button({type: "button", className: "navbar-toggle collapsed", 
                  'data-toggle': "collapse", 'data-target': ".navbar-collapse"}, 
            React.DOM.span({className: "icon-bar"}), 
            React.DOM.span({className: "icon-bar"}), 
            React.DOM.span({className: "icon-bar"})
          ), 
            React.DOM.a({href: "/", className: "navbar-brand"}, React.DOM.i({className: "fa fa-home"}), " Evolvix")
          ), 
          React.DOM.div({className: "navbar-collapse collapse"}, 
            React.DOM.p({className: "navbar-text annotation-bar"}, this.state.annotation), 
            React.DOM.ul({className: "nav navbar-nav navbar-right"}, 
              React.DOM.li(null, React.DOM.a({href: "/docs", target: "_blank"}, "Help")), 
              React.DOM.li(null, React.DOM.a(null))
            ), 
            React.DOM.form({className: "navbar-form navbar-right annotate-form", onSubmit: this.setAnnotation}, 
              React.DOM.div({className: "form-group"}, 
                React.DOM.input({name: "val", type: "text", ref: "annotationInput", className: "form-control", placeholder: "Annotation"})
              ), 
              React.DOM.button({type: "submit", className: "btn btn-default"}, "Set")
            )
          )
        ), 
        React.DOM.div({className: "container-fluid"}, 
          React.DOM.div({className: "row"}, 
            React.DOM.div({className: "col-sm-3 col-md-2 run-sidebar"}, 
            TSList({setPlot: this.setPlot, setName: this.setName, url: [url, 'plot'].join('/')})
            ), 
            React.DOM.div({className: "col-sm-9 col-sm-offset-3 col-md-10 col-md-offset-2 main"}, 
              React.DOM.div({className: "row fill main-content"}, 
                React.DOM.div({className: "col-md-6 plot-frame"}, 
                  React.DOM.img({className: "plot", src: this.state.plot}), 
                  ConsoleOutput({url: [url, 'console'].join('/')})
                ), 
                React.DOM.div({className: "col-md-6 snapshot-frame"}, 
                  SnapShotView({url: [url, 'src'].join('/')})
                )
              )
            )
          )
        )
      )
    );
  }
});

var ConsoleOutput = React.createClass({displayName: 'ConsoleOutput',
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
        React.DOM.div(null, 
          React.DOM.span({className: "label"}, "Console Output"), 
          React.DOM.pre({className: "console-well"}, cleanLog)
        )
      );
    } else {
      return React.DOM.div(null)
    }
  }
});

var TSList = React.createClass({displayName: 'TSList',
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
        React.DOM.li(null, 
          React.DOM.a({href: "#", key: plotName, onClick: this.itemClicked.bind(null, plotName)}, cleanPlotName)
        )
      );
    }.bind(this));
    return (
      React.DOM.div(null, 
        React.DOM.span({className: "label"}, "Plots"), 
        React.DOM.ul({className: "nav nav-sidebar"}, 
          plots
        )
      )
    );
  }
});

var SnapShotView = React.createClass({displayName: 'SnapShotView',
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
      React.DOM.div({className: "editor read-only"})
    );
  }
});



React.renderComponent(Viewer({questId: questId, runId: runId}), document.body);
