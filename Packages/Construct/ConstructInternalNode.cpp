/*
 * ConstructInternalNode.cpp
 *
 *  Created on: Mar 4, 2015
 *      Author: dinesh
 */

#include "ConstructInternalNode.hpp"

ConstructInternalNode::ConstructInternalNode(
		Node* prevConstructNode_ptr) :
	State_ptr(new NodeState4()),
	PrevNode_ptr (prevConstructNode_ptr)
   {}

ConstructInternalNode::ConstructInternalNode(ConstructLeafNode* currentleaf_ptr,
						ConstructLeafNode* newLeaf_ptr,
						KeyLenType commonPrefix)
					: State_ptr(new NodeState4()),
					  PrevNode_ptr(currentleaf_ptr->GetPreviousInternalNode()),
					  PrefixLength(commonPrefix){
	if(commonPrefix) {
		// create a new Text Node
		this->Prefix_ptr = std::unique_ptr<ConstructInternalTextNode>(new ConstructInternalTextNode());
		// Add the text node to the node header
		this->Prefix_ptr->AppendTextNode(newLeaf_ptr->GetElementKey(), commonPrefix);
	}
	this->SetParentIndex(currentleaf_ptr->GetParentIndex());
	std::cout << "Adding leaves to node \n";
	this->Insert(currentleaf_ptr->GetElementKey()[commonPrefix], (Node*)currentleaf_ptr);
	this->Insert(newLeaf_ptr->GetElementKey()[commonPrefix], (Node*)newLeaf_ptr);
}


ConstructInternalNode::~ConstructInternalNode() {
}

void ConstructInternalNode::Insert(KeyType key, Node* child) {
	State_ptr = State_ptr->Insert(key, child);
}

Node** ConstructInternalNode::GetChild(KeyType key) {
	return State_ptr->Search(key);
}

Node* ConstructInternalNode::Delete(KeyType key) {
	State_ptr = State_ptr->Delete(key);
	if (State_ptr->DeleteNode) {
		std::cout << "[Erase]the node has only one child \n";
		KeyValuePair pair = State_ptr->GetFirstKeyValuePair();
		Node* child = *(pair.second);
		chid->CompressSingleChildNode(pair.first, *this);
		return child;
	}
	return this;
}

Node* ConstructInternalNode::GetPreviousInternalNode() {
	return PrevNode_ptr;
}

PrefixLenType ConstructInternalNode::GetPrefixLength() {
	return PrefixLength;
}

size_t ConstructInternalNode::FindCommonPrefix(KeyType* key, KeyLenType currentKeylen) {
	// Compare the Current key, which is at a depth d, with the prefix of the current node
	return this->Prefix_ptr->CountMismatch(key, currentKeylen);
}

Node* ConstructInternalNode::SplitPrefix(KeyType* key, KeyLenType currentkeylen, size_t commonPrefix, uintptr_t value) {
	auto newIntNode_ptr = new ConstructInternalNode(this->PrevNode_ptr);
	//ConstructInternalNode* newIntNode_ptr = (ConstructInternalNode*)newNode;
	// setting the parent Index of the child node to this node.
	newIntNode_ptr->SetParentIndex(this->GetParentIndex());
	newIntNode_ptr->PrefixLength = commonPrefix;
	if (commonPrefix) {
		// create a text node for the newly created node
		newIntNode_ptr->Prefix_ptr = std::unique_ptr<ConstructInternalTextNode>(new ConstructInternalTextNode());
		newIntNode_ptr->Prefix_ptr->AppendTextNode(key, commonPrefix);
	}
	// Adjust the Prefix of the old node
	KeyType mismatchKey = this->Prefix_ptr->GetKey(commonPrefix);
	// add the key to new node created and add the old node as its child
	newIntNode_ptr->Insert(mismatchKey, this);
	this->PrefixLength -= (commonPrefix + 1);
	// add the text node for the changed prefix
	this->Prefix_ptr->UpdateKey(commonPrefix);
	this->PrevNode_ptr = newIntNode_ptr;
	newIntNode_ptr->State_ptr->UpdateParentIndex();

	return newIntNode_ptr;
}

