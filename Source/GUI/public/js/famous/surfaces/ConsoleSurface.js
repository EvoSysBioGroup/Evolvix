var Surface = require('famous/core/Surface');
var React = require('react');

var Console = React.createClass({
  render: function () {
    return React.DOM.div(null,
      React.DOM.p({className: 'message'}, 'Something went wrong...'),
      React.DOM.pre(null, this.props.log)
    );
  }
});

function ConsoleSurface(options) {
  Surface.apply(this, arguments);
  this._log = options.log;
}

ConsoleSurface.prototype = Object.create(Surface.prototype);
ConsoleSurface.prototype.constructor = ConsoleSurface;
ConsoleSurface.prototype.elementClass = ['famous-surface', 'log'];

ConsoleSurface.prototype.deploy = function (target) {
  var component = Console({log: this._log});
  React.renderComponent(component, target);
};

module.exports = ConsoleSurface;
