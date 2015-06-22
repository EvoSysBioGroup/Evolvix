import {Store} from 'flummox';

export default class LandingStore extends Store {
  constructor(flux) {
    super();
    const ids = flux.getActionIds('landing');
    this.register(ids.getQuests, this.handleGetQuests);
    this.state = {
      quests: []
    };
  }
  handleGetQuests(quests) {
    console.log(quests);
    this.setState({quests});
  }
}
