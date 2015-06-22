import React from 'react/addons';
import FluxComponent from 'flummox/component';
import StyleSheet from 'react-style';
import {Toolbar, ToolbarGroup, RaisedButton, Styles, SvgIcon} from 'material-ui';
import ace from 'brace';
import autobind from 'autobind-decorator';
import {first, tail, sortBy, findLast} from 'lodash';
import {debounce} from 'decorate-this';
import {NavBar, MaterialIcon, NavItem} from './components/navbar';
import {OpenInNew} from './components/icons';
import {Body, Main, Sidebar, NoSelect} from './util/styles';

const ThemeManager = new Styles.ThemeManager;
ThemeManager.setTheme({
  getPalette() {
    return {
      primaryColor1: Styles.Colors.lightBlue500,
      primary2Color: Styles.Colors.lightBlue700,
      primary3Color: Styles.Colors.lightBlue100,
      accent3Color: Styles.Colors.red500,
      accent1Color: Styles.Colors.red200,
      accent2Color: Styles.Colors.red100,
    }
  },
  getComponentThemes(palette) {
    return {};
  }
});

const Style = StyleSheet.create({
  QuestEditor: {
    display: 'flex',
    position: 'relative',
    flexGrow: 1
  },
  RunList: {
    display: 'flex',
    flexDirection: 'column',
    flexGrow: 1
  },
  RunListItem: {
    fontFamily: 'Roboto',
    fontSize: '0.9em',
    cursor: 'pointer',
    display: 'flex',
    minHeight: '3em',
    flexDirection: 'column',
    justifyContent: 'center',
    borderBottom: 'solid 1px #F5F5F5',
    padding: '0.5em'
  },
  RunListItemAnnotation: {
    marginLeft: '2em',
    fontSize: '0.8em',
    whiteSpace: 'pre-wrap',
  },
  ButtonBar: {
    display: 'flex',
    flexBasis: '3em',
    flexShrink: 0,
    fontFamily: 'Roboto',
    justifyContent: 'space-between'
  },
  Button: {
    display: 'flex',
    fontSize: '1.125em',
    cursor: 'pointer',
    color: '#656565',
    margin: '0.25em',
    justifyContent: 'center',
    flexGrow: 1,
    boxShadow: `0 0.08em 0.25em rgba(0,0,0,0.12),
                0 0.08em 0.25em rgba(0,0,0,0.24)`
  },
  InactiveButton: {
    backgroundColor: 'lightgray',
    color: '#656565',
    boxShadow: 'none',
    cursor: 'default'
  },
  ButtonLabel: {
    fontSize: 'inherit',
    display: 'flex',
    justifyContent: 'center',
    flexDirection: 'column'
  },
  ModalBackground: {
    transition: 'visibility 0s linear 0s, opacity 0.2s linear',
    visibility: 'visible',
    opacity: 1,
    position: 'absolute',
    top: 0, bottom: 0, left: 0, right: 0,
    zIndex: 10,
    display: 'flex',
    justifyContent: 'center',
    backgroundColor: 'rgba(0, 0, 0, 0.6)'
  },
  ModalWindow: {
    flexBasis: '16em',
    alignSelf: 'center',
    display: 'flex',
    flexDirection: 'column',
    borderRadius: '2em',
    padding: '2em',
    fontFamily: 'Roboto',
    fontSize: '1.2em',
    backgroundColor: 'white'
  },
  Header: {
    lineHeight: '2em',
    fontWeight: 'bold',
    fontSize: '1.4em'
  },
  Toast: {
    position: 'absolute',
    top: '1em', right: '2em',
    zIndex: 9,
    padding: '0.6em',
    borderRadius: '1em',
    backgroundColor: 'rgba(0, 0, 0, 0.3)',
    fontFamily: 'Roboto'
  }
});

export default class EditorAdaptor extends React.Component {
  render() {
    return <FluxComponent connectToStores={['editor']}>
      <Editor {...this.props.params} />
    </FluxComponent>;
  }
}
class Editor extends React.Component {
  static childContextTypes = {muiTheme: React.PropTypes.object};
  getChildContext() {
    return {muiTheme: ThemeManager.getCurrentTheme()};
  }
  async componentWillMount() {
    const {questId} = this.props;
    const {setIds, getSource, getRuns} = this.props.flux.getActions('editor');
    const tasks = [getSource, getRuns].map(task => task({questId}));
    setIds({questId});
    for (let task of tasks) try {
      await task;
    } catch (e) {
      console.log(e.message)
    };
  }
  @autobind async handleRunClicked() {
    const {editSession, ids, flux} = this.props;
    const {updateSource, getRuns, runQuest} = flux.getActions('editor');
    try {
      await updateSource(ids, editSession.getValue());
      const run = await runQuest(ids);
      openRun(run);
    } catch (e) {
      console.log(e.message);
    }
  }
  @autobind handleExportClicked() {
    const {questId} = this.props.ids;
    open(`/quest/${questId}`);
  }
  render() {
    return <div styles={[Body]}>
      <NavBar>
        <NavItem isBrand target='/'>Evolvix</NavItem>
        <NavItem target='/docs'>Help</NavItem>
        <NavItem alignRight onClick={this.handleExportClicked}>Export</NavItem>
        <NavItem alignRight onClick={this.handleRunClicked}>Run</NavItem>
      </NavBar>
      <main styles={[Main]}>
        <sidebar styles={[Sidebar]}>
          <FluxComponent connectToStores={['editor']}>
            <RunList />
          </FluxComponent>
        </sidebar>
        <FluxComponent connectToStores={['editor']}>
          <QuestEditor />
        </FluxComponent>
      </main>
    </div>;
  }
}

