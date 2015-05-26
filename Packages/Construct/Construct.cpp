/**
 * Construct class encapsulates the data structure needed for the Evolvix Memory
 * Manager. Construct class defines methods required for the different operations
 * that can be performed on the the data structure. 
 */

#include "Construct.hpp"

//TODO generally put newlines before commands
//TODO get rid of redundant comments and try to write self-documenting code

//TODO use member initialization syntax
Construct::Construct() {
	BitMap = 0;
	NumberOfKeys = 0;
	NumberOfValues = 0;
	// Construct Truth Function ID
	ConstructTruthFunction = 0;
	// Number of ConstructInternalNodes
	NumberOfConstructInternalNode = 0;
	// Number of ConstructInternalTextNode
	NumberOfConstructInternalTextNode = 0;
	// Number of ConstructLeafNode1
	NumberOfConstructLeafNode1 = 0;
	// Number of ConstructLeafNode2
	NumberOfConstructLeafNode2 = 0;
	// Number of ConstructLeafNode4
	NumberOfConstructLeafNode4 = 0;
	// Number of ConstructLeafNode8
	NumberOfConstructLeafNode8 = 0;
	//Initializing RootNode with nullptr
	RootNode = new ConstructLeafNode();
	firstElement = nullptr;
	lastElement = nullptr;
}

Construct::~Construct() {}

void Construct::Insert(KeyType key[], KeyLenType keyLength,uintptr_t value) {
	ELOG(INFO) << "--------------------------------------------------------------\n";
	size_t depth = 0;
	RootNode = RootNode->Put(key, keyLength, value, depth);

}

/**
 * Searches for a value in the ART tree
 * @arg t The tree
 * @arg key The key
 * @arg key_len The length of the key
 * @return nullptr if the item was not found, otherwise
 * the value pointer is returned.
 */


uintptr_t Construct::Search(KeyType key[], KeyLenType keyLen) {
	ELOG(INFO) << "--------------------------------------------------------------\n";
    ELOG(INFO) << "Calling search for the key: " << key << " keylen: " << keyLen  <<"\n";
    ELOG(DEBUG) << "RootNode = " << this->RootNode << "\n";
    size_t depth = 0;
    return this->RootNode->Get(key, keyLen, depth);
}

Node* Construct::_delete(Node** node_ptr, KeyType key[], KeyLenType keyLength, size_t depth) {

	RootNode = RootNode->Erase(key, keyLength,  depth);
	return (uintptr_t)nullptr;

	// if the node is null, search terminated. This is the case for empty tree or no key matching
	if (!(*node_ptr)) {
		std::cout << "[delete] the node is null \n";
		return NULL;
	}
	// if its a leaf node
	if ((*node_ptr)->IsLeaf()) {
		std::cout << "[delete] the node is a leaf \n";
		if((*node_ptr)->Matches(&key[depth], keyLength-depth)) {
			// the leaf is matched
			*node_ptr = nullptr;
			return *node_ptr;
		}
		return nullptr;
	}

	// Bail if the prefix does not match
	if ((*node_ptr)->GetPrefixLength()) {
		std::cout << "[delete] the node has a prefix \n";
		int prefixLen = (*node_ptr)->FindCommonPrefix(&key[depth], keyLength-depth);
		if (prefixLen != (*node_ptr)->GetPrefixLength()) {
			return nullptr;
		}
		depth += (*node_ptr)->GetPrefixLength();
	}

	// Find Child Node
	Node** child = (*node_ptr)->GetChild(key[depth]);
	if (!child) {
		std::cout << "[delete] the child is null \n";
		return nullptr;
	}
	if ((*child)->IsLeaf()) {
		depth += 1;
		Node* temp = *node_ptr;
		if ((*child)->Matches(&key[depth], keyLength-depth)) {
			std::cout << "[delete] the child is a leaf \n";
			*node_ptr = (*node_ptr)->Delete(key[depth-1]);
			if (temp != *node_ptr)
				(*node_ptr)->GetPreviousInternalNode()->UpdateChildIndex();
			std::cout << "[delete] after update \n";
			return (*child);
		}
		return nullptr;
	} else {
		std::cout << "[delete] the child is a internal node \n";
		return this->_delete(child, key, keyLength, depth+1);
	}
}

void Construct::Delete(KeyType key[], KeyLenType keyLen) {
	this->_delete(&RootNode, key, keyLen, 0);
}

/**
 * This API gets the first element in the Construct.
 */

Node* Construct::GetFirstElement(){
	return  RootNode->GetFirstElement();
}

Node* Construct::GetLastElement() {
	return RootNode->GetLastElement();
}

