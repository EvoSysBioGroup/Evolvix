/*
 * ConstructLeafNode.hpp
 *
 *  Created on: Apr 15, 2015
 *      Author: dinesh
 */

#ifndef CONSTRUCTLEAFNODE_HPP
#define CONSTRUCTLEAFNODE_HPP

#include "Node.hpp"
#include "ConstructInternalNode.hpp"
#include "ConstructInternalTextNode.hpp"
#include <string.h>

class ConstructInternalNode;
class ConstructInternalTextNode;

typedef std::uint8_t KeyType;
typedef std::uint32_t KeyLenType;
typedef std::unique_ptr<KeyType> KeyType_ptr;
typedef std::shared_ptr<Node> Node_ptr;

class ConstructLeafNode: public Node {
public:
	ConstructLeafNode();
	ConstructLeafNode(KeyType key[], KeyLenType keyLen, uintptr_t value, Node* prev_ptr);
	virtual ~ConstructLeafNode();
	/**
	 * This API updates the leaf by stripping out the common
	 * characters in the leaf.
	 */
	virtual void UpdateLeaf(size_t CommonPrefix);
	/**
	 * This API updates the leaf previous pointer
	 */
	virtual void UpdateLeaf(Node* prev_ptr);
	/**
	 * This function upgrades the LeafNode to InternalNode.
	 *
	 */
	virtual Node* UpgradeToNode(Node* node);
	/** THis function updates the value in the leaf node
	 *
	 */
	virtual uintptr_t UpdateValue(uintptr_t newValue);

	/**
	 * Checks if a leaf matches
	 * @return true on success.
	 */
	virtual bool Matches(KeyType* key, KeyLenType currentKeyLen);
	/**
	 * Checks for the longest common prefix bytes between
	 * two ConstructKeys
	 * @ returns the number of common prefix bytes
	 */
	virtual size_t FindCommonPrefix(KeyType* key, KeyLenType currentKeylen);
	virtual Node* GetPreviousInternalNode();
	virtual bool IsLeaf();
	virtual uintptr_t GetValue();
	virtual void Print();
	virtual KeyValueSize GetParentIndex() const;
	virtual void SetParentIndex(KeyValueSize index);
	virtual KeyType* GetElementKey() const;
	virtual void AppendKeyToFront(KeyType* key, size_t size);
	virtual void AppendKeyToFront(ConstructInternalTextNode* prefix_ptr, size_t size);

	virtual Node* Put(KeyType key[], KeyLenType keyLength, uintptr_t value, size_t depth) override;
	virtual uintptr_t Get(KeyType key[], KeyLenType keyLength,size_t depth) override;
	virtual Node* Erase(KeyType key[], KeyLenType keyLength,size_t depth) override;
	virtual void CompressSingleChildNode(KeyType& key , Node& node) override;


private:
	// The remaining part of the key stored in the leaf
	KeyType_ptr ConstructKey;
	// Length of the key
	KeyLenType KeyLength;
	// value stored in the Leaf
	uintptr_t ConstructValue;
	// Previous ConstructInternalNode pointer
	Node* PrevNode_ptr;
	// Parent Index
	KeyValueSize ParentIndex;
	// bool IsEmpty
	bool IsEmpty;

	void UpdateLeaf(KeyType key[], KeyLenType keyLen, uintptr_t value, Node* prev_ptr);


};

#endif /* CONSTRUCTLEAFNODE_HPP */
