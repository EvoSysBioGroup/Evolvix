/*
 * NodeState.cpp
 *
 *  Created on: Mar 3, 2015
 *      Author: dinesh
 */

#include "NodeState.hpp"

NodeState::NodeState(std::uint8_t state) :
		currentState(state) {}

NodeState::NodeState() :
		currentState(state4) {}

NodeState::~NodeState() {}

std::uint8_t NodeState::NextState(std::uint8_t nextSize) {
	if (currentState == state4 && nextSize >= NodeSize4)
		return state16;
	else if (currentState == state16 && nextSize >= NodeSize16)
		return state48;
	else if (currentState == state48 && nextSize >= NodeSize48)
		return state256;
	else if (currentState == state256 && nextSize < NodeSize48)
		return state48;
	else if (currentState == state48 && nextSize < NodeSize16)
		return state16;
	else if (currentState == state16 && nextSize < NodeSize4)
		return state4;
	return stateError;
}

std::uint8_t NodeState::GetNodeSize() const {
	return size;
}
void NodeState::IncrementSize() {
	size++;
}
void NodeState::DecrementSize() {
	size--;
}

/* This Constructor is called when the ConstructInternalNode is
 *  first initialized.
 */
NodeState4::NodeState4() :
		NodeState(state4), Key(NodeSize4, 0), Child(NodeSize4, nullptr), currentState(
				state16) {
}

/* This Constructor is called when Node4 is constructed by
 * decrementing from Node16.
 */
NodeState4::NodeState4(const NodeState& oldState) :
		NodeState(NodeSize4), Key(oldState.getKeys().begin(),
				oldState.getKeys().end()), Child(oldState.getChild().begin(),
				oldState.getChild().begin() + oldState.size) {
}

KeyArrayType& NodeState4::getKeys() const {
	return Key;
}

ChildArrayType& NodeState4::getChild() const {
	return Child;
}

NodeState16::NodeState16(const NodeState& oldState) :
		NodeState(state16), Key(NodeSize16, 0), Child(NodeSize16, nullptr) {
	KeyIterator keyIt = Key.begin();
	ChildIterator childIt = Child.begin();
	if (oldState.currentState == state4) {
		// incrementing to NodeType16 from NodeType4
		// first copy the key array as such
		Key.insert(keyIt++, oldState.getKeys().begin(),
				oldState.getKeys().end());
		// then copy the child array as such
		Child.insert(childIt++, oldState.getChild().begin(),
				oldState.getChild().end());
	} else if (oldState.currentState == state48) {
		// decrementing to NodeType16 from NodeType48
		// Now copy from the NodeType48 Key Array here
		ChildArrayType oldChild = oldState.getChild();
		for (uint8_t key : oldState.getKeys()) {
			if (key) {
				Key.insert(keyIt++, key);
				Child.insert(childIt++, oldChild[key - 1]);
			}
		}
	}
}

KeyArrayType& NodeState16::getKeys() const {
	return Key;
}

ChildArrayType& NodeState16::getChild() const {
	return Child;
}

NodeState48::NodeState48(const NodeState& oldState) :
		NodeState(state48), Key(NodeType48KeySize, 0), Child(NodeSize48,
				nullptr) {
	KeyIterator keyIt = Key.begin();
	ChildIterator childIt = Child.begin();
	int pos = 0;
	// incrementing from NodeType 16 to NodeType48
	if (oldState.currentState == state16) {
		for (uint8_t key : oldState.getKeys()) {
			Key[key] = pos++;
		}
		Child.insert(childIt++, oldState.getChild().begin(),
				oldState.getChild().end());
	} else if (oldState.currentState == state256) { // decrementing from NodeType256 to NodeType48
		for (ConstructNode_ptr child : oldState.getChild()) {
			if (child) {
				Child[pos] = child;
				Key[pos] = pos;
				pos++;
			}
		}
	}
}

KeyArrayType& NodeState48::getKeys() const {
	return Key;
}

ChildArrayType& NodeState48::getChild() const {
	return Child;
}

NodeState256::NodeState256(const NodeState& oldState) :
		NodeState(state256), Child(NodeSize256, nullptr) {
	// incrementing from NodeType48 to NodeType256
	ChildArrayType oldChild = oldState.getChild();
	for (uint8_t key : oldState.getKeys())
		if (key)
			Child[key] = oldChild[key - 1];
}

KeyArrayType& NodeState256::getKeys() const {
	return nullptr;
}

ChildArrayType& NodeState256::getChild() const {
	return Child;
}