size_t ConstructInternalNode::GetChildrenCount() {
	KeyValueSize size =  State_ptr->Size();
	return size.first;
}

Node* ConstructInternalNode::GetFirstElement() {
	if (!this)
		return nullptr;
	Node* child = State_ptr->GetFirstChild();
	std::cout << "checking for leaf node "  << (child)->IsLeaf() << " \n";
 	if ((child)->IsLeaf() == true) {
 		std::cout << "returning\n";
		return child;
	}
	return ((child)->GetFirstElement());

}
Node* ConstructInternalNode::GetLastElement() {
	if (!this)
		return nullptr;
	Node* child = State_ptr->GetLastChild();
	if (child->IsLeaf()) {
		return child;
	}
	return child->GetLastElement();
}

KeyValueSize ConstructInternalNode::GetParentIndex() const{
	return ParentIndex;
}

void ConstructInternalNode::SetParentIndex(KeyValueSize index) {
	ParentIndex = index;
}


Node* ConstructInternalNode::getFirstChild() {
	ChildType child = this->State_ptr->GetFirstChild();
	if (child->IsLeaf())
		return child;
	return child->getFirstChild();
}

Node* ConstructInternalNode::GetNextLeafNode(KeyValueSize parentIndex) {
	// Get Next position in the node
	std::cout << " get next leaf node with index: ( " << parentIndex.first << " , " << parentIndex.second << " ) \n";
	Node* nextLowerNode = State_ptr->GetNextChild(parentIndex);
	std::cout << nextLowerNode << std::endl;
	if (!nextLowerNode) {
		return this->GetPreviousInternalNode()->GetNextLeafNode(this->GetParentIndex());
	}
	if (nextLowerNode->IsLeaf()) {
		return nextLowerNode;
	}
	return nextLowerNode->getFirstChild();
}

Node* ConstructInternalNode::GetPrevLeafNode(KeyValueSize parentIndex) {
	// Get Next position in the node
	std::cout << " get prev leaf node with index: ( " << parentIndex.first << " , " << parentIndex.second << " ) \n";
	Node* prevLowerNode = State_ptr->GetPrevChild(parentIndex);
	std::cout << prevLowerNode << std::endl;
	if (!prevLowerNode) {
		return this->GetPreviousInternalNode()->GetPrevLeafNode(this->GetParentIndex());
	}
	if (prevLowerNode->IsLeaf()) {
		return prevLowerNode;
	}
	return prevLowerNode->getLastChild();
}


Node* ConstructInternalNode::getLastChild() {
	ChildType child = this->State_ptr->GetLastChild();
	if (child->IsLeaf())
		return child;
	return child->getLastChild();
}


void ConstructInternalNode::UpdateChildIndex() {
	this->State_ptr->UpdateParentIndex();
}




Node* ConstructInternalNode::Put(KeyType key[], KeyLenType Keylength, uintptr_t value, size_t depth){

	if (this->GetPrefixLength()) {
		ELOG(DEBUG) << "Internal node has a prefix\n";
		PrefixLenType prefixDiff = this->FindCommonPrefix(&key[depth], Keylength-depth);
		ELOG(DEBUG) << "prefix mismatch index: " << prefixDiff << " prefixLen: "
				<< this->GetPrefixLength() << "\n";
		if (prefixDiff >= this->GetPrefixLength()) {
			depth += this->GetPrefixLength();
			goto RECURSE_SEARCH;
		}
		// Split the commonPrfix and branch based on mismatch position
		// and add the new leaf to the newly created node
		auto newNode_ptr = this->SplitPrefix(&key[depth],Keylength-depth,prefixDiff, value);
		auto Leaf_ptr = new ConstructLeafNode(key, Keylength, value, newNode_ptr);
		Leaf_ptr->UpdateLeaf(depth+prefixDiff);
		newNode_ptr->Insert(key[depth+prefixDiff], Leaf_ptr);
		return newNode_ptr;
	}
	RECURSE_SEARCH:
		// Find a child to recurse to
		ELOG(DEBUG) << "Trying to find a child in the node " << key[depth] << " in a Construct \n";
		Node** child = this->GetChild(key[depth]);
		ELOG(DEBUG) << "returned after FindChild Child: " << child << "\n";
		if (child) {
			*child = (*child)->Put(key, Keylength,value, depth+1);
			return this;
		}
		else
			ELOG(DEBUG) << "Find child returned nullptr \n";

		// No child, node goes within us
		auto leaf = new ConstructLeafNode(key, Keylength, value, this);
		this->Insert(key[depth], leaf);
		leaf->UpdateLeaf(depth);
		return this;
}

