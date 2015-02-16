// require('./../styles/RunListSurface.css');
import React from 'react/addons';

import open from './../util/open-link';
import _ from 'lodash';

const {classSet} = React.addons;

const quest = {
  runs: [
    {
      selected: false,
      unix_time: 1421794918394,
      id: 'sadfasdfasdf',
      annotation: `A pretty good run
I sure think so!
Where did I leave my hat?
And my ax`
    },
    {
      selected: false,
      unix_time: 1421795032421,
      id: 'sadfasdfeeee',
      annotation: 'A decent run'
    },
    {
      selected: false,
      unix_time: 1421795062473,
      id: 'rqwerqew',
      annotation: ''
    },
    {
      selected: false,
      unix_time: 1421795087045,
      id: 'rf34r3q2f434fq3',
      annotation: 'Why did I run this?'
    },
    {
      selected: false,
      unix_time: 1421795032421,
      id: 'sadfasdsadfasdffeeee',
      annotation: 'A decent run'
    },
    {
      selected: false,
      unix_time: 1421795062473,
      id: 'rqwesadfasdfrqew',
      annotation: ''
    },
    {
      selected: false,
      unix_time: 1421795087045,
      id: 'rf34r3qdfsafsdaf2f434fq3',
      annotation: 'Why did I run this?'
    }
  ]
};

const Style = {
  RunList: {
    display: 'flex',
    flexDirection: 'column'
  },
  RunListItems: {
    display: 'inherit',
    flexDirection: 'column'
  },
  RunListItem: {
    height: '4em',
    display: 'inherit',
    justifyContent: 'space-between',
    alignItems: 'center'
  },
  DateTime: {
    whiteSpace: 'nowrap'
  },
  AnnotationFragment: {
    height: '3em',
    fontSize: '0.7em',
    lineHeight: '1em',
    overflow: 'hidden',
    whiteSpace: 'pre'
  },
  OpenRunButton: {
    justifyContent: 'center',
    background: '#8BC34A',
    color: 'white',
    fontSize: '1.2em',
    width: '3.3333em',
    height: '3.3333em',
    lineHeight: '3.3333em',
    display: 'inherit'
  }
};

const RunListItem = React.createClass({
  formatDateTime(unix_time) {
    return new Date(unix_time).toLocaleString();
  },
  handleSelect(event) {
    let {ctrlKey, shiftKey} = event.nativeEvent;
    event.stopPropagation();
    this.props.handleSelect(this.props.key, ctrlKey, shiftKey);
  },
  render() {
    let {run} = this.props;
    let {annotation} = run;
    let date_time = this.formatDateTime(run.unix_time);
    let classes = classSet({'select-run-button': true, selected: run.selected});
    return (
      <div style={Style.RunListItem}>
        <div style={{display: 'inherit', flexDirection: 'column'}}>
          <div style={Style.DateTime}>{date_time}</div>
          <div style={Style.AnnotationFragment}>{annotation}</div>
        </div>
        <div style={Style.OpenRunButton}><i>O</i></div>
      </div>
    );
  }
});

const RunListActionBar = React.createClass({
  render() {
    let action_buttons = (this.props.actionable) ? [
      <span><i className='fa fa-trash' /></span>
    ] : null;
    return (
      <div className='run-list-action-bar'>
        <span>Runs</span>
        <span className='action-buttons'>
          {action_buttons}
        </span>
      </div>
    );
  }
});

const RunList = React.createClass({
  getInitialState() {
    return {runs: quest.runs, pivot: null};
  },
  clearSelected(runs) {
    return _.map(runs, run => _.assign({}, run, {selected: false}));
  },
  clearAll() {
    this.setState({runs: this.clearSelected(this.state.runs)});
  },
  getIndex(runs, id) {
    return _.findIndex(runs, run => (run.id === id));
  },
  selectRuns(runs, ...keys) {
    return _.map(runs, (run, index) => {
      if (_.findIndex(keys, key => (key === index)) > -1) run.selected = true;
      return run;
    });
  },
  toggleRuns(runs, ...keys) {
    let new_runs = _.clone(runs, true);
    keys.forEach(key => new_runs[key].selected = !new_runs[key].selected);
    return new_runs;
  },
  handleSelect(key, add, include) {
    if (include) {
      let select_range = [];
      if (this.state.pivot) {
        let pivot_index = this.getIndex(this.state.runs, this.state.pivot);
        let [min, max] = [pivot_index, key].sort();
        select_range = _.range(min, max + 1);
      } else select_range = _.range(key + 1);
      let clear_runs = this.clearSelected(this.state.runs);
      let runs = this.selectRuns(clear_runs, ...select_range);
      this.setState({runs});
    } else if (add) {
      let runs = this.toggleRuns(this.state.runs, key);
      let pivot = (runs[key].selected) ? runs[key].id : null;
      this.setState({runs, pivot});
    } else {
      let clear_runs = this.clearSelected(this.state.runs);
      let runs = this.selectRuns(clear_runs, key);
      let pivot = runs[key].id;
      this.setState({runs, pivot});
    }
  },
  render() {
    let {runs} = this.state;
    let {handleSelect} = this;
    let actionable = _.some(runs, 'selected');
    let runListItems = runs.map((run, key) => <RunListItem
      {...{run, handleSelect, key}} />);
    return (
      <div style={Style.RunList}>
        <RunListActionBar {...{actionable}} />
        <div style={Style.RunListItems}>
          {runListItems}
        </div>
      </div>
    );
  }
});

export default RunList;
