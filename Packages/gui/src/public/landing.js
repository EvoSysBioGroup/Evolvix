import React from 'react';
import FluxComponent from 'flummox/component';
import {Stack, Set, Range} from 'immutable';
import StyleSheet from 'react-style';
import autobind from 'autobind-decorator';
import {Link} from 'react-router';
import {first} from 'lodash';
import {
  NoSelect, Body, Main, MultiSelect, HorizontalDivider
} from './util/styles';
import {NavBar, NavItem} from './components/navbar';
import Warning from './components/warning';
import {Button, ButtonGroup} from './components/button';

const Style = StyleSheet.create({
  QuestList: {
    padding: '10em',
    display: 'flex',
    flexDirection: 'column',
    flexGrow: 1
  },
  QuestListItem: {
    fontFamily: 'Roboto',
    fontSize: '0.9em',
    cursor: 'pointer',
    display: 'flex',
    minHeight: '3em',
    flexDirection: 'column',
    justifyContent: 'center',
    padding: '0.5em'
  },
  SelectedQuestListItem: {
    backgroundColor: 'lightgray'
  }
});


export default class LandingAdaptor extends React.Component {
  render() {
    return <FluxComponent connectToStores={['landing']}>
      <Landing {...this.props.params} />
    </FluxComponent>;
  }
}
class Landing extends React.Component {
  @autobind handleImport() {
    const {flux} = this.props;
    const {importQuest} = flux.getActions('landing');
    const input = document.createElement('input');
    input.setAttribute('type', 'file');
    input.setAttribute('multiple', false);
    input.onchange = () => {
      try {importQuest(first(input.files));}
      catch (e) {console.log(e.message);}
    };
    input.click();
  }
  componentWillMount() {
    const {flux} = this.props;
    const {getQuests} = flux.getActions('landing');
    getQuests();
  }
  render() {
    return <div styles={[Body]}>
      <NavBar>
        <NavItem isBrand target='/'>Evolvix</NavItem>
        <NavItem target='/docs'>Help</NavItem>
        <NavItem alignRight onClick={this.handleImport}>Import</NavItem>
      </NavBar>
      <main styles={[Main]}>
        <FluxComponent connectToStores={['landing']}>
          <QuestList />
        </FluxComponent>
      </main>
    </div>;
  }
}

class QuestList extends React.Component {
  constructor() {
    super();
    this.state = {
      warn: false,
      selected: new Set,
      pivot: Stack.of(0)
    };
  }
  @autobind handleDelete() {
    this.setState({warn: true});
  }
  @autobind clearWarning() {
    return new Promise(resolve => this.setState({warn: false}, resolve));
  }
  @autobind async deleteSelected() {
    const {selected} = this.state;
    const {flux, quests} = this.props;
    const {deleteQuest} = flux.getActions('editor');
    const tasks = selected.map(key => deleteQuest(quests.get(key)));
    try {
      for (let task of tasks) await task;
      await this.setSelected();
      await this.clearWarning();
    } catch (e) {
      console.log(e.message);
    }
  }
  @autobind select(...keys) {
    return new Promise(resolve => this.setState(({selected}) => ({
      selected: keys.reduce((set, key) => set.add(key), selected)
    }), resolve));
  }
  @autobind deselect(...keys) {
    return new Promise(resolve => this.setState(({selected}) => ({
      selected: keys.reduce((set, key) => set.delete(key), selected)
    }), resolve));
  }
  @autobind setSelected(...keys) {
    return new Promise(resolve => this.setState(({selected}) => ({
      selected: Set.of(...keys)
    }), resolve));
  }
  @autobind pushPivot(key) {
    return new Promise(resolve => this.setState(({pivot}) => ({
      pivot: pivot.push(key)
    }), resolve));
  }
  @autobind popPivot() {
    return new Promise(resolve => this.setState(({pivot}) => ({
      pivot: pivot.pop()
    }), resolve));
  }
  @autobind setPivot(key) {
    return new Promise(resolve => this.setState({
      pivot: Stack.of(key)
    }, resolve));
  }
  @autobind async handleClick(event, key) {
    const {pivot, selected} = this.state;
    const {ctrlKey, shiftKey} = event;
    if (ctrlKey) {
      if (selected.includes(key)) {
        await this.deselect(key);
        await this.popPivot();
      } else {
        await this.select(key);
        await this.pushPivot(key);
      }
    } else if (shiftKey) {
      const bound = pivot.first() || selected.last()
      this.select(...Range(bound, key).toSet().union([bound, key]).toArray());
    } else {
      await this.setSelected(key);
      await this.setPivot(key);
    }
  }
  render() {
    const {warn, selected} = this.state;
    const {handleDelete} = this;
    const quests = this.props.quests.map((quest, key) => {
      const props = {...quest,
        selected: selected.includes(key),
        onClick: event => this.handleClick(event, key)
      };
      return <FluxComponent key={key} connectToStores={['landing']}>
        <QuestListItem {...props} />
      </FluxComponent>;
    });
    const warning_props = {
      active: warn,
      onConfirm: this.deleteSelected,
      onCancel: this.clearWarning
    };
    const disabled = selected.isEmpty();
    const delete_props = {disabled, onClick: handleDelete};
    const export_props = {disabled, onClick: handleDelete};
    return <quest-list styles={[Style.QuestList]}>
      <Warning {...warning_props}>
        Are you sure you wish to delete the selected quests?
      </Warning>
      <ButtonGroup>
        <Button {...delete_props}>Delete</Button>
        <Button {...export_props}>Export</Button>
      </ButtonGroup>
      <div styles={[HorizontalDivider]} />
      <multi-select styles={[MultiSelect]}>
        {quests}
      </multi-select>
    </quest-list>;
  }
}

class QuestListItem extends React.Component {
  render() {
    const {questId, name, selected, onClick} = this.props;
    const props = {onClick,
      styles: [NoSelect, Style.QuestListItem,
        selected ? Style.SelectedQuestListItem : null
      ]
    };
    return <div {...props}>
      <div>{name}</div>
    </div>;
  }
}
