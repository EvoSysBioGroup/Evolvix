import FluxComponent from 'flummox/component';
import Router from 'react-router';
import React from 'react';

import Flux from './flux';
import routes from './routes';

const flux = new Flux();

const router = Router.create({routes, location: Router.HistoryLocation});

router.run(async (Handler, state) => {
  React.render(<FluxComponent {...{flux}}>
    <Handler {...state}/>
  </FluxComponent>, document.querySelector('.rendered'));
});
