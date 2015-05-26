/*
 * ConstructLeafNode.cpp
 *
 *  Created on: Apr 15, 2015
 *      Author: dinesh
 */

#include "ConstructLeafNode.hpp"

ConstructLeafNode::ConstructLeafNode(): IsEmpty(true) {}

ConstructLeafNode::ConstructLeafNode(KeyType key[], KeyLenType keyLen, uintptr_t value, Node* prev_ptr)
    : ConstructValue (value),
	  PrevNode_ptr (prev_ptr),
	  KeyLength (keyLen),
	  IsEmpty(false),
	  ConstructKey(new KeyType[keyLen]) {
	  memcpy(ConstructKey.get(), key, keyLen * sizeof(KeyType));
}


ConstructLeafNode::~ConstructLeafNode() {}
/**
 * This API updates the leaf by stripping out the common
 * characters in the leaf.
 */
void ConstructLeafNode::UpdateLeaf(size_t CommonPrefixLength) {
	this->KeyLength -= CommonPrefixLength + 1;
	KeyType_ptr newConstructKey(new KeyType[this->KeyLength]);
	memcpy(newConstructKey.get(), this->ConstructKey.get() + CommonPrefixLength+1,
		  this->KeyLength);
	this->ConstructKey = std::move(newConstructKey);
    return;
}
/**
 * This function upgrades the LeafNode to InternalNode.
 *
 */
Node* ConstructLeafNode::UpgradeToNode(Node* node) {
	ConstructLeafNode* newLeaf = (ConstructLeafNode*) node;
	KeyLenType commonPrefix = this->FindCommonPrefix(newLeaf->ConstructKey.get(), newLeaf->KeyLength);
	// Create a new Internal Node from LeafNode
	ELOG(INFO) << "Common Prefix Length: " << commonPrefix << "\n";
	auto newNode = new ConstructInternalNode(this, newLeaf, commonPrefix);
	ELOG(DEBUG) << "after new node creation\n";
	// update the leaves based on common prefix
	this->UpdateLeaf(commonPrefix);
	newLeaf->UpdateLeaf(commonPrefix);
	this->UpdateLeaf(newNode);
	newLeaf->UpdateLeaf(newNode);
	// return the new node
	return newNode;
}
/** THis function updates the value in the leaf node
 *
 */
uintptr_t ConstructLeafNode::UpdateValue(uintptr_t newValue) {
	uintptr_t oldVal = this->ConstructValue;
	this->ConstructValue = newValue;
	return oldVal;
}

/**
 * Checks if a leaf's key matches with the current key from the depth
 * @return true on success.
 */
bool ConstructLeafNode::Matches(KeyType* key, KeyLenType currentKeylen) {
	ELOG(DEBUG) << "in matches \n";
	ELOG(DEBUG) << "key: " << ConstructKey.get() << " KeyLength: " << KeyLength <<
				" keyLen: " << currentKeylen << "\n";
	if (KeyLength != currentKeylen)
		return false;
	if ( memcmp(ConstructKey.get(), key, currentKeylen) != 0 )
			return false;
	return true;
}

/**
 * Checks for the longest common prefix bytes between
 * stwo ConstructKeys
 * @ returns the number of common prefix bytes
 */
size_t ConstructLeafNode::FindCommonPrefix(KeyType* key, KeyLenType currentKeylen) {
	bool match = true;
	ELOG(DEBUG) << "SearchedKey: " << key << " Leafkey: " << ConstructKey.get()
			<< " KeyLength: " << KeyLength <<
			" keyLen: " << currentKeylen <<  "\n";
	int maxCmp = std::min(this->KeyLength,
						  currentKeylen);
	int idx = 0;
	bool flag = false;
	for (idx=0; idx < maxCmp; idx++) {
		ELOG(DEBUG) << "idx : " << idx <<
				" current->key: " << this->ConstructKey.get()[idx] << " new->key: "
				<< key[idx] << "\n";
		if (this->ConstructKey.get()[idx] != key[idx]) {
			ELOG(DEBUG) << "mismatch idx: " << idx << "\n";
			break;
		}
	}
	return idx;
}


Node* ConstructLeafNode::GetPreviousInternalNode() {
	return PrevNode_ptr;
}

void ConstructLeafNode::UpdateLeaf(Node* Prev_ptr) {
	this->PrevNode_ptr = Prev_ptr;
}
bool ConstructLeafNode::IsLeaf() {
	return true;
}

uintptr_t ConstructLeafNode::GetValue() {
	return this->ConstructValue;
}

