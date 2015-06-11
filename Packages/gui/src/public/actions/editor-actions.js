import $ from 'jquery';
import {debounce} from 'decorate-this';
import {Actions} from 'flummox';

export default class EditorActions extends Actions {
  setIds(ids) {
    return ids;
  }
  async getSource(ids) {
    const {questId} = ids;
    try {
      return await $.get(`/quest/${questId}/source`);
    } catch (e) {
      throw new Error(`No source for quest: ${questId}`);
    }
  }

  async updateSource(ids, value) {
    const {questId} = ids;
    try {
      return await $.ajax(`/quest/${questId}/source`, {
        method: 'PUT', data: {value}
      });
    } catch (e) {
      throw new Error(`Failed to update source for quest: ${questId}`);
    }
  }
}
