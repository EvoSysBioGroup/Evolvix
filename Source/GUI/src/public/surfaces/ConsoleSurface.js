require('./../styles/ConsoleSurface.css')
var Surface = require('famous/src/core/Surface');
var React = require('react');

var Console = React.createClass({
  render: function () {
    return React.DOM.div(null,
      React.DOM.h1(null, 'Something went wrong...'),
      React.DOM.p(null, this.props.log)
    );
  }
});

function ConsoleSurface(options) {
  Surface.apply(this, arguments);
  this._log = options.log;
}

ConsoleSurface.prototype = Object.create(Surface.prototype);
ConsoleSurface.prototype.constructor = ConsoleSurface;
ConsoleSurface.prototype.elementClass = ['famous-surface', 'log-surface'];

ConsoleSurface.prototype.deploy = function (target) {
  var component = Console({log: this._log});
  React.renderComponent(component, target);
};

module.exports = ConsoleSurface;
