import React from 'react/addons';
import Radium from 'radium';
import {Button, ButtonGroup} from './button';
import {NoSelect, Header, FadeIn, FadeOut, HorizontalDivider} from '../util/styles';

const Style = {
  ModalBackground: {
    position: 'absolute',
    top: 0, bottom: 0, left: 0, right: 0,
    zIndex: 10,
    display: 'flex',
    justifyContent: 'center',
    backgroundColor: 'rgba(0, 0, 0, 0.6)'
  },
  ModalWindow: {
    flexBasis: '16em',
    alignSelf: 'center',
    display: 'flex',
    flexDirection: 'column',
    borderRadius: '2em',
    padding: '2em',
    fontFamily: 'Roboto',
    fontSize: '1.2em',
    backgroundColor: 'white'
  }
};

@Radium
export default class Warning extends React.Component {
  render() {
    const {active, onCancel, onConfirm} = this.props;
    const noop = (e) => e.stopPropagation();
    const styles = [NoSelect, Style.ModalBackground,
      active ? FadeIn : FadeOut
    ];
    const cancel_props = {onClick: onCancel};
    const confirm_props = {onClick: onConfirm};
    return <div style={styles} onClick={onCancel}>
      <div onClick={noop} style={[Style.ModalWindow]}>
        <div style={[Header]}>Warning</div>
        <p>{this.props.children}</p>
        <br />
        <div style={[HorizontalDivider]} />
        <ButtonGroup>
          <Button {...cancel_props}>{this.props.cancel}</Button>
          <Button {...confirm_props}>{this.props.confirm}</Button>
        </ButtonGroup>
      </div>
    </div>;
  }
}
