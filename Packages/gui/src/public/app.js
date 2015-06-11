import React from 'react';
import {RouteHandler} from 'react-router';
import FluxComponent from 'flummox/component';

export default class App extends React.Component {
  render() {
    return <FluxComponent connectToStores={['viewer']}>
      <RouteHandler />
    </FluxComponent>;
  }
}
