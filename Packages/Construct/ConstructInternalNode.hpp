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
#include "ConstructInternalTextNode.hpp"

class NodeState;
class ConstructInternalTextNode;

typedef std::uint8_t KeyType;
typedef std::shared_ptr<NodeState> NodeState_ptr;
typedef std::shared_ptr<ConstructInternalTextNode> TextNode_ptr;

class ConstructInternalNode {
public:
	ConstructInternalNode(ConstructInternalNode* prevConstructNode_ptr);
	virtual ~ConstructInternalNode();
	void Insert(KeyType key, ConstructInternalNode* child);
	ConstructInternalNode* Search(KeyType key);
	size_t GetNumberofChildren();
	// length of the compressed path (ConstructInternalTextNode)
    uint32_t PrefixLength;
	// compressed path (ContructInternalTextNode)
    TextNode_ptr Prefix_ptr;
    // Back pointer to trace back
    ConstructInternalNode* PrevConstructNode_ptr;


private:
	NodeState_ptr State_ptr;

};

#endif /* CONSTRUCTINTERNALNODE_HPP_ */
