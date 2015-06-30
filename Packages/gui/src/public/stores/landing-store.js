import {Store} from 'flummox';
import {List} from 'immutable';

export default class LandingStore extends Store {
  constructor(flux) {
    super();
    const ids = flux.getActionIds('landing');
    this.register(ids.getQuests, this.handleGetQuests);
    this.register(ids.deleteQuest, this.handleDeleteQuest);
    this.register(ids.importQuest, this.handleImportQuest);
    this.state = {quests: new List};
  }
  handleGetQuests(quests) {
    this.setState({quests: new List(quests)});
  }
  handleDeleteQuest(quest) {
    const {quests} = this.state
    this.setState({quests: quests.filter(q => q.questId !== quest.questId)});
  }
  handleImportQuest(quest) {
    const {quests} = this.state;
    this.setState({quests: quests.unshift(quest)});
  }
}
