/** @jsx React.DOM */
var Editor = React.createClass({
  getInitialState: function () {
    return {
      url: ['quest', this.props.id].join('/')
    };
  },
  handleSave: function () {
    this.refs.textArea.save();
  },
  handleRun: function () {
    this.refs.textArea.save(function () {
      this.refs.runList.run();
    }.bind(this));
  },
  render: function () {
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
            <ul className='nav navbar-nav'>
              <li><a href='#' onClick={this.handleSave}>Save</a></li>
              <li><a href='#' onClick={this.handleRun}>Run</a></li>
              <li><a href={[this.state.url, 'all'].join('/')}>Export</a></li>
            </ul>
            <ul className='nav navbar-nav navbar-right'>
              <li><a href='/docs' target='_blank'>Help</a></li>
              <li><a /></li>
            </ul>
          </div>
        </div>
        <div className='container-fluid'>
          <div className='row'>
            <div className='col-sm-3 col-md-2 sidebar'>
              <RunList ref='runList' id={this.props.id}
                       url={[this.state.url, 'run'].join('/')} />
            </div>
            <div className='col-sm-9 col-sm-offset-3 col-md-10 col-md-offset-2 main'>
              <TextAreaFrame ref='textArea' url={this.state.url} />
            </div>
          </div>
        </div>
      </div>
    );
  }
});

var RunList = React.createClass({
  getInitialState: function () {
    return {runs: []};
  },
  run: function () {
    $.ajax({
      url: this.props.url,
      type: 'post',
      data: {id: this.props.id},
      success: function (data) {
        if (data.err) console.log(data.err);
        else {
          var runs = this.state.runs.slice();
          runs.push(data);
          this.setState({
            runs: runs.sort(function (a, b) {
              if (a.timestamp < b.timestamp) return 1;
              if (a.timestamp > b.timestamp) return  -1;
              return 0;
            })
          });
        }
      }.bind(this),
      error: function (xhr, status, err) {
        console.log(this.props.url, status, err.toString());
      }.bind(this)
    });
  },
  componentDidMount: function () {
    $.ajax({
      url: this.props.url,
      success: function (data) {
        if (data.err) console.log(data.err);
        else {
          this.setState({
            runs: data.runs.sort(function (a, b) {
              if (a.timestamp < b.timestamp) return 1;
              if (a.timestamp > b.timestamp) return  -1;
              return 0;
            })
          });
        }
      }.bind(this),
      error: function (xhr, status, err) {
        console.log(this.props.url, status, err.toString());
      }.bind(this)
    });
  },
  deleteRuns: function () {
    var checkedRuns = _.where(this.state.runs, {checked: true});
    var rest = _.difference(this.state.runs, checkedRuns);
    $.ajax({
      url: this.props.url,
      type: 'delete',
      data: {ids: _.pluck(checkedRuns, 'id')},
      success: function (data) {
        if (data.err) return console.log(data.err);
        this.setState({runs: rest});
      }.bind(this),
      error: function (xhr, status, err) {
        console.log(this.props.url, status, err.toString());
      }.bind(this)
    });
  },
  render: function () {
    var runs = this.state.runs.map(function (run) {
      return (<RunListItem id={this.props.id} key={run.id} run={run}
                      refresh={this.componentDidMount} />);
    }.bind(this));
    return (
      <div>
        <div className='nav run-nav'>
        <span className='label'>Runs</span>
        <button type='button' className='btn btn-default pull-right' onClick={this.deleteRuns}>
          <span className="glyphicon glyphicon-trash" /> Delete</button>
      </div>
        <ul className='list-group checked-list-box'>
          {runs}
        </ul>
      </div>
    );
  }
});

var RunListItem = React.createClass({
  setChecked: function () {
    this.props.run.checked = !this.props.run.checked;
  },
  render: function () {
    function openInNewTab() {
      var url = [this.props.id, this.props.key].join('/');
      // get Window height, make room for taskbar or menubar.
      // 48 ought to do it
      var popupHeight = window.screen.height - 48;
      var opts = 'toolbar=0,location=0,menubar=0,width=760,height=' + popupHeight;
      var child = window.open(url, Math.random().toString(), opts);
      child.addEventListener('submit', function (e) {
        this.props.run.annotation = e.target.val.value;
        e.target.val.value = '';
        this.setState({});
      }.bind(this));
    }
    var cleanedTimestamp = this.props.run.timestamp.split('T').join(' - ').split('.')[0];
    return (
      <li className='list-group-item' data-checked='true'>
          <input type='checkbox' onChange={this.setChecked} checked={this.props.run.checked} />
          <a href='#' onClick={openInNewTab.bind(this)}> {cleanedTimestamp}</a>
          <p className='annotation'>{this.props.run.annotation}</p>
      </li>
    );
  }
});

var TextAreaFrame = React.createClass({
  save: function (callback) {
    $.ajax({
      type: 'put',
      url: this.props.url,
      data: {
        src: this.state.doc.getValue()
      },
      success: function (data) {
        if (data.err) console.log(data.err);
        if (callback) callback();
      }.bind(this),
      error: function (xhr, status, err) {
        console.log(this.props.url, status, err.toString());
      }.bind(this)
    });
  },
  getInitialState: function () {
    return {
      doc: new ace.EditSession('')
    };
  },
  componentDidMount: function () {
    var editor = ace.edit(this.getDOMNode());
    editor.setSession(this.state.doc);
    document.addEventListener('keydown', function (e) {
      var superKeyDown = navigator.platform.match('Mac') ? e.metaKey : e.ctrlKey;
      if (e.keyCode == 83 && superKeyDown) {
        e.preventDefault();
        this.save();
      }
    }.bind(this), false);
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
    return (<div className='editor' />);
  }
});

React.renderComponent(<Editor id={id} />, document.body);
