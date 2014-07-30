/** @jsx React.DOM */

$(document).ready(function () {
	$(document.body).fadeIn(1000);
});

var SideBar = React.createClass({
  render: function () {
    return (
      <QuestFileTree />
    );
  }
});

var EditorMenubar = React.createClass({
  render: function () {
    return (
      <li className='dropdown'>
        <a href='#' className='dropdown-toggle' data-toggle='dropdown'>File</a>
        <ul className='dropdown-menu'>
          <li><a href='#'>Do Thing</a></li>
        </ul>
      </li>
    );
  }
});

var AceEditor = React.createClass({
  loadQuest: function () {
    var editor = this.state.editor;
    $.post('/load-quest', {id: id, version: 0}, function (data) {
      editor.setValue(data);
    });
  },
  storeQuest: function () {
    var content = this.state.editor.getValue();
    $.post('/store-quest', {id: id, key: key, content: content}, function (err) {
      console.log('stored');
    });
  },
  componentDidMount: function () {
    var editor = ace.edit(this.getDOMNode());
    this.setState({editor: editor});
    this.loadQuest();
    setInterval(this.storeQuest, 5000);
  },
  render: function () {
    return (
      <div className='editor' />
    );
  }
});

var Editor = React.createClass({
  render: function () {
    return (
      <div>
        <Menubar>
          <EditorMenubar />
        </Menubar>
        <AceEditor />
      </div>
    );
  }
});

React.renderComponent(
  <Editor />,
  document.getElementById('container')
);