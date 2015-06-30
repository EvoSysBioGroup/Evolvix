import {Actions} from 'flummox';

export default class LandingActions extends Actions {
  async getQuests() {
    try {
      const res = await fetch('/quest');
      if (res.status >= 400 && res.status < 600) throw new Error('Not found');
      return await res.json();
    } catch (e) {
      throw new Error('An error occured while looking for your quests');
    }
  }
  async deleteQuest(quest) {
    try {
      const res = await fetch(`/quest/${quest.questId}`, {method: 'delete'});
      if (res.status >= 400 && res.status < 600) throw new Error('Not found');
      return quest;
    } catch (e) {
      throw new Error(`Cannot delete quest: ${quest.questId}`);
    }
  }
  async importQuest(file) {
    try {
      const res = await fetch(`/quest/${file.name}`, {
        method: 'post',
        headers: {'Content-Type': 'application/octet-stream'},
        body: file
      });
      if (res.status >= 400 && res.status < 600) throw new Error('Not found');
      return await res.json();
    } catch (e) {
      throw new Error(`Unable to import file ${file.name} as a quest`);
    }
  }
}
