/*
 * ConstructInternalNode.hpp
 *
 *  Created on: Mar 4, 2015
 *      Author: dinesh
 */

#ifndef CONSTRUCTINTERNALNODE_HPP_
#define CONSTRUCTINTERNALNODE_HPP_

#include <iostream>
#include <cstdint>
#include <memory>
#include "NodeState.hpp"
class NodeState;

typedef std::uint8_t KeyType;
typedef std::uint32_t KeyLenType;
//typedef std::shared_ptr<ConstructInternalNode> ChildType;
typedef std::shared_ptr<NodeState> NodeState_ptr;

class ConstructInternalNode {
public:
	ConstructInternalNode();
	virtual ~ConstructInternalNode();
	void Insert(KeyType key, KeyLenType KeyLen,
			ConstructInternalNode* child);

private:
	NodeState_ptr State_ptr;
};

#endif /* CONSTRUCTINTERNALNODE_HPP_ */
