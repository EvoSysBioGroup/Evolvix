/*
 * NodeState.cpp
 *
 *  Created on: Mar 3, 2015
 *      Author: dinesh
 */

#include "NodeState.hpp"

NodeState::NodeState() {}

NodeState::~NodeState() {}

KeyValueSize NodeState::Size(uint8_t startPos) const {
	return std::make_pair(startPos,startPos);
}

void NodeState::Insert(KeyType key, KeyLenType keyLen, ChildType child) {
	int pos = 0;
	KeyValuePair pair;
	auto it = this->begin();
	for( ; it != this->end(); it++ ) {
		pair = *it;
		if (key < pair.first)
			break;
	}
	auto inPair = std::make_pair(key, child);
	it.Insert(inPair);
}


/* This Constructor is called when the ConstructInternalNode is
 *  first initialized.
 */
NodeState4::NodeState4() :
		Keys(Max_Size), Children(Max_Size), length(0){}

NodeState4::~NodeState4() {}

KeyArrayType& NodeState4::GetKeys() {
	return Keys;
}

ChildArrayType& NodeState4::GetChild() {
	return Children;
}

KeyValueSize NodeState4::Size() const{
	return std::make_pair(length, length);
}

void NodeState4::IncrementSize() {
	length++;
}

void NodeState4::Insert(KeyType key, KeyLenType keyLen, ChildType child) {
	NodeState::Insert(key, keyLen, child);
}
