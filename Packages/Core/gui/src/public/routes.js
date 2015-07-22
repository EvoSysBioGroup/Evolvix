import React from 'react';
import {Route} from 'react-router';

import Viewer from './viewer';
import Editor from './editor';
import Landing from './landing';

export default (<Route>
  <Route name='landing' path='/' handler={Landing} />
  <Route name='editor' path='/:questId' handler={Editor} />
  <Route name='viewer' path='/:questId/:runId' handler={Viewer} />
</Route>);
