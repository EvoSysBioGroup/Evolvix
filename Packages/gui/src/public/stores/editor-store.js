import {Store} from 'flummox';
import {List} from 'immutable';
import {EditSession} from 'brace';

export default class EditorStore extends Store {
  constructor(flux) {
    super();
    const ids = flux.getActionIds('editor');
    this.register(ids.getSource, this.handleGetSource);
    this.register(ids.runQuest, this.handleRunQuest);
    this.register(ids.deleteRun, this.handleDeleteRun);
    this.register(ids.getRuns, this.handleGetRuns);
    this.register(ids.setIds, this.handleSetIds);
    this.state = {
      ids: {questId: ''},
      editSession: new EditSession(''),
      runs: new List
    };
  }
  handleSetIds(ids) {
    this.setState({ids});
  }
  handleRunQuest(run) {
    this.setState(({runs}) => ({
      runs: runs.unshift(run)
    }));
  }
  handleDeleteRun(run) {
    const {runs} = this.state
    this.setState({
      runs: runs.filter(r => r.runId !== run.runId)
    });
  }
  handleGetRuns(runs) {
    this.setState({
      runs: new List(runs).reverse()
    });
  }
  handleGetSource(source) {
    this.state.editSession.setValue(source, -1);
  }
}
