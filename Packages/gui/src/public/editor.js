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
import Warning from './components/warning';
import {Button, ButtonGroup} from './components/button';
import {
  Body, Main, Sidebar, NoSelect, MultiSelect,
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

// Whole view must be wrapped in a Flux components. , so I connect to editor store. So Editor component will receive properties
// properties form the store.

// if it is in an adaptor then the editor takes responsibilitz to give itself the properties that it needs
// else a router would have to do it all.... *i want to render an editor....  ====> single responsibility issue

//  EditorAdaptor is exported...   to provide the content expected by the "import Editor from './editor';    "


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
    // above is a "Destructure" == Javascript feature saying:
    // this.props is an object which contains: whatever is in the {  a,b,c }
    //   AS LONG AS a,b,c are defined in this.props.
    ///   ===> make the contents of an object available as local variables
    ///   ====> super useful....   ==> pull all out and use as local...
    ///   === like a name space scoping thing....     === By REFERENCE!

    //   previously:    (before Javascript6 )
    //      var editSession  = this.props.editSession    (for each var...)

    const {updateSource, getRuns, runQuest} = flux.getActions('editor');
    const {questId} = ids;
    try {
      await updateSource(ids, editSession.getValue());

      // await yields flow to anybody else (eventloop) until
      /// updateSource is what is being awaited,

      //    await  can be in front of anything that returns a promise
      //        (runtime error if awaiting something without promise)
      ////     but if I want to be sure that I'm informed of completion,
      //    I need to await a promise (promise without await will
      // complete silently or not)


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

    /// JSX is only in Render...

    // JSX syntax, entirely declaratively.
    // NO COMMENTS in JSX...  (disturbs the transpilation .....
    // filled recursively....)

    // 1. div stypes gets a body with
         /// Tanner has shared stypes (not worth putting in a class, but share
         // ... eg. outer container fills 100% height + width see utile.)


    /// ALL React components: Tanner follows face book on have large caps for
    // Start/// all html5 are lowercase everyting

    // Evolvix coponents have the following convention:

    // alignRigh === exception, alightLeft doesnt exist as it is implied.

    ///   onClick  == part of the React Event system:
    //    this.handleRunClicked   means THIS class has a member function handle....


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
      warn: false,          // if you have some selected : click delete
                        // => set warn to true => react displays the warning box.
      selected: new Set,    // unordered set of Keys of those selected
      pivot: Stack.of(0)     // first one to be clicked if anybody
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
    const {ctrlKey, metaKey, shiftKey} = event;
    // indexOf returns an integer index of the location in an iterable
    // (ie array or string). returns -1 if not there
    const isMac = () => navigator.platform.indexOf('Mac') > -1;
    const isWin = () => navigator.platform.indexOf('Win') > -1;
    if ((isMac() && metaKey) || ctrlKey) {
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
      confirm: 'Delete',
      cancel: 'Cancel',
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
      <Warning {...warning_props}>
        Are you sure you wish to delete the selected runs?
      </Warning>
      <ButtonGroup>
        <Button {...delete_props}>Delete</Button>
        <Button {...open_props}>Open</Button>
      </ButtonGroup>
      <div styles={[HorizontalDivider]} />
      <multi-select styles={[MultiSelect]}>
        {runs.toArray()}
      </multi-select>
    </run-list>;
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
