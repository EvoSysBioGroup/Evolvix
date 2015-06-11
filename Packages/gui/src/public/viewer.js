import React from 'react';
import Rx from 'rx';
import FluxComponent from 'flummox/component';
import StyleSheet from 'react-style';
import ace from 'brace';
import autobind from 'autobind-decorator';
import {debounce} from 'decorate-this';
import {Pre, NoSelect, Body, Main, Sidebar} from './util/styles';
import {NavBar, NavItem} from './components/navbar';

const Style = StyleSheet.create({
  Annotator: {
    display: 'flex',
    flexDirection: 'column',
    flexShrink: 0
  },
  AnnotationToggle: {
    transitionDuration: '0.5s',
    color: 'white',
    fontSize: '1.25em',
    fontFamily: 'Roboto',
    textAlign: 'center',
    cursor: 'pointer'
  },
  Split: {
    display: 'flex',
    transitionDuration: '0.5s',
    flexGrow: 1
  },
  Plot: {
    backgroundRepeat: 'no-repeat',
    backgroundSize: 'contain',
    backgroundPosition: 'center',
    backgroundColor: 'white',
    transitionDuration: '0.5s'
  },
  QuestViewer: {
    position: 'relative',
    transitionDuration: '1s'
  },
  PlotList: {
    overflow: 'auto',
    flexGrow: 1,
    outline: 0
  },
  PlotListItem: {
    fontFamily: 'Roboto',
    display: 'flex',
    justifyContent: 'center',
    cursor: 'pointer',
    flexDirection: 'column'
  },
  Selected: {
    boxShadow: '0px 0px 20px 2px rgba(50, 50, 50, 0.75)'
  }
});

export default class ViewerAdaptor extends React.Component {
  render() {
    return <FluxComponent connectToStores={['viewer']}>
      <Viewer {...this.props.params} />
    </FluxComponent>;
  }
}
class Viewer extends React.Component {
  constructor() {
    super();
    this.state = {keyListener: Rx.Observable.fromEvent(document, 'keydown')};
  }
  render() {
    const {orientation, showPlot, showQuest, flux} = this.props;
    const {rotate, toggleQuest, togglePlot} = flux.getActions('viewer');
    return <div styles={[Body]}>
      <NavBar>
        <NavItem isBrand target='/'>Evolvix</NavItem>
        <NavItem target='/docs'>Help</NavItem>
        <NavItem alignRight
          inactive={!showPlot}
          onClick={e => togglePlot(showPlot)}>Plot</NavItem>
        <NavItem alignRight
          inactive={!showQuest}
          onClick={e => toggleQuest(showQuest)}>Quest</NavItem>
        <NavItem alignRight onClick={() => rotate(orientation)}>Rotate</NavItem>
      </NavBar>
      <main styles={[Main]}>
        <sidebar styles={[Sidebar]}>
          <FluxComponent connectToStores={['viewer']}>
            <PlotList />
          </FluxComponent>
          <FluxComponent connectToStores={['viewer']}>
            <Annotator />
          </FluxComponent>
        </sidebar>
        <FluxComponent connectToStores={['viewer']}>
          <Split>
            <FluxComponent connectToStores={['viewer']}>
              <Plot />
            </FluxComponent>
            <FluxComponent connectToStores={['viewer']}>
              <QuestViewer />
            </FluxComponent>
          </Split>
        </FluxComponent>
      </main>
    </div>;
  }
  async componentWillMount() {
    const {questId, runId} = this.props;
    const {getPlots, getSource, getAnnotation, setIds, setSelected} =
      this.props.flux.getActions('viewer');
    const tasks = [getSource, getPlots, getAnnotation].map(task => task({
      questId, runId
    }));
    setIds({questId, runId});
    for (let task of tasks) try {
      await task;
    } catch (e) {
      console.log(e.message)
    }
    try {
      setSelected(0);
    } catch (e) {
      console.log(e.message);
    }
  }
  componentDidMount() {
    const {flux} = this.props;
    const {setSelected, toggleIsAnnotating} = flux.getActions('viewer');
    const {keyListener} = this.state;
    const codes = keyListener.map(e => e.keyCode);
    codes
      .filter(() => !this.props.isAnnotating)
      .forEach(code => {
        try {
          if (code === 40 || code === 39)
            setSelected(this.props.selected.index + 1);
          else if (code === 37 || code === 38)
            setSelected(this.props.selected.index - 1);
        } catch (ignore) {};
      });
    codes.filter(c => c === 27).forEach(() => toggleIsAnnotating(true));
    codes
      .filter(() => !this.props.isAnnotating)
      .filter(c => /[a-z0-9]/i.test(String.fromCharCode(c)))
      .forEach(() => toggleIsAnnotating(this.props.isAnnotating));
  }
  componentWillUnmount() {
    this.state.keyListener.dispose();
  }
}

