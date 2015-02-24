/** @jsx React.DOM */
/*jshint esnext:true */
var React   = require('react');
var Navbar  = require('react-bootstrap/Navbar');
var Nav     = require('react-bootstrap/Nav');
var NavItem = require('react-bootstrap/NavItem');
var Glyph   = require('react-bootstrap/Glyphicon');
var id      = require('shortid').generate;
var _       = require('lodash');

var EBrand = React.createClass({
  render: function () {
    return React.DOM.a({href:'/', className: 'navbar-brand'},
      Glyph({glyph: 'home'}, ' Evolvix'));
  }
});

module.exports = React.createClass({
  render: function () {
    var helpItem = NavItem({href: '/docs'}, 'Help');
    var navItems = _.flatten([this.props.children]);
    navItems.push(helpItem);
    var options = {
      fixedTop: true,
      fluid: true,
      inverse: true,
      toggleNavKey: id(),
      brand: EBrand()
    };
    return Navbar(options,
      Nav({key: options.toggleNavKey}, navItems)
    );
  }
});