class MultiSelectList extends React.Component {
  constructor() {
    super();
    this.state = {selected: [], pivot: [0]};
  }
  @autobind setSelected(key, val) {
    const selected = [].concat(this.state.selected);
    selected[key] = val;
    return new Promise(resolve => this.setState({selected}, resolve));
  }
  @autobind clearSelected() {
    return new Promise(resolve => this.setState({selected: []}, resolve));
  }
  @autobind pushPivot(val) {
    const pivot = [val].concat(this.state.pivot);
    return new Promise(resolve => this.setState({pivot}, resolve));
  }
  @autobind popPivot() {
    const pivot = tail(this.state.pivot);
    return new Promise(resolve => this.setState({pivot}, resolve));
  }
  @autobind setPivot(key) {
    return new Promise(resolve => this.setState({pivot: [key]}, resolve));
  }
  @autobind async handleClick(event, key) {
    const {ctrlKey, shiftKey} = event;
    const {pivot, selected} = this.state;
    if (ctrlKey) {
      if (selected[key]) {
        await this.setSelected(key, false);
        await this.popPivot();
      } else {
        await this.setSelected(key, true);
        await this.pushPivot(key);
      }
    } else if (shiftKey) {
      let first_pivot = first(pivot);
      if (first_pivot == null) first_pivot = findLast(selected);
      const [min, max] = sortBy([first_pivot, key]);
      for (let i = min; i <= max; i++) await this.setSelected(i, true);
    } else {
      await this.clearSelected();
      await this.setSelected(key, true);
      await this.setPivot(key);
    }
  }
  render() {
    const {selected} = this.state;
    const {children} = this.props;
    const {selectedStyle = {backgroundColor: 'lightgray'}} = this.props;
    const action_bar = React.Children.filter(children, child =>
      child.type.name === 'ActionBar'
    );
    React.Children.filter(children, child =>
      child.type.name === 'SelectItem'
    ).map(child => React.addons.cloneWithProps(child, {
      onClick: e => this.handleClick(e, child.key),
      style: selected[child.key] ? selectedStyle : null
    }));
    return <multi-select style={{overflow: 'auto'}}>
      {items}
    </multi-select>;
  }
}

class SelectItem extends React.Component {
  render() {
    return <item>{this.props.children}</item>;
  }
}

class RunList extends React.Component {
  constructor() {
    super();
    this.state = {deleteWarning: false};
  }
  @autobind handleOpen() {
    const {runs, ids} = this.props;
    const {questId} = ids;
    const {selected} = this.refs['run-list'].state;
    selected.forEach((v, k) => {
      if (v) {
        const {runId} = runs[k];
        openRun({runId, questId});
      }
    });
  }
  @autobind handleDelete() {
    this.setState({deleteWarning: true});
  }
  @autobind clearWarning() {
    this.setState({deleteWarning: false});
  }
  @autobind async deleteSelected() {
    const run_list = this.refs['run-list'];
    const {selected} = run_list.state;
    const {ids, flux, runs} = this.props;
    const {deleteRun} = flux.getActions('editor');
    selected.forEach((v, k) => v && deleteRun(ids, this.props.runs[k]));
    await run_list.clearSelected();
    this.clearWarning();
  }
  render() {
    const {deleteWarning} = this.state;
    const {handleOpen, handleDelete} = this;
    const runs = this.props.runs.map((run, key) =>
      <FluxComponent key={key} connectToStores={['editor']}>
        <RunListItem {...run} />
      </FluxComponent>
    );
    return <div styles={[Style.RunList]}>
      <Toolbar>
        <ToolbarGroup>
          <RaisedButton label='Tanner'>

          </RaisedButton>
            <RaisedButton label='Delete' primary={true} />
        </ToolbarGroup>
      </Toolbar>
    </div>;
      // <DeleteWarning onCancel={this.clearWarning}
      //   onConfirm={this.deleteSelected} isActive={deleteWarning} />
      /* <MultiSelectList ref='run-list'>
        <ActionBar>

        </ActionBar>
        {runs}
      </MultiSelectList> */
  }
}

class ActionBar extends React.Component {
  render() {
    return <div>{this.props.children}</div>;
  }
}

