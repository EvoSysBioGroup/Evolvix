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

void Construct::Insert(KeyType key,uintptr_t value) {
	ELOG(INFO) << "--------------------------------------------------------------\n";
	size_t depth = 0;
	RootNode = RootNode->Put(key, key.length(), value, depth);

}

/**
 * Searches for a value in the ART tree
 * @arg t The tree
 * @arg key The key
 * @arg key_len The length of the key
 * @return nullptr if the item was not found, otherwise
 * the value pointer is returned.
 */


uintptr_t Construct::Search(KeyType key) {
	ELOG(INFO) << "--------------------------------------------------------------\n";
    ELOG(INFO) << "Calling search for the key: " << key << " keylen: " << keyLen  <<"\n";
    ELOG(DEBUG) << "RootNode = " << this->RootNode << "\n";
    size_t depth = 0;
    return this->RootNode->Get(key, key.length(), depth);
}

void Construct::Delete(KeyType key) {
	size_t depth = 0;
	RootNode = RootNode->Erase(key, key.length(),  depth);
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

