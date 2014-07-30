/** @jsx React.DOM */
var React = require('react/addons');
var $ = require('jquery');

var Landing = React.createClass({
  render: function () {
    return (
      <div className='landing'>
        <NewQuestForm ref='newQuestForm' />
      </div>
    );
  }
});

var NewQuestForm = React.createClass({
  getInitialState: function () {
    return {
      fields: [
        {
          label: 'Quest name:', className: 'quest-name-field',
          ref: 'questName', value: '', valid: false
        },
        {
          label: 'User name:', className: 'user-name-field',
          ref: 'userName', value: '', valid: false
        }
      ]
    };
  },
  post: function () {
    var data = this.state.fields
      .map(function (field) {
        var item = {};
        item[field.ref] = field.value;
        return item;
      }).reduce(function (a, b) {
        return $.extend(a, b);
      });

    $.post('/quest', data, function (data) {
      console.log(data);
    });
  },
  render: function () {
    var self = this;
    function valueStateSetter() {
      return function (value, validity) {
        var fields = self.state.fields;
        fields[this.key].valid = validity;
        fields[this.key].value = value;
        self.setState({fields: fields});
      };
    }
    var fields = this.state.fields.map(function (field, index) {
      return <FormField className={field.className}
                  value={field.value} ref={field.ref}
                  label={field.label} key={index}
                  valueState={valueStateSetter()}/>;
    });

    return (
      <form className='new-quest-form' name='newQuestForm'>
        {fields}
        <button className='btn btn-default'
                disabled={!this.state.fields
                          .map(function (a) {return a.valid;})
                          .reduce(function (a,b) {return (a && b);})}
                type='button'
                onClick={this.post}>Create</button>
      </form>
    );
  }
});

var FormField = React.createClass({
  getInitialState: function () {
    return {error: false};
  },
  isValid: function (val) {
    return /^[a-z0-9_]+$/i.test(val);
  },

  handleChange: function (e) {
    var val = e.target.value;
    var validity = this.isValid(val);
    this.props.valueState(val, validity);
    this.setState({
      error: !validity,
    });
  },
  render: function () {
    var classes = {
      'form-group': true,
      'has-error': this.state.error
    };
    classes[this.props.className] = true;
    return (
      <div className={React.addons.classSet(classes)}>
        <label>{this.props.label}</label>
        <input className='form-control'
               type='text' value={this.props.value}
               onChange={this.handleChange} />
      </div>
    );
  }
});

React.renderComponent(<Landing />, document.body);
module.exports = Landing;
