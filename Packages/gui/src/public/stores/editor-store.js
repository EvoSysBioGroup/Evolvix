import {Store} from 'flummox';
import {EditSession} from 'brace';

export default class EditorStore extends Store {
  constructor(flux) {
    super();
    const ids = flux.getActionIds('editor');
    this.register(ids.getSource, this.handleGetSource);
    this.register(ids.setIds, this.handleSetIds);
    this.state = {ids: {questId: ''}, editSession: new EditSession('')};
  }
  handleSetIds(ids) {
    this.setState({ids});
  }
  handleGetSource(source) {
    this.state.editSession.setValue(source, -1);
  }
}
