/** @jsx React.DOM */
'use strict';

var Landing = React.createClass({displayName: 'Landing',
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
      React.DOM.div(null, 
        React.DOM.div( {className:"navbar navbar-inverse navbar-fixed-top"}, 
          React.DOM.div( {className:"navbar-header"}, 
            React.DOM.button( {type:"button", className:"navbar-toggle collapsed",
                    'data-toggle':"collapse", 'data-target':".navbar-collapse"}, 
              React.DOM.span( {className:"icon-bar"}),
              React.DOM.span( {className:"icon-bar"}),
              React.DOM.span( {className:"icon-bar"})
            ),
            React.DOM.a( {href:"/", target:"_blank", className:"navbar-brand"}, React.DOM.i( {className:"fa fa-home"} )," Evolvix")
          ),
          React.DOM.div( {className:"navbar-collapse collapse"}, 
            React.DOM.ul( {className:"nav navbar-nav"}, 
              React.DOM.li(null, React.DOM.a( {href:"#", onClick:this.handleImport}, "Import"))
            ),
            React.DOM.ul( {className:"nav navbar-nav navbar-right"}, 
              React.DOM.li(null, React.DOM.a( {href:"/docs", target:"_blank"}, "Help")),
              React.DOM.li(null, React.DOM.a(null ))
            )
          )
        ),
        React.DOM.div( {className:"container-fluid"}, 
          React.DOM.div( {className:"row"}, 
            React.DOM.ul( {className:"nav nav-pills " } , 
              React.DOM.li(null, 
                React.DOM.a( {href:"/docs"}, 
                  React.DOM.i( {style:{fontSize: '72px', display: 'table-cell'}, className:"fa fa-book"} ),
                  React.DOM.span( {style:{display: 'table-cell',
                                verticalAlign: 'middle'}}, " Read the user interface documentation")
                )
              ),
              React.DOM.li(null, 
                React.DOM.a( {href:"/lang"}, 
                  React.DOM.i( {style:{fontSize: '72px', display: 'table-cell'}, className:"fa fa-cogs"} ),
                  React.DOM.span( {style:{display: 'table-cell',
                                verticalAlign: 'middle'}
                  }, " Read the Evolvix language documentation")
                )
              ),
              React.DOM.li(null, 
                React.DOM.a( {href:"/lang", target:"_blank"}, 
                  React.DOM.i( {style:{fontSize: '72px', display: 'table-cell'}, className:"fa fa-bookmark-o"} ),
                  React.DOM.span( {style:{display: 'table-cell',
                                verticalAlign: 'middle'}
                  }, " Visit the Evolvix website")
                )
              )
            ),
            NewQuestForm(null ),
            QuestList( {ref:"questList", url:"/quest"} )
          )
        )
      )
    );
  }
});

/**
 * Needs to be passed a url prop.
 * GET request on the url needs to return an object of form {quests: []}
 */
var QuestList = React.createClass({displayName: 'QuestList',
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
      return (QuestListItem( {quest:quest, key:quest.id} ));
    });
    return (
      React.DOM.div(null, 
        React.DOM.div( {className:"label"}, "Your quests:"),React.DOM.br(null ),
        React.DOM.button( {type:"button", className:"btn btn-default navbar-btn", onClick:this.deleteQuests}, 
          React.DOM.span( {className:"glyphicon glyphicon-trash"} ), " Delete"
        ),
        React.DOM.ul( {className:"list-group"}, 
          quests
        )
      )
    );
  }
});

var QuestListItem = React.createClass({displayName: 'QuestListItem',
  setChecked: function () {
    this.props.quest.checked = !this.props.quest.checked;
  },
  render: function () {
    return (
      React.DOM.li( {className:"list-group-item"}, 
        React.DOM.input( {type:"checkbox", onChange:this.setChecked, checked:this.props.checked} ),
        React.DOM.a( {href:this.props.key},  " ", this.props.quest.name)
      )
    );
  }
});

React.renderComponent(Landing(null ), document.body);
