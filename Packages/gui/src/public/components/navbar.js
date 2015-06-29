import React from 'react';
import StyleSheet from 'react-style';
import {isString, groupBy} from 'lodash';

import {NoSelect} from '../util/styles';

const Style = StyleSheet.create({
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
});



/// NavBar takes an array of children and sort it into left and right

/// Lambda  below:   c => c.props.alignRight ? 'r' : 'l'
//             c is argument for the following lambda:
//          does query if left or right and group accordingly
//        groupBy == lodash fn...
//              retunrs an object with an l-key and an r-key
//           l and r both have arrays of child....
//          const {l, r}    in-line destructures the returned object
//          into just 2 variables, l and r, which contain the corresponding arrays

//          then create groups to display them accordingly.


///       This will come quickly to people familar with higher-order functions
//        Difficult for standard OOP procedural programmers...


export class NavBar extends React.Component {
  render() {
    const {alignRight} = this.props;
    const style = {display: 'flex', flexShrink: 0, flexDirection: 'row'};
    const children = [].concat(this.props.children || []);
    const {l, r} =
          groupBy(children, child => child.props.alignRight ? 'r' : 'l');
    return <navbar styles={[Style.Navbar]}>
      <div styles={[style, {justifyContent: 'begin'}]}>{l}</div>
      <div styles={[style, {justifyContent: 'end'}]}>{r}</div>
    </navbar>;
  }
}

export class NavItem extends React.Component {
  render() {
    const styles = [Style.NavItem, NoSelect,
      this.props.isBrand ? Style.Brand : null,
      this.props.inactive ? Style.Inactive : null
    ];
    const {children, onClick, target, download} = this.props;
    const href = isString(target) ? target : '#';
    return <a {...{href, onClick, styles, download}}>{children}</a>;
  }
}
