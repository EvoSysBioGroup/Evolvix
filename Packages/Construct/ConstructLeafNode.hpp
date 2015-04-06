/** 
 * CnostructLeafNode encapsulates the data members and member functions 
 * used to perform operations on the leaf nodes of the Constructs implemented 
 * using the Adaptive Radix Trees. 
 */
#ifndef CONSTRUCTLEAFNODE_HPP
#define CONSTRUCTLEAFNODE_HPP
// include Construct Internal Node 
class ConstructInternalNode;
class ConstructInternalTextNode;

#include "Construct.hpp"


class ConstructLeafNode {
public:
	uintptr_t ConstructValue;
	uint32_t KeyLength;
	ConstructInternalNode* PrevConstructNode_ptr;
	uint8_t* ConstructKey;

	ConstructLeafNode(uintptr_t value, ConstructInternalNode* prev_ptr,
					  uint8_t key[], uint32_t keylen);

    inline ConstructInternalNode* SetLeaf(ConstructLeafNode* node_ptr);
    

    inline ConstructLeafNode* GetLeafValue(ConstructInternalNode* node_ptr);
    inline bool IsLeaf(ConstructInternalNode* node_ptr);

    inline ConstructLeafNode* MakeLeaf(uint8_t key[], uint32_t keylen, ConstructInternalNode* prev_ptr,
                                       uintptr_t value);  
    /**
     * Checks if a leaf matches
     * @return true on success.
     */
    bool _leafMatches(uint8_t key[], uint32_t keyLen, uint32_t depth);
	/**
     * Checks for the longest common prefix bytes between
     * two ConstructKeys
     * @ returns the number of common prefix bytes
     */
    uint32_t _longestCommonPrefix(ConstructLeafNode* newLeaf, int depth);
    void Update(int prefix_mismatch);
};
#endif //CONSTRUCTLEAFNODE_HPP