void ConstructLeafNode::Print() {
	std::cout << "key: " << this->ConstructKey.get() << "\n" ;
}

KeyType* ConstructLeafNode::GetElementKey() const {
	return ConstructKey.get();
}

KeyValueSize ConstructLeafNode::GetParentIndex() const {
	return ParentIndex;
}

void ConstructLeafNode::SetParentIndex(KeyValueSize index) {
	ParentIndex = index;
}

void ConstructLeafNode::AppendKeyToFront(KeyType* key, size_t size) {
	KeyType_ptr newConstructKey(new KeyType[this->KeyLength + size]);
	memcpy(newConstructKey.get(), key, size);
	memcpy(newConstructKey.get() + size, this->ConstructKey.get(), this->KeyLength);
	this->ConstructKey = std::move(newConstructKey);
	this->KeyLength += size;
}

void ConstructLeafNode::AppendKeyToFront(Node* node, size_t size) {
	KeyType_ptr newConstructKey(new KeyType[this->KeyLength + size]);
	node->CopyPrefixToArray(newConstructKey.get());
	memcpy(&newConstructKey.get()[size], this->ConstructKey.get(), this->KeyLength);
	this->ConstructKey = std::move(newConstructKey);
	this->KeyLength += size;
}

void ConstructLeafNode::UpdateLeaf(KeyType key[], KeyLenType keyLen, uintptr_t value, Node* prev_ptr) {
	  ConstructKey = std::unique_ptr<KeyType>(new KeyType[keyLen]);
	  memcpy(ConstructKey.get(), key, keyLen * sizeof(KeyType));
	  ConstructValue  = value;
	  PrevNode_ptr  = prev_ptr;
	  KeyLength = keyLen ;
	  IsEmpty = false;
}

Node* ConstructLeafNode::Put(KeyType key[], KeyLenType Keylength, uintptr_t value, size_t depth) {
	ELOG(DEBUG) << "in leaf node\n";
	if (this->IsEmpty) {
		ELOG(DEBUG) << "If the Construct is empty\n";
		this->UpdateLeaf(key, Keylength, value, nullptr);
		return this;
	} else {
		//ConstructLeafNode* leaf = (ConstructLeafNode*)node_ptr.get();
		// check if we are updating an existing value in the leafNode
		if (this->Matches(&key[depth], Keylength-depth)) {
			// update value in the leaf node
			this->UpdateValue(value);
			return this;
		}
		// New value, we must split the leaf into a Nodetype4
		// TODO: create a new leaf with stale previous pointer. this previous pointer can be updated
		// only after creating a new node out of it.
		//auto newLeaf_ptr= std::unique_ptr<ConstructLeafNode>();
		auto newLeaf_ptr = new ConstructLeafNode(&key[depth], Keylength-depth, value, nullptr);
		//temp= std::unique_ptr<Node>((node_ptr)->UpgradeToNode(newLeaf_ptr.get()));
		return this->UpgradeToNode(newLeaf_ptr);
	}
}

uintptr_t ConstructLeafNode::Get(KeyType key[], KeyLenType keyLength,size_t depth) {
	 if (this->Matches(&key[depth], keyLength-depth)) {
		 ELOG(DEBUG) << " Leaf key matches \n";
	     return this->GetValue();
	 }
	 return (uintptr_t)nullptr;
}

Node* ConstructLeafNode::Erase(KeyType key[], KeyLenType keyLength,size_t depth) {
	ELOG(DEBUG) << "[Erase] In leaf node\n";
	if (this->IsEmpty) {
		ELOG(DEBUG) << "Construct is Empty, nothing to delete\n";
		// maybe raise an exception ??
		return this;
	} else {
		if(this->Matches(&key[depth], keyLength-depth)) {
			ELOG(DEBUG) << "[Erase] Leaf matches with the key, hence deleting the leaf node\n";
			return nullptr;
		}else {
			// since the leaf doesn't match, just return the same leaf or raise
			// an exception and catch it in the higher level
			ELOG(DEBUG) << "[Erase] Leaf doesn't match with the key, hence returning nullptr\n";
			return this;
		}
	}
}

void ConstructLeafNode::CompressSingleChildNode(KeyType* key , Node* node) {
	std::cout << "if the single child is leaf \n";
	// call change to leaf API (pass the prefix of this node and key )
	this->AppendKeyToFront(key, 1);
	this->AppendKeyToFront(node, node->GetPrefixLength());
	// remove the link of child previous and next of parent node
	this->UpdateLeaf(node->GetPreviousInternalNode());
}



