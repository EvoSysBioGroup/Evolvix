/** @jsx React.DOM */
'use strict';

var Landing = React.createClass({
  handleImport: function () {
    var fileInput = document.createElement('input');
    fileInput.setAttribute('type', 'file');
    fileInput.onchange = function (e) {
      var file = e.target.files[0];
      var reader = new FileReader();
      reader.onload = function () {
        var data = reader.result;
        $.ajax({
          url: '/quest/import',
          type: 'POST',
          data: {file: data},
          success: function (data) {
            this.refs.questList.componentDidMount();
          }.bind(this)
        });
      }.bind(this);
      reader.readAsDataURL(file);
    }.bind(this);
    fileInput.click();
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
            <a href='/' className='navbar-brand'><i className='fa fa-home' />&nbsp;Evolvix</a>
          </div>
          <div className='navbar-collapse collapse'>
            <ul className='nav navbar-nav'>
              <li><a href='#' onClick={this.handleImport}>Import</a></li>
            </ul>
            <ul className='nav navbar-nav navbar-right'>
              <li><a href='/docs' target='_blank'>Help</a></li>
              <li><a /></li>
            </ul>
          </div>
        </div>
        <div className='container-fluid'>
          <div className='row'>
            <ul className='nav nav-pills ' >
              <li>
                <a href='/docs'>
                  <i style={{fontSize: '72px', display: 'table-cell'}} className='fa fa-book' />
                  <span style={{display: 'table-cell',
                                verticalAlign: 'middle'}}>&nbsp;Read the user interface documentation</span>
                </a>
              </li>
              <li>
                <a href='/lang'>
                  <i style={{fontSize: '72px', display: 'table-cell'}} className='fa fa-cogs' />
                  <span style={{display: 'table-cell',
                                verticalAlign: 'middle'}
                  }>&nbsp;Read the Evolvix language documentation</span>
                </a>
              </li>
              <li>
                <a href='/lang' target='_blank'>
                  <i style={{fontSize: '72px', display: 'table-cell'}} className='fa fa-bookmark-o' />
                  <span style={{display: 'table-cell',
                                verticalAlign: 'middle'}
                  }>&nbsp;Visit the Evolvix website</span>
                </a>
              </li>
            </ul>
            <NewQuestForm />
            <QuestList ref='questList' url='/quest' />
          </div>
        </div>
      </div>
    );
  }
});

/**
 * Needs to be passed a url prop.
 * GET request on the url needs to return an object of form {quests: []}
 */
var QuestList = React.createClass({
  getInitialState: function () {
    return {quests: []};
  },
  deleteQuests: function () {
    var checkedQuests = _.where(this.state.quests, {checked: true});
    var rest = _.difference(this.state.quests, checkedQuests);
    $.ajax({
      url: this.props.url,
      type: 'delete',
      data: {ids: _.pluck(checkedQuests, 'id')},
      success: function (data) {
        if (data.err) return console.log(data.err);
        this.setState({quests: rest});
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
        console.log(data);
        this.setState(data);
      }.bind(this),
      error: function (xhr, status, err) {
        console.log(this.props.url, status, err.toString());
      }.bind(this)
    });
  },
  render: function () {
    var quests = this.state.quests.map(function (quest) {
      return (<QuestListItem quest={quest} key={quest.id} />);
    });
    return (
      <div>
        <div className='label'>Your quests:</div><br />
        <button type='button' className='btn btn-default navbar-btn' onClick={this.deleteQuests}>
          <span className='glyphicon glyphicon-trash' /> Delete
        </button>
        <ul className='list-group'>
          {quests}
        </ul>
      </div>
    );
  }
});

var QuestListItem = React.createClass({
  setChecked: function () {
    this.props.quest.checked = !this.props.quest.checked;
  },
  render: function () {
    return (
      <li className='list-group-item'>
        <input type='checkbox' onChange={this.setChecked} checked={this.props.checked} />
        <a href={this.props.key}> {this.props.quest.name}</a>
      </li>
    );
  }
});

React.renderComponent(<Landing />, document.body);
