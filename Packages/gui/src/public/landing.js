import React from 'react';
import FluxComponent from 'flummox/component';
import StyleSheet from 'react-style';
import autobind from 'autobind-decorator';
import {Link} from 'react-router';
import {first} from 'lodash';
import {NoSelect, Body, Main} from './util/styles';
import {NavBar, NavItem} from './components/navbar';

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
  render() {
    const {quests} = this.props;
    const list_items = quests.map((q, key) =>
      <QuestListItem {...{key, ...q}} />
    );
    return <div>
      Your Quests:
      {list_items}
    </div>;
  }
}

class QuestListItem extends React.Component {
  render() {
    const {questId, name} = this.props;
    return <div>
      <Link to={`/${questId}`}>{name}</Link>
    </div>;
  }
}
