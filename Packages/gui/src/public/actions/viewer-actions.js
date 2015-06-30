import $ from 'jquery';
import {Actions} from 'flummox';

export default class ViewerActions extends Actions {
  async getPlots(ids) {
    const {questId, runId} = ids;
    try {
      const plot_names = await $.get(`/quest/${questId}/run/${runId}/plot`);
      return plot_names.map((name, index) => {
        return { index,
          name: name.replace(/_/g, ' ').replace(/.png/, ''),
          url: `/quest/${questId}/run/${runId}/plot/${name}`
        };
      });
    } catch (e) {
      throw new Error(`No plots found for quest: ${questId} run: ${runId}`);
    }
  }
  async getStatus(ids) {
    const {questId, runId} = ids;
    try {
      const res = await fetch(`/quest/${questId}/run/${runId}/status`);
      return await res.text();
    } catch (e) {
      throw new Error(`No status for quest: ${questId} run: ${runId}`);
    }
  }
  async getSource(ids) {
    const {questId, runId} = ids;
    try {
      return await $.get(`/quest/${questId}/run/${runId}/src`);
    } catch (e) {
      throw new Error(`No source for quest: ${questId} run: ${runId}`);
    }
  }
  async getAnnotation(ids) {
    const {questId, runId} = ids;
    try {
      return await $.get(`/quest/${questId}/run/${runId}/annotation`);
    } catch (e) {
      throw new Error(`No annotation for quest: ${questId} run: ${runId}`);
    }
  }
  async updateAnnotation(ids, value) {
    const {questId, runId} = ids;
    const err = `Could not save annotation for quest: ${questId} run: ${runId}`;
    try {
      await fetch(`/quest/${questId}/run/${runId}/annotation`, {
        method: 'put',
        headers: {'Content-Type': 'text/plain'},
        body: value
      });
      return value;
    } catch (e) {
      throw new Error(err);
    }
  }
  setIds(ids) {
    return ids;
  }
  setSelected(plot) {
    return plot;
  }
  rotate(orientation) {
    return orientation === 'row' ? 'column' : 'row';
  }
  togglePlot(showPlot) {
    return !showPlot;
  }
  toggleQuest(showQuest) {
    return !showQuest;
  }
  toggleIsAnnotating(isAnnotating) {
    return !isAnnotating;
  }
}
