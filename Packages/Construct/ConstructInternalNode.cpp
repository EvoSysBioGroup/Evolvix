/*
 * ConstructInternalNode.cpp
 *
 *  Created on: Mar 4, 2015
 *      Author: dinesh
 */

#include "ConstructInternalNode.hpp"

ConstructInternalNode::ConstructInternalNode(
		ConstructInternalNode* prevConstructNode_ptr) :
	State_ptr(std::make_shared<NodeState4>()),
	PrevConstructNode_ptr (prevConstructNode_ptr)
   {}

ConstructInternalNode::~ConstructInternalNode() {
}

void ConstructInternalNode::Insert(KeyType key, ConstructInternalNode* child) {

	NodeState* newStatePtr = State_ptr->Insert(key, child);
	std::shared_ptr<NodeState> newState_ptr(newStatePtr);
	State_ptr = newState_ptr;
}

std::shared_ptr<ConstructInternalNode> ConstructInternalNode::Search(KeyType key) {
	return State_ptr->Search(key);
}
