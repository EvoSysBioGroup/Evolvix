/** @jsx React.DOM */
var React = require('react');
var _ = require('underscore');

module.exports = React.createClass({
  render: function () {
    var target = this.props.target;
    var url = '#';
    var handleClick = _.noop;
    if (typeof target === 'string') {
      url = target;
    } else if (typeof target === 'function') {
      handleClick = target;
    }
    return (
      <li>
        <a onClick={handleClick} href={url}>
          <span>{this.props.children}</span>
        </a>
      </li>
    );
  }
});
