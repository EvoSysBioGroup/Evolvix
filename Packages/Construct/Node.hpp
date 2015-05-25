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

#include "ConstructInternalTextNode.hpp"

typedef std::uint8_t KeyType;
typedef std::uint32_t KeyLenType;
typedef std::uint32_t PrefixLenType;
typedef std::pair<size_t, size_t> KeyValueSize;

class Node {
public:
	Node();
	virtual ~Node();
	// Operations in InternalNode
	virtual Node* Put(KeyType key[], KeyLenType keyLength, uintptr_t value, size_t depth);
	virtual uintptr_t Get(KeyType key[], KeyLenType keyLength,size_t depth);
	virtual Node* Erase(KeyType key[], KeyLenType keyLength, size_t depth);
	virtual void CompressSingleChildNode(KeyType& key , Node& node);
	virtual void CopyPrefixToArray(KeyType* key);

	virtual void SetPrefixNode(ConstructInternalTextNode* Prefix_in);

	virtual ConstructInternalTextNode* GetPrefixNode();

	virtual void Insert(KeyType key, Node* child);
	virtual Node* Delete(KeyType key);
	virtual Node** GetChild(KeyType key);
	virtual PrefixLenType GetPrefixLength();
	virtual Node* SplitPrefix(KeyType* key, KeyLenType currentkeylen, size_t commonPrefix);
	virtual size_t GetChildrenCount();
	virtual Node* GetFirstElement();
	virtual Node* GetLastElement();
	virtual Node* GetNextLeafNode(KeyValueSize index);
	virtual Node* GetPrevLeafNode(KeyValueSize index);
	virtual Node* getFirstChild();
	virtual Node* getLastChild();
	virtual void UpdateChildIndex();
	// Operations in LeafNode
	virtual void UpdateLeaf(size_t CommonPrefix);
	virtual void UpdateLeaf(Node* prev_ptr);
	virtual Node* UpgradeToNode(Node* newLeaf_ptr);
	virtual uintptr_t UpdateValue(uintptr_t newValue);
	virtual bool Matches(KeyType* key, KeyLenType currentkeyLen);
	virtual uintptr_t GetValue();
	virtual void Print();
	// Common APIs for both InternalNode and LeafNode
	virtual Node* GetPreviousInternalNode();
	virtual size_t FindCommonPrefix(KeyType* key, KeyLenType currentKeylen);
	virtual bool IsLeaf();
	virtual KeyValueSize GetParentIndex() const;
	virtual void SetParentIndex(KeyValueSize index);
	virtual Node* GetNextElement();
	virtual Node* GetPreviousElement();
};



//#include "ConstructInternalNode.hpp"
//#include "ConstructLeafNode.hpp"
#endif /* NODE_HPP */
