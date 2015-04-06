/*
 * Node.hpp
 *
 *  Created on: Apr 13, 2015
 *      Author: dineshr
 */

#ifndef NODE_HPP
#define NODE_HPP

#include <cstdint>
#include <cstdio>
#include <memory>
#include <algorithm>
#include <iostream>

typedef std::uint8_t KeyType;
typedef std::uint32_t KeyLenType;
typedef std::uint32_t PrefixLenType;

enum NodeType {InternalNode, LeafNode};

class Node {
public:
	Node(NodeType type);
	virtual ~Node();
	// Operations in InternalNode
	virtual void Insert(KeyType key, Node* child);
	virtual void Remove(KeyType key);
	virtual Node* GetChild(KeyType key);
	virtual PrefixLenType GetPrefixLength();
	virtual Node* SplitPrefix(KeyType* key, KeyLenType currentkeylen, size_t commonPrefix);
	virtual size_t GetChildrenCount();
	// Operations in LeafNode
	virtual void UpdateLeaf(size_t CommonPrefix);
	virtual void UpdateLeaf(Node* prev_ptr);
	virtual Node* UpgradeToNode(Node* newLeaf_ptr);
	virtual uintptr_t UpdateValue(uintptr_t newValue);
	virtual bool Matches(KeyType* key, KeyLenType currentkeyLen) = 0;
	// Common APIs for both InternalNode and LeafNode
	virtual Node* GetPreviousInternalNode();
	virtual size_t FindCommonPrefix(KeyType* key, KeyLenType currentKeylen);
	bool IsLeaf();


protected:
	NodeType Type;
};



//#include "ConstructInternalNode.hpp"
//#include "ConstructLeafNode.hpp"
#endif /* NODE_HPP */
