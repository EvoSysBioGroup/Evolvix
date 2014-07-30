/** @jsx React.DOM */
var Menubar = React.createClass({
  render: function() {
    return (
      <ul className='menubar'>
        <li className='dropdown'>
          <a href='#' className='dropdown-toggle' data-toggle='dropdown'>
            <img src='/img/logo_20.png' />
          </a>
          <ul className='dropdown-menu'>
            <li><a href='#'>Thing</a></li>
          </ul>
        </li>
        {this.props.children}
      </ul>
    );
  }
});