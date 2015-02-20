/** 
 * CnostructLeafNode encapsulates the data members and member functions 
 * used to perform operations on the leaf nodes of the Constructs implemented 
 * using the Adaptive Radix Trees. 
 */

// include Construct Internal Node
#include "ConstructLeafNode.hpp"

ConstructLeafNode::ConstructLeafNode(uintptr_t value, ConstructInternalNode* prev_ptr,
				  uint8_t key[], uint32_t keylen)
{
	ConstructValue = value;
	PrevConstructNode_ptr = prev_ptr;
	KeyLength = keylen;
	ConstructKey = new uint8_t[keylen];
	memcpy(ConstructKey, key, keylen * sizeof(uint8_t));
}

/**
 * Checks if a leaf matches
 * @return true on success.
 */
bool ConstructLeafNode::_leafMatches(uint8_t key[], uint32_t keyLen, uint32_t depth) {

	bool matches = true;
	ELOG(DEBUG) << "KeyLength: " << KeyLength << " keyLen: " << keyLen <<
			" depth: " << depth <<  "\n";
	// TODO: Can add the keylen check, if that member is added in the structure
	if (KeyLength != keyLen)
		matches = false;
	ELOG(DEBUG) << "Key: " << ConstructKey << " current: " << key+depth << " \n";
	// Compare the keys starting at the depth
	if ( memcmp(ConstructKey, key+depth, keyLen-depth) != 0 )
		matches = false;
	return matches;
}

/**
 * Checks for the longest common prefix bytes between
 * two ConstructKeys
 * @ returns the number of common prefix bytes
 */
uint32_t ConstructLeafNode::_longestCommonPrefix(ConstructLeafNode* newLeaf, int depth) {
	// since the leaves contains only the "shortened" Constructkeys
	// minimum of the key lengths constitutes the bytes to compare
	int maxCmp = std::min(this->KeyLength-depth,
					 newLeaf->KeyLength);
	uint32_t idx = 0;
	for (idx=0; idx < maxCmp; idx++) {
		ELOG(DEBUG) << "idx : " << idx << " depth: "
				<< depth << " current->key: " << this->ConstructKey[idx] << " new->key: "
				<< newLeaf->ConstructKey[depth+idx] << "\n";
		if (this->ConstructKey[idx] != newLeaf->ConstructKey[depth+idx]) {
			ELOG(DEBUG) << "mismatch idx: " << idx << "\n";
			return idx;
		}
	}
	return idx;
}

/**
 * This method updates the leaf by stripping the common prefix 
 * from the ConstructKey stored in the leaf
 */ 
void ConstructLeafNode::Update(int prefix_mismatch){
    uint8_t* newConstructKey =  new uint8_t[this->KeyLength-prefix_mismatch];
	memcpy(newConstructKey, this->ConstructKey + prefix_mismatch+1,
		  this->KeyLength-prefix_mismatch);
	delete ConstructKey;
	ConstructKey = newConstructKey;
    return;
}


