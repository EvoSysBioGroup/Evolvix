import React from 'react/addons';
import {Stack, Set, Range} from 'immutable';
import FluxComponent from 'flummox/component';
import StyleSheet from 'react-style';
import ace from 'brace';
import autobind from 'autobind-decorator';
import {first, tail, sortBy, findLast} from 'lodash';
import {debounce} from 'decorate-this';
import MaterialIcon from './components/material-icon';
import {NavBar, NavItem} from './components/navbar';
import {
  Body, Main, Sidebar, NoSelect,
  FadeIn, FadeOut, HorizontalDivider
} from './util/styles';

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
    // borderBottom: 'solid 1px #F5F5F5',
    padding: '0.5em'
  },
  SelectedRunListItem: {
    backgroundColor: 'lightgray'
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
    alignItems: 'center',
    minHeight: '2.25em',
    minWidth: '4em',
    textTransform: 'uppercase',
    fontFamily: 'Roboto',
    padding: '0 0.5em',
    margin: '0.375em 0.5em',
    borderRadius: '0.125em',
    cursor: 'pointer',
    justifyContent: 'center',
    transition: 'all 450ms cubic-bezier(0.23, 1, 0.32, 1) 0ms'
  },
  ButtonHover: {
     backgroundColor: 'rgba(153, 153, 153, 0.20)'
  },
  ButtonGroup: {
    display: 'flex',
    flexShrink: 0,
    flexDirection: 'row',
    justifyContent: 'space-around'
  },
  DisabledButton: {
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
  MultiSelect: {
    overflow: 'auto'
  },
  ModalBackground: {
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
    const {questId} = ids;
    try {
      await updateSource(ids, editSession.getValue());
      const {runId} = await runQuest(ids);
      openRun({questId, runId});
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

class RunList extends React.Component {
  constructor() {
    super();
    this.state = {
      warn: false,
      selected: new Set,
      pivot: Stack.of(0)
    };
  }
  @autobind handleOpen() {
    const {runs, ids} = this.props;
    const {selected} = this.state;
    const {questId} = ids;
    selected.forEach(key => openRun({questId, runId: runs.get(key).runId}));
  }
  @autobind handleDelete() {
    this.setState({warn: true});
  }
  @autobind clearWarning() {
    return new Promise(resolve => this.setState({warn: false}, resolve));
  }
  @autobind async deleteSelected() {
    const {selected} = this.state;
    const {ids, flux, runs} = this.props;
    const {deleteRun} = flux.getActions('editor');
    const tasks = selected.map(key => deleteRun(ids, runs.get(key)));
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
    const {handleOpen, handleDelete} = this;
    const runs = this.props.runs.map((run, key) => {
      const props = {...run,
        selected: selected.includes(key),
        onClick: event => this.handleClick(event, key)
      };
      return <FluxComponent key={key} connectToStores={['editor']}>
        <RunListItem {...props} />
      </FluxComponent>;
    });
    const warning_props = {
      active: warn,
      onConfirm: this.deleteSelected,
      onCancel: this.clearWarning
    };
    const disabled = selected.isEmpty();
    const delete_props = {disabled,
      onClick: handleDelete
    };
    const open_props = {disabled,
      onClick: handleOpen
    };
    return <run-list styles={[Style.RunList]}>
      <DeleteWarning {...warning_props} />
      <ButtonGroup>
        <Button {...delete_props}>Delete</Button>
        <Button {...open_props}>Open</Button>
      </ButtonGroup>
      <div styles={[HorizontalDivider]} />
      <multi-select styles={[Style.MultiSelect]}>
        {runs.toArray()}
      </multi-select>
    </run-list>;
  }
}

class ButtonGroup extends React.Component {
  render() {
    const props = {styles: [Style.ButtonGroup]};
    return <div {...props}>{this.props.children}</div>;
  }
}


class Button extends React.Component {
  constructor() {
    super();
    this.state = {hovered: false};
  }
  render() {
    const {disabled, onClick} = this.props;
    const {hovered} = this.state;
    const props = {
      onClick: disabled ? null : onClick,
      onMouseEnter: () => this.setState({hovered: true}),
      onMouseLeave: () => this.setState({hovered: false}),
      styles: [
        NoSelect, Style.Button,
        hovered ? Style.ButtonHover : null,
        disabled ? Style.DisabledButton : null
      ]
    };
    return <div {...props}>
      {this.props.children}
    </div>;
  }
}

class RunListItem extends React.Component {
  @autobind open() {
    const {runId} = this.props;
    const {questId} = this.props.ids;
    openRun({questId, runId});
  }
  formatTimestamp(ts) {
    return (new Date(ts)).toLocaleString();
  }
  render() {
    const {onClick, timestamp, annotation, selected} = this.props;
    const props = {onClick,
      onDoubleClick: this.open,
      styles: [NoSelect, Style.RunListItem,
        selected ? Style.SelectedRunListItem : null
      ]
    };
    return <div {...props}>
      <div>{this.formatTimestamp(timestamp)}</div>
      <div styles={[Style.RunListItemAnnotation]}>{annotation}</div>
    </div>;
  }
}

class DeleteWarning extends React.Component {
  render() {
    const {active, onCancel, onConfirm} = this.props;
    const noop = (e) => e.stopPropagation();
    const styles = [NoSelect, Style.ModalBackground,
      active ? FadeIn : FadeOut
    ];
    const cancel_props = {onClick: onCancel};
    const delete_props = {onClick: onConfirm};
    return <div styles={styles} onClick={onCancel}>
      <div onClick={noop} styles={[Style.ModalWindow]}>
        <div styles={[Style.Header]}>Warning</div>
        <p>Are you sure you wish to delete the selected runs?</p>
        <br />
        <div styles={[HorizontalDivider]} />
        <ButtonGroup>
          <Button {...cancel_props}>Cancel</Button>
          <Button {...delete_props}>Delete</Button>
        </ButtonGroup>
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
