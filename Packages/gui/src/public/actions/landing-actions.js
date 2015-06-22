import {Actions} from 'flummox';

export default class LandingActions extends Actions {
  async getQuests() {
    try {
      const response = await fetch('/quest');
      return await response.json();
    } catch (e) {
      throw new Error('An error occured while looking for your quests');
    }
  }
  async importQuest(file) {
    try {
      const response = fetch(`/quest/${file.name}`, {
        method: 'post',
        headers: {'Content-Type': 'application/octet-stream'},
        body: file
      });
      return await response.json();
    } catch (e) {
      throw new Error(`Unable to import file ${file.name} as a quest`);
    }
  }
}
