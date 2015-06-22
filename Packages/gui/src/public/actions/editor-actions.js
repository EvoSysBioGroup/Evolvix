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
      return await fetch(`/quest/${questId}/source`, {
        method: 'put',
        headers: {'Content-Type': 'text/plain'},
        body: value
      });
    } catch (e) {
      throw new Error(`Failed to update source for quest: ${questId}`);
    }
  }
  async runQuest(ids) {
    const {questId} = ids;
    try {
      return await $.ajax(`/quest/${questId}/run`, {method: 'POST'});
    } catch (e) {
      throw new Error(`Failed to run quest: ${questId}`);
    }
  }
  async deleteRun(ids, run) {
    const {questId} = ids;
    try {
      await $.ajax(`/quest/${questId}/run/${run.runId}`, {method: 'DELETE'});
      return run;
    } catch (e) {
      throw new Error(`Cannot delete run: ${run.runId} for quest: ${questId}`);
    }
  }
  async getRuns(ids) {
    const {questId} = ids;
    try {
      return await $.get(`/quest/${questId}/run`);
    } catch (e) {
      throw new Error(`No runs found for quest: ${questId}`);
    }
  }
}
