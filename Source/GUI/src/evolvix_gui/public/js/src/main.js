/** @jsx React.DOM */
var socket = io();

var Quest = React.createClass({
  render: function () {
    return (
      <div className='quest'>
        {this.props.name}
      </div>
    );
  }
});

var QuestList = React.createClass({
  render: function () {
    var questNodes = this.props.quests.map(function (quest) {
      return <Quest name={quest.name} />;
    });
    return (
      <div className='quest-list'>
        {questNodes}
      </div>
    );
  }
});

var QuestAdd = React.createClass({
  getInitialState: function () {
    return {
      editing: false,
      icon: 'glyphicon glyphicon-plus',
      inputStyle: {display: 'none'}
    };
  },
  handleClick: function () {
    if (this.state.editing) {
      this.setResting();
    } else {
      this.setEditing();
    }
  },
  handleKeyup: function (e) {
    var inputNode;
    var self = this;
    if (e.keyCode === 13) {
      inputNode = this.refs.input.getDOMNode();
      this.props.handleNewQuest(inputNode.value.trim(), function () {
        self.setResting();  // success
      }, function () {
        //failure
      });
    } else if (e.keyCode === 27) {
      this.setResting();
    }
  },
  setResting: function () {
    var inputNode = this.refs.input.getDOMNode();
    inputNode.value = '';
    this.setState(this.getInitialState());
  },
  setEditing: function () {
    var inputNode = this.refs.input.getDOMNode();
    this.setState({
      editing: true,
      icon: 'glyphicon glyphicon-remove',
      inputStyle: {display: 'inline'}
    });
    setTimeout(inputNode.focus.bind(inputNode));
  },
  render: function () {
    return (
      <span className='addNew'>
        <span className={this.state.icon} onMouseDown={this.handleClick} />
        <input type='text' ref='input' onBlur={this.setResting} onKeyUp={this.handleKeyup} style={this.state.inputStyle}></input>
      </span>
    );
  }
});

var QuestListBox = React.createClass({
  getInitialState: function () {
    var self = this;
    this.getQuests();
    socket.on('get quest response', function (data) {
      console.log('doo')
      self.setState({quests: data});
    })
    return {quests: []};
  },
  getQuests: function () {
    socket.emit('get quests', {uid: uid});
  },
  handleNewQuest: function (name, validCallback, invalidCallback) {
    if (name === '' || !name.match(/^[ -~]+$/)) {
      if (invalidCallback && typeof(invalidCallback) === 'function') invalidCallback();
    } else {
      name = name.substring(0, 255);
      var quests = this.state.quests;
      quests.push({name: name});
      this.setState({quests: quests});
      //Do socket magic to make a new quest
      if (validCallback && typeof(validCallback) === 'function') validCallback();
    }
  },
  render: function () {
    return (
      <div className='quest-list-box'>
        <QuestList quests={this.state.quests} />
        <QuestAdd handleNewQuest={this.handleNewQuest} />
      </div>
    );
  }
});


socket.on('response', function () {
  console.log('goo');
})


React.renderComponent(
  <QuestListBox />,
  document.getElementById('container')
);
