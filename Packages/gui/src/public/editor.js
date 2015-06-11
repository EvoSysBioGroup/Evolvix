import React from 'react';
import FluxComponent from 'flummox/component';
import StyleSheet from 'react-style';
import ace from 'brace';
import autobind from 'autobind-decorator';
import {debounce} from 'decorate-this';
import {NavBar, NavItem} from './components/navbar';
import {Body, Main, Sidebar} from './util/styles';


const Style = StyleSheet.create({
  QuestEditor: {
    display: 'flex',
    position: 'relative',
    flexGrow: 1
  },
});

export default class EditorAdaptor extends React.Component {
  render() {
    return <FluxComponent connectToStores={['editor']}>
      <Editor {...this.props.params} />
    </FluxComponent>;
  }
}
class Editor extends React.Component {
  async componentWillMount() {
    const {questId} = this.props;
    const {setIds, getSource} = this.props.flux.getActions('editor');
    setIds({questId});
    try {
      await getSource({questId});
    } catch (e) {
      console.log(e.message);
    }
  }
  render() {
    return <div styles={[Body]}>
      <NavBar>
        <NavItem isBrand target='/'>Evolvix</NavItem>
        <NavItem target='/docs'>Help</NavItem>
        <NavItem alignRight>Export</NavItem>
        <NavItem alignRight>Save</NavItem>
        <NavItem alignRight>Run</NavItem>
      </NavBar>
      <main styles={[Main]}>
        <sidebar styles={[Sidebar]}>
          Help me
        </sidebar>
        <FluxComponent connectToStores={['editor']}>
          <QuestEditor />
        </FluxComponent>
      </main>
    </div>;
  }
}

class QuestEditor extends React.Component {
  componentDidMount() {
    const node = React.findDOMNode(this);
    this.editor = ace.edit(node);
    this.editor.setSession(this.props.editSession);
    this.editor.on('paste', this.handleChange);
    this.editor.on('change', () => {
      if (this.editor.curOp && this.editor.curOp.command.name) {
        this.handleChange();
      }
    });
  }
  @autobind @debounce(1500) async handleChange() {
    const {editSession, ids, flux} = this.props;
    const {updateSource, updateSaveStatus} = flux.getActions('editor');
    try {
      await updateSource(ids, editSession.getValue());
    } catch (e) {
      console.log(e.message);
    }
  }
  render() {
    return <div styles={[Style.QuestEditor]} />;
  }
}
