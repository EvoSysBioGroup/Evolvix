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
	/*if (State_ptr.get() != newStatePtr) {
		std::cout <<  "changing the node state \n";
		State_ptr = newStatePtr;
	}
	*/
}

Node** ConstructInternalNode::GetChild(KeyType key) {
	return State_ptr->Search(key);
}

Node* ConstructInternalNode::Delete(KeyType key) {
	State_ptr = State_ptr->Delete(key);
	if (State_ptr->DeleteNode) {
		std::cout << "the node has only one child \n";
		// The node has only one child in it, make it as a leaf
		KeyValuePair pair = State_ptr->GetFirstKeyValuePair();
		Node* child = *(pair.second);
		if (!(child->IsLeaf())) {
			// if the single child in the node is not a leaf
			ConstructInternalNode* intNode = (ConstructInternalNode*)child;
			// modify the prefix of this node by adding the key and child's prefix to this node
			if (!Prefix_ptr) {
				this->Prefix_ptr = std::unique_ptr<ConstructInternalTextNode>(new ConstructInternalTextNode());
			}
			// add to text node
			this->Prefix_ptr->AppendTextNode(&pair.first, 1);
			this->Prefix_ptr->AppendTextNode(intNode->Prefix_ptr.get());
			// remove the links of the child's previous and return the child so that node_ptr is modified
			intNode->PrevNode_ptr = this->PrevNode_ptr;
			// move the prefix ptr to the child prefix_ptr
			intNode->Prefix_ptr = std::move(this->Prefix_ptr);
			//update Child node's prefix length
			intNode->PrefixLength += this->PrefixLength + 1;
			// update the parent index in the previous pointer
		}
		else {
			// if the single child is a leaf node
			std::cout << "if the single child is leaf \n";
			ConstructLeafNode* leaf = (ConstructLeafNode*)child;
			// call change to leaf API (pass the prefix of this node and key )
			leaf->AppendKeyToFront(&pair.first, 1);
			leaf->AppendKeyToFront(this->Prefix_ptr.get(), this->PrefixLength);
			// remove the link of child previous and next of parent node
			leaf->UpdateLeaf(this->PrevNode_ptr);
		}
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
		//temp = std::unique_ptr<Node>((node_ptr)->SplitPrefix(&key[depth],keyLength-depth,prefixDiff));
		//Node_ptr Leaf_ptr= std::unique_ptr<ConstructLeafNode>(new ConstructLeafNode(key, keyLength, value, node_ptr));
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
		/*
		try {
			myIterator = this->GetChild(key[depth]);
			*myIterator = myIterator->put(...);
		} catch(no key exception) {
			//log message
		}

		/*overloaded assignment operator in class of child type
		const Node& operator=(const Node& other) {
			if(this == &other) {
				//do not do anything
			} else {
				this->x = other.x;
				//assign everything
			}
		}
	*/
		ELOG(DEBUG) << "returned after FindChild Child: " << child << "\n";
		if (child) {
			//ELOG(DEBUG) << " depth: " << depth << "\n" ;
			//if(!(*child)->IsLeaf())
			//	ELOG(DEBUG) << " childrenCount " << (*child)->GetChildrenCount() << " \n" ;
			*child = (*child)->Put(key, Keylength,value, depth+1);
			return this;
			// way to pass depth
		}
		else
			ELOG(DEBUG) << "Find child returned nullptr \n";

		// No child, node goes within us
		//Node_ptr leaf = std::unique_ptr<ConstructLeafNode>(new ConstructLeafNode(key, keyLength, value, node_ptr));
		auto leaf = new ConstructLeafNode(key, Keylength, value, this);
		this->Insert(key[depth], leaf);
		leaf->UpdateLeaf(depth);
		return this;
}


