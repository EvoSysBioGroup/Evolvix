/*
 * InsertBehavior.cpp
 *
 *  Created on: Feb 26, 2015
 *      Author: dinesh
 */

#include "InsertBehavior.hpp"

InsertBehavior::InsertBehavior(ConstructNode_dptr nodeRef_ptr) {
	// TODO Auto-generated constructor stub
	currentSize = DefaultNodeSize;
	auto node_ptr = ConstructNode_ptr(currentSize);
	nodeRef_ptr = std::make_shared<ConstructNode_ptr>(node_ptr);
}

InsertBehavior::~InsertBehavior() {
	// TODO Auto-generated destructor stub
}

uint8_t InsertBehavior::getNextSize(uint8_t currentSize) {
	switch (currentSize) {
	case NodeType4:
		return NodeType16;
	case NodeType16:
		return NodeType48;
	case NodeType48:
		return NodeType256;
	case NodeType256:
		return NodeTypeError;
	default:
		return NodeTypeError;
	}
}

ConstructNode_ptr getChildArray(uint8_t currentSize,
		ConstructNode_ptr node_ptr) {
	switch (currentSize) {
	case NodeType4:
	case NodeType16:
		return node_ptr + currentSize * sizeof(uint8_t);
	case NodeType48:
		return node_ptr + NodeType48KeySize * sizeof(uint8_t);
	case NodeType256:
		return node_ptr;
	default:
		return nullptr;
	}
}

void InsertNode4::insert(ConstructNode_dptr nodeRef_ptr, uint8_t key,
		ConstructNode_ptr child) {

	int idx;
	void node_status;
	auto node_ptr = *nodeRef_ptr;
	uint8_t* keyArray = dynamic_cast<uint8_t*>(node_ptr.get());
	// manually calculating the base address of the child array
	ConstructNode_ptr childArray = getChildArray(currentSize, node_ptr);

	if (node_ptr->Count < 4) {
		for (idx = 0; idx < node_ptr->Count; idx++) {
			if (key < keyArray[idx])
				break;
		}
		// Shift to make room
		memmove(keyArray + idx + 1, keyArray + idx, node_ptr->Count - idx);
		memmove(childArray + idx + 1, childArray + idx,
				(node_ptr->Count - idx) * sizeof(ConstructInternalNode*));

		// Insert element
		keyArray[idx] = key;
		childArray[idx] = child;
		node_ptr->Count++;
		ELOG(DEBUG) << "Trying to add key " << key << " in the pos: " << idx
				<< " to the node" << "\n";
		// TODO: also increment the NodeType4 tracker in the Construct
		node_status = SAME_NODE;
	} else {
		// move all the keys to new byteArray 16
		currentSize = getNextSize(currentSize);
		auto newNode_ptr = ConstructNode_ptr(currentSize);
		nodeRef_ptr = std::make_shared<ConstructNode_ptr>(newNode_ptr);

		// getting a raw pointer of Key array
		uint8_t* newKeyArray = dynamic_cast<uint8_t*>(newNode_ptr.get());
		// Copy the child pointers and the key map
		ConstructNode_ptr newChildArray = getChildArray(currentSize,
				newNode_ptr);

		memcpy(newChildArray, childArray,
				sizeof(ConstructNode_ptr) * newNode_ptr->Count);
		memcpy(newKeyArray, keyArray, sizeof(uint8_t) * newNode_ptr->Count);

		CopyHeader(newNode_ptr, node_ptr);

		node_status = INCREMENT_NODE;
	}
	return node_status;
}

void InsertNode16::insert(ConstructNode_dptr nodeRef_ptr, std::uint8_t key,
		ConstructNode_ptr child) {

}