class Split extends React.Component {
  render() {
    const style = {flexDirection: this.props.orientation};
    return <div styles={[Style.Split, style]}>{this.props.children}</div>
  }
}

class QuestViewer extends React.Component {
  constructor() {
    const editNode = document.createElement('editor');
    const {style} = editNode;
    style.top = style.bottom = style.left = style.right = 0;
    style.position = 'absolute';
    const editor = ace.edit(editNode);
    editor.setOptions({
      readOnly: true,
      highlightActiveLine: false,
      highlightGutterLine: false
    });
    editor.renderer.$cursorLayer.element.style.opacity = 0; // hide the cursor
    super();
    this.state = {editNode, editor};
  }
  componentDidUpdate(old_props) {
    if (this.props.source !== old_props.source) {
      this.state.editor.setValue(this.props.source, -1);
    }
  }
  componentDidMount() {
    React.findDOMNode(this).appendChild(this.state.editNode);
  }
  render() {
    const style = {flexGrow: this.props.showQuest ? 1 : 0.000001};
    return <div styles={[Style.QuestViewer, style]} />;
  }
}

class Plot extends React.Component {
  render() {
    const {showPlot} = this.props;
    const style = {
      backgroundImage: `url("${this.props.selected.url}")`,
      flexGrow: showPlot ? 1 : 0.000001
    };
    return <div styles={[Style.Plot, style]} />;
  }
}

class PlotList extends React.Component {
  render() {
    const {setSelected} = this.props.flux.getActions('viewer');
    const onKeyDown = e => e.preventDefault();
    const tabIndex = -1;
    const styles = [Style.PlotList];
    const list_items = this.props.plots.map((plot, key) => {
      const selected = this.props.selected.index === key;
      const onClick = () => setSelected(key);
      return <PlotListItem {...{selected, onClick, key}} {...plot} />;
    });
    return <div {...{onKeyDown, tabIndex, styles}}>{list_items}</div>;
  }
}

class PlotListItem extends React.Component {
  render() {
    const {url, name, onClick, selected} = this.props;
    const img_style = {maxWidth: '100%', maxHeight: '100%'};
    const style = [
      this.props.selected ? Style.Selected : null
    ];
    return <div onClick={onClick} styles={[Style.PlotListItem, style]}>
      <div styles={{display: 'flex', alignSelf: 'center'}}>{name}</div>
      <img src={url} styles={[img_style]} />
    </div>;
  }
  componentDidUpdate() {
    if (this.props.selected) {
      const node = React.findDOMNode(this);
      const {parentNode} = node;
      const nodeRect = node.getBoundingClientRect();
      const parentRect = parentNode.getBoundingClientRect();
      if (nodeRect.top < 50) parentNode.scrollTop = node.offsetTop - 48;
      else if (nodeRect.bottom > parentRect.height) node.scrollIntoView(false);
    }
  }
}

class Annotator extends React.Component {
  constructor() {
    super();
    this.state = {value: '', status: 'default'};
  }
  componentDidUpdate() {
    if (this.props.isAnnotating) React.findDOMNode(this.refs.textarea).focus();
  }
  @autobind handleChange(event) {
    const {value} = event.target;
    this.setState({value}, () => this.saveAnnotation(value));
  }
  @autobind @debounce(1500) async saveAnnotation(annotation) {
    const {ids, flux} = this.props;
    const {updateAnnotation} = flux.getActions('viewer');
    try {
      await updateAnnotation(ids, annotation);
      this.setState({status: 'success'}, this.resetStatus);
    } catch (e) {
      this.setState({status: 'error'}, this.resetStatus);
    };
  }
  @autobind @debounce(1500)
  resetStatus() {
    this.setState({status: 'default'});
  }
  componentWillReceiveProps(props) {
    this.setState({value: props.annotation});
  }
  render() {
    const editor_style = {resize: 'none', flexBasis: '20em'};
    const {status, value} = this.state;
    const {isAnnotating, flux, annotation} = this.props;
    const {toggleIsAnnotating} = flux.getActions('viewer');
    const onClick = () => toggleIsAnnotating(isAnnotating);
    const editor = (this.props.isAnnotating) ? <textarea
      onChange={this.handleChange} ref='textarea'
      value={value} styles={[editor_style]} /> : null;
    return <div styles={[Style.Annotator]}>
      <AnnotationToggle {...{status, onClick}} />
      {editor}
    </div>;
  }
}

class AnnotationToggle extends React.Component {
  render() {
    const style = {
      default: {backgroundColor: '#03A9F4'},
      success: {backgroundColor: '#4CAF50'},
      error: {backgroundColor: '#D50000'}
    };
    const message = {
      default: 'Annotate',
      success: 'Changes saved',
      error: 'Changes not saved'
    };
    const {onClick, status} = this.props;
    const styles = [Style.AnnotationToggle, style[status]];
    return <div {...{styles, onClick}}>{message[status]}</div>;
  }
}
