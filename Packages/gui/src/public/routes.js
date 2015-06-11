import React from 'react';
import {Route} from 'react-router';

import Viewer from './viewer';
import Editor from './editor';

export default (<Route>
  <Route name='editor' path=':questId' handler={Editor} />
  <Route name='viewer' path=':questId/:runId' handler={Viewer} />
</Route>);
