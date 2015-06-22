import {Flummox} from 'flummox';
import ViewerActions from './actions/viewer-actions';
import ViewerStore from './stores/viewer-store';
import EditorActions from './actions/editor-actions';
import EditorStore from './stores/editor-store';
import LandingActions from './actions/landing-actions';
import LandingStore from './stores/landing-store';

export default class Flux extends Flummox {
  constructor() {
    super();
    this.createActions('viewer', ViewerActions);
    this.createStore('viewer', ViewerStore, this);
    this.createActions('editor', EditorActions);
    this.createStore('editor', EditorStore, this);
    this.createActions('landing', LandingActions);
    this.createStore('landing', LandingStore, this);
  }
}