uintptr_t ConstructInternalNode::Get(KeyType key[], KeyLenType keyLength,size_t depth) {
	if (this->GetPrefixLength()) {
		size_t prefixLen = this->FindCommonPrefix(&key[depth], keyLength-depth);
		if (prefixLen != this->GetPrefixLength())
			return (uintptr_t)nullptr;
		depth = depth + this->GetPrefixLength();
	}
	// Recursively search
	Node** child = this->GetChild(key[depth]);
	if (child) {
		return (*child)->Get(key, keyLength, depth + 1);
	}
}

Node* ConstructInternalNode::Erase(KeyType key[], KeyLenType keyLength,size_t depth) {
	ELOG(DEBUG) << "[Erase] In internal node\n";

	// Bail if the prefix does not match
	if (this->GetPrefixLength()) {
		ELOG(DEBUG) << "[Erase] the internal node has a prefix \n";
		int prefixLen = this->FindCommonPrefix(&key[depth], keyLength-depth);
		if (prefixLen != this->GetPrefixLength()) {
			return this;
		}
		depth += this->GetPrefixLength();
	}

	// Find Child Node
	Node** child = this->GetChild(key[depth]);
	if (!child) {
		std::cout << "[Erase] Child is NULL, hence return the same node\n";
		return this;
	}
	// if the erase API returns null, then the leaf gets deleted
	Node* node_ptr;
	if ((node_ptr = (*child)->Erase(key, keyLength, depth+1)) == nullptr) {
		return this->Delete(key[depth]);
	} else {
		*child  = node_ptr;
		this->UpdateChildIndex();
		return this;
	}
}

void ConstructInternalNode::CompressSingleChildNode(KeyType& key , Node& node) {
	// modify the prefix of this node by adding the key and child's prefix to this node
	if (!node.GetPrefixNode()) {
		node.SetPrefixNode(new ConstructInternalTextNode());
	}
	node.GetPrefixNode()->AppendToPrefixNode(key, 1);
	node.GetPrefixNode()->AppendToPrefixNode(this->Prefix_ptr.get());
	/*
	if (!node.Prefix_ptr) {
		node.Prefix_ptr = std::unique_ptr<ConstructInternalTextNode>(new ConstructInternalTextNode());
	}
	// add to text node
	node.Prefix_ptr->AppendTextNode(key, 1);
	node.Prefix_ptr->AppendTextNode(this->Prefix_ptr.get());
	*/
	// remove the links of the child's previous and return the child so that node_ptr is modified
	this->PrevNode_ptr = node.GetPreviousInternalNode();
	// move the prefix ptr to the child prefix_ptr
	this->Prefix_ptr = std::move(node.GetPrefixNode());
	//update Child node's prefix length
	this->PrefixLength += node.GetPrefixLength() + 1;
	// update the parent index in the previous pointer
}


void ConstructInternalNode::CopyPrefixToArray(KeyType* key) {
	return this->Prefix_ptr->CopyToArray(key);
}

ConstructInternalTextNode* ConstructInternalNode::GetPrefixNode() {
	return this->Prefix_ptr.get();
}
void ConstructInternalNode::SetPrefixNode(ConstructInternalTextNode* Prefix_in) {
	this->Prefix_ptr = std::move(Prefix_in);
}
