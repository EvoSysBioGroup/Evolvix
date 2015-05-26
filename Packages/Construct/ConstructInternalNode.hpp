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
	virtual Node* Delete(KeyType key);
	virtual Node** GetChild(KeyType key);
	virtual Node* GetPreviousInternalNode();
	virtual PrefixLenType GetPrefixLength();
	virtual size_t FindCommonPrefix(KeyType* key, KeyLenType currentKeylen);
	virtual Node* SplitPrefix(KeyType* key, KeyLenType currentkeylen, size_t commonPrefix, uintptr_t value);
	virtual size_t GetChildrenCount();
	virtual Node* GetFirstElement();
	virtual Node* GetLastElement();
	virtual KeyValueSize GetParentIndex() const;
	virtual void SetParentIndex(KeyValueSize index);
	Node* GetNextLeafNode(KeyValueSize parentIndex);
	Node* GetPrevLeafNode(KeyValueSize parentIndex);
	virtual Node* getFirstChild();
	virtual Node* getLastChild();
	virtual void UpdateChildIndex();

	virtual Node* Put(KeyType key[], KeyLenType keyLength, uintptr_t value, size_t depth) override;
	virtual uintptr_t Get(KeyType key[], KeyLenType keyLength,size_t depth) override;
	virtual Node* Erase(KeyType key[], KeyLenType keyLength,size_t depth) override;
	virtual void CompressSingleChildNode(KeyType& key , Node& node) override;
	virtual void CopyPrefixToArray(KeyType* key) override;
	virtual void SetPrefixNode (ConstructInternalTextNode* Prefix_in) override;
	virtual ConstructInternalTextNode* GetPrefixNode() override;


private:
	NodeState* State_ptr;
	PrefixLenType PrefixLength;
	TextNode_ptr Prefix_ptr;
	Node* PrevNode_ptr;
	KeyValueSize ParentIndex;

};

#endif /* CONSTRUCTINTERNALNODE_HPP*/
