import {Store} from 'flummox';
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
      runs: []
    };
  }
  handleSetIds(ids) {
    this.setState({ids});
  }
  handleRunQuest(run) {
    const runs = [run].concat(this.state.runs);
    this.setState({runs});
  }
  handleDeleteRun(run) {
    const runs = this.state.runs.filter(r => r.runId !== run.runId);
    this.setState({runs});
  }
  handleGetRuns(runs) {
    this.setState({runs});
  }
  handleGetSource(source) {
    this.state.editSession.setValue(source, -1);
  }
}
