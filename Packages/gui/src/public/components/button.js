import React from 'react/addons';
import StyleSheet from 'react-style';
import {NoSelect} from '../util/styles';

const Style = StyleSheet.create({
  Button: {
    display: 'flex',
    alignItems: 'center',
    minHeight: '2.25em',
    minWidth: '4em',
    textTransform: 'uppercase',
    fontFamily: 'Roboto',
    padding: '0 0.5em',
    margin: '0.375em 0.5em',
    borderRadius: '0.125em',
    cursor: 'pointer',
    justifyContent: 'center',
    transition: 'all 450ms cubic-bezier(0.23, 1, 0.32, 1) 0ms'
  },
  ButtonHover: {
     backgroundColor: 'rgba(153, 153, 153, 0.20)'
  },
  ButtonGroup: {
    display: 'flex',
    flexShrink: 0,
    flexDirection: 'row',
    justifyContent: 'space-around'
  },
  DisabledButton: {
    backgroundColor: 'lightgray',
    color: '#656565',
    boxShadow: 'none',
    cursor: 'default'
  },
});

export class ButtonGroup extends React.Component {
  render() {
    const props = {styles: [Style.ButtonGroup]};
    return <div {...props}>{this.props.children}</div>;
  }
}


export class Button extends React.Component {
  constructor() {
    super();
    this.state = {hovered: false};
  }
  render() {
    const {disabled, onClick} = this.props;
    const {hovered} = this.state;
    const props = {
      onClick: disabled ? null : onClick,
      onMouseEnter: () => this.setState({hovered: true}),
      onMouseLeave: () => this.setState({hovered: false}),
      styles: [
        NoSelect, Style.Button,
        hovered ? Style.ButtonHover : null,
        disabled ? Style.DisabledButton : null
      ]
    };
    return <div {...props}>
      {this.props.children}
    </div>;
  }
}
