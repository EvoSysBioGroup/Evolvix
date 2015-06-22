import React from 'react';
import StyleSheet from 'react-style';

const Style = StyleSheet.create({
  MaterialIcon: {
    fontFamily: 'Material Icons',
    fontWeight: 'normal',
    fontStyle: 'normal',
    fontSize: '1em',
    display: 'inline-block',
    textTransform: 'none',
    letterSpacing: 'normal',
    wordWrap: 'normal',
    WebkitFontSmoothing: 'antialiased',
    textRendering: 'optimizeLegibility',
    MozOsxFontSmoothing: 'grayscale',
    fontFeatureSettings: 'liga'
  }
});

export default class MaterialIcon extends React.Component {
  render() {
    return <i styles={[Style.MaterialIcon].concat(this.props.styles)}>
      {this.props.name}
    </i>;
  }
}
