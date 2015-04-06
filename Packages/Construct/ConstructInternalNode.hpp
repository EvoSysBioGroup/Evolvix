/*
 * ConstructInternalNode.hpp
 *
 *  Created on: Mar 4, 2015
 *      Author: dinesh
 */

#ifndef CONSTRUCTINTERNALNODE_HPP
#define CONSTRUCTINTERNALNODE_HPP

#include "Node.hpp"
#include <iostream>
#include <cstdint>
#include <memory>
#include "NodeState.hpp"
#include "ConstructLeafNode.hpp"
#include "ConstructInternalTextNode.hpp"

class ConstructInternalTextNode;
class ConstructLeafNode;

typedef std::uint8_t KeyType;
typedef std::uint32_t KeyLenType;
typedef std::unique_ptr<NodeState> NodeState_ptr;
typedef std::unique_ptr<ConstructInternalTextNode> TextNode_ptr;
typedef std::uint32_t PrefixLenType;

class ConstructInternalNode : public Node {
public:
	ConstructInternalNode(Node* prevConstructNode_ptr);
	ConstructInternalNode(ConstructLeafNode* currentleaf_ptr, ConstructLeafNode* newLeaf_ptr, KeyLenType commonPrefix);
	virtual ~ConstructInternalNode();
	virtual void Insert(KeyType key, Node* child);
	virtual void Remove(KeyType key);
	virtual Node* GetChild(KeyType key);
	virtual Node* GetPreviousInternalNode();
	virtual PrefixLenType GetPrefixLength();
	virtual size_t FindCommonPrefix(KeyType* key, KeyLenType currentKeylen);
	virtual Node* SplitPrefix(KeyType* key, KeyLenType currentkeylen, size_t commonPrefix);
	virtual size_t GetChildrenCount();
	virtual bool Matches(KeyType* key, KeyLenType currentkeyLen) {}
protected:
	PrefixLenType PrefixLength;
	TextNode_ptr Prefix_ptr;
	Node* PrevNode_ptr;

private:
	NodeState_ptr State_ptr;

};

#endif /* CONSTRUCTINTERNALNODE_HPP*/
