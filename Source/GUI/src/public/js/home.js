/** @jsx React.DOM */
var React = require('react');
var $ = require('jquery');
var Navbar = require('./navbar');
var NavbarItem = require('./navbar-item');

var validNamePattern = /^[a-z0-9_]{1,50}$/i;
var isValidQuestName = validNamePattern.test.bind(validNamePattern);

var NewQuestForm = React.createClass({
  getInitialState: function () {
    return {hasErr: false};
  },
  handleSubmit: function (e) {
    var name = e.nativeEvent.target['new-quest-name'].value;
    e.preventDefault();
    if (!isValidQuestName(name)) this.setState({hasErr: true});
    else $.ajax({
      type: 'POST',
      url: '/quest',
      data: {questName: name},
      success: function (token) {
        if (token.err) console.log(token.err);
        else window.location = token.id;
      },
      error: console.log.bind(console),
      dataType: 'json'
    });
  },
  handleChange: function () {
    this.setState({hasErr: false});
  },
  render: function () {
    err = this.state.hasErr ? 'err' : '';
    return (
      <div className='new-quest-form'>
        <span className='label'>New quest:</span>
        <form onSubmit={this.handleSubmit}>
          <div className='input-group'>
            <input className='form-control' id='new-quest-name' onChange={this.handleChange}
                                           placeholder='Quest name' />
            <span className="input-group-btn">
              <button className="btn btn-default" type='submit'>Create</button>
            </span>
          </div>
        </form>
      </div>
    );
  }
});

var QuestListItem = React.createClass({
  render: function () {
    return (
      <li>
        <a href='#'>
          <input type='checkbox' />
          <span>Quest</span>
        </a>
      </li>
    );
  }
});

var QuestList = React.createClass({
  render: function () {
    return (
      <div className='quest-list'>
        <span className='label'>Your quests:</span>
        <nav className="navbar">
          <div className="navbar-nav nav">
            <button className="btn btn-default navbar-btn">Delete</button>
          </div>
        </nav>
          <ul className="list-group">
            <li className="list-group-item"><a href='3'><span>Cras justo odio</span></a></li>
            <li className="list-group-item">Morbi leo risus</li>
            <li className="list-group-item">Porta ac consectetur ac</li>
            <li className="list-group-item">Vestibulum at eros</li>
            <li className="list-group-item">Cras justo odio</li>
            <li className="list-group-item">Dapibus ac facilisis in</li>
            <li className="list-group-item">Morbi leo risus</li>
            <li className="list-group-item">Porta ac consectetur ac</li>
            <li className="list-group-item">Vestibulum at eros</li>
          </ul>
      </div>
    );
  }
});


var navbar = (
  <Navbar>
    <NavbarItem>Import</NavbarItem>
  </Navbar>
);

var main = ('');

React.renderComponent(navbar, document.getElementById('nav'));
React.renderComponent(
  <div>
    <NewQuestForm />
    <QuestList />
  </div>,
  document.getElementById('main')
);