class RunListBar extends React.Component {
  render() {
    const open_style = {backgroundColor: '#4CAF50', color: 'white'};
    const delete_style = {backgroundColor: '#F44336', color: 'white'};
    const {enabled, handleOpen, handleDelete} = this.props;
    const noop = (e) => e.stopPropagation();
    return <div styles={[Style.ButtonBar]}>
      <div onClick={enabled ? handleOpen : noop}
          styles={[Style.Button, enabled ? open_style : Style.InactiveButton]}>
        <MaterialIcon styles={[Style.ButtonLabel]} name='open_in_new' />
        <span styles={[Style.ButtonLabel]}>Open Runs</span>
      </div>
      <div onClick={enabled ? handleDelete : noop}
        styles={[Style.Button, enabled ? delete_style : Style.InactiveButton]}>
        <MaterialIcon styles={[Style.ButtonLabel]} name='delete' />
        <span styles={[Style.ButtonLabel]}>Delete Runs</span>
      </div>
    </div>;
  }
}

class RunListItem extends React.Component {
  @autobind handleClick() {
    const {runId} = this.props;
    const {questId} = this.props.ids;
    openRun({questId, runId});
  }
  formatTimestamp(ts) {
    return (new Date(ts)).toLocaleString();
  }
  render() {
    const {onClick, style, timestamp, annotation} = this.props;
    const styles = [NoSelect, Style.RunListItem].concat(style);
    return <div styles={styles} onClick={onClick}
                          onDoubleClick={this.handleClick}>
      <div>{this.formatTimestamp(timestamp)}</div>
      <div styles={[Style.RunListItemAnnotation]}>{annotation}</div>
    </div>;
  }
}

class DeleteWarning extends React.Component {
  render() {
    const {isActive, onCancel, onConfirm} = this.props;
    const noop = (e) => e.stopPropagation();
    const styles = [
      Style.ModalBackground,
      isActive ? {
        visibility: 'visible',
        opacity: 1,
        transition: 'opacity 0.4s linear'
      } : {
        visibility: 'hidden',
        opacity: 0,
        transition: 'visibility 0s 0.4s, opacity 0.4s linear'
      }
    ];
    return <div styles={styles} onClick={onCancel}>
      <div onClick={noop} styles={[NoSelect, Style.ModalWindow]}>
        <div styles={[Style.Header]}>Warning</div>
        <p>Are you sure you wish to delete the selected runs?</p>
        <br />
        <div styles={[Style.ButtonBar]}>
          <div onClick={onCancel} styles={[Style.Button]}>
            <MaterialIcon styles={[Style.ButtonLabel]} name='cancel' />
            <span styles={[Style.ButtonLabel]}>Cancel</span>
          </div>
          <div onClick={onConfirm} styles={[Style.Button]}>
            <MaterialIcon styles={[Style.ButtonLabel]} name='delete' />
            <span styles={[Style.ButtonLabel]}>Delete Runs</span>
          </div>
        </div>
      </div>
    </div>;
  }
}

class QuestEditor extends React.Component {
  constructor() {
    super();
    this.state = {isToastShowing: false};
  }
  componentDidMount() {
    const node = React.findDOMNode(this.refs.editor);
    this.editor = ace.edit(node);
    this.editor.setSession(this.props.editSession);
    this.editor.on('paste', this.handleChange);
    this.editor.on('change', () =>
      this.editor.curOp && this.editor.curOp.command.name && this.handleChange()
    );
  }
  @autobind @debounce(1500) async handleChange() {
    const {editSession, ids, flux} = this.props;
    const {updateSource} = flux.getActions('editor');
    try {
      await updateSource(ids, editSession.getValue());
      this.showToast();
    } catch (e) {
      console.log(e.message);
    }
  }
  @autobind showToast() {
    this.setState({isToastShowing: true}, () =>
      setTimeout(() => this.setState({isToastShowing: false}), 1500)
    );
  }
  render() {
    const {isToastShowing} = this.state;
    return <div styles={[Style.QuestEditor]}>
      <Toast {...{isToastShowing}}>Changes Saved...</Toast>
      <editor ref='editor' styles={[{flexGrow: 1}]} />
    </div>;
  }
}

class Toast extends React.Component {
  render() {
    const styles = [
      NoSelect,
      Style.Toast,
      this.props.isToastShowing ? {
        visibility: 'visible',
        opacity: 1,
        transition: 'opacity 0.4s linear'
      } : {
        visibility: 'hidden',
        opacity: 0,
        transition: 'visibility 0s 0.4s, opacity 0.4s linear'
      }
    ];
    return <toast styles={styles}>{this.props.children}</toast>;
  }
}

function openRun(ids) {
  const {questId, runId} = ids;
  const url = `/${questId}/${runId}`;
  const popupHeight = window.screen.height - 48;
  const options = [
    'toolbar=0', 'location=0', 'width=866', `height=${popupHeight}`
  ].join();
  open(url, null, options);
}
