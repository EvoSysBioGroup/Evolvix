/** @jsx React.DOM */
var NewQuestForm = React.createClass({displayName: 'NewQuestForm',
  getInitialState: function () {
    return {
      fields: [
        {
          label: 'New quest name:', className: 'quest-name-field',
          ref: 'questName', value: '', valid: false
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
      if (data.err) {
        alert('An error occured, please try again.');
      } else {
        console.log(data);
        window.location = data.id;
      }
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
      return FormField({className: field.className, 
                  value: field.value, ref: field.ref, 
                  label: field.label, key: index, 
                  valueState: valueStateSetter()});
    });

    return (
      React.DOM.form({className: "new-quest-form", name: "newQuestForm"}, 
        fields, 
        React.DOM.button({className: "btn btn-default", 
                disabled: !this.state.fields
                          .map(function (a) {return a.valid;})
                          .reduce(function (a,b) {return (a && b);}), 
                type: "button", 
                onClick: this.post}, "Create")
      )
    );
  }
});

var FormField = React.createClass({displayName: 'FormField',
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
  blockReturn: function (event) {
    var code = event.nativeEvent.keyCode;
    if (code === 13) {
      event.preventDefault();
      return false;
    }
  },
  render: function () {
    var classes = {
      'form-group': true,
      'has-error': this.state.error
    };
    classes[this.props.className] = true;
    return (
      React.DOM.div({className: React.addons.classSet(classes)}, 
        React.DOM.label({className: "label"}, this.props.label), 
        React.DOM.input({className: "form-control", 
               type: "text", value: this.props.value, 
               onChange: this.handleChange, 
               onKeyPress: this.blockReturn})
      )
    );
  }
});
