import React from 'react';
import Radium from 'radium';
import {isString, groupBy} from 'lodash';

import {NoSelect} from '../util/styles';

const Style = {
  Navbar: {
    display: 'flex',
    flexWrap: 'wrap',
    minHeight: '3em',
    zIndex: 1,
    flexDirection: 'row',
    justifyContent: 'space-between',
    backgroundColor: '#03A9F4',
    boxShadow: `0 0.08em 0.25em rgba(0,0,0,0.12),
                0 0.08em 0.25em rgba(0,0,0,0.24)`
  },
  NavItem: {
    color: 'white',
    fontSize: '1.4em',
    fontFamily: 'Roboto',
    textDecoration: 'none',
    display: 'flex',
    flexShrink: 0,
    flexDirection: 'column',
    alignSelf: 'center',
    paddingLeft: '.4em',
    paddingRight: '.4em',
  },
  Brand: {
    fontSize: '2em',
    fontFamily: 'Roboto-Light'
  },
  Inactive: {
    color: 'rgba(0, 0, 0, 0.4)'
  }
};

@Radium
export class NavBar extends React.Component {
  render() {
    const {alignRight} = this.props;
    const style = {display: 'flex', flexShrink: 0, flexDirection: 'row'};
    const [left, right] = [[], []];
    React.Children.forEach(this.props.children, child => {
      if (child.props.alignRight) right.push(child);
      else left.push(child);
    });
    return <navbar style={[Style.Navbar]}>
      <div style={[style, {justifyContent: 'flex-start'}]}>{left}</div>
      <div style={[style, {justifyContent: 'flex-end'}]}>{right}</div>
    </navbar>;
  }
}

@Radium
export class NavItem extends React.Component {
  render() {
    const style = [Style.NavItem, NoSelect,
      this.props.isBrand ? Style.Brand : null,
      this.props.inactive ? Style.Inactive : null
    ];
    const {children, onClick, target, download} = this.props;
    const href = isString(target) ? target : '#';
    return <a {...{href, onClick, style, download}}>{children}</a>;
  }
}
