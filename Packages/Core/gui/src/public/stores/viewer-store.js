import {Store} from 'flummox';
import {isUndefined} from 'lodash';
import {EditSession} from 'brace';


export default class ViewerStore extends Store {
  constructor(flux) {
    super();
    const ids = flux.getActionIds('viewer');
    this.register(ids.getPlots, this.handleGetPlots);
    this.register(ids.getSource, this.handleGetSource);
    this.register(ids.getStatus, this.handleGetStatus);
    this.register(ids.getAnnotation, this.handleGetAnnotation);
    this.register(ids.updateAnnotation, this.handleUpdateAnnotation);
    this.register(ids.setIds, this.handleSetIds);
    this.register(ids.setSelected, this.handleSetSelected);
    this.register(ids.rotate, this.handleRotate);
    this.register(ids.togglePlot, this.handleTogglePlot);
    this.register(ids.toggleQuest, this.handleToggleQuest);
    this.register(ids.toggleIsAnnotating, this.handleToggleIsAnnotating);
    this.state = {
      status: '',
      ids: {questId: '', runId: ''},
      selected: {
        url: 'data:image/gif;base64,R0lGODlhAQABAAAAACH5BAEKAAEALAAAAAABAAEAAAICTAEAOw==',
        name: '',
        index: -1
      },
      editSession: new EditSession(''),
      annotation: '',
      orientation: 'column',
      isAnnotating: false,
      showPlot: true,
      showQuest: true,
      plots: []
    };
  }
  handleGetStatus(status) {
    this.setState({status});
  }
  handleGetPlots(plots) {
    this.setState({plots});
  }
  handleGetSource(source) {
    this.state.editSession.setValue(source, -1);
  }
  handleGetAnnotation(annotation) {
    this.setState({annotation});
  }
  handleUpdateAnnotation(annotation) {
    this.setState({annotation});
  }
  handleSetIds(ids) {
    this.setState({ids});
  }
  handleSetSelected(i) {
    if (isUndefined(this.state.plots[i])) throw new Error(`No such plot ${i}`);
    this.setState({selected: this.state.plots[i]});
  }
  handleRotate(orientation) {
    this.setState({orientation});
  }
  handleTogglePlot(showPlot) {
    this.setState({showPlot});
  }
  handleToggleIsAnnotating(isAnnotating) {
    this.setState({isAnnotating});
  }
  handleToggleQuest(showQuest) {
    this.setState({showQuest});
  }
}
