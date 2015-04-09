/** 
 * ConstructInternalTextNode class encapsulates the data members and member
 * functions needed to support operations on the ConstructInternalTextNode, 
 * which stores the prefix in the Constructs in the Adaptive Radix Trees
 */ 
#ifndef CONSTRUCTINTERNALTEXTNODE_HPP
#define CONSTRUCTINTERNALTEXTNODE_HPP
#include "Construct.hpp"
#include "ConstructInternalNode.hpp"

class ConstructInternalNode;

// This is the tunable partial length of the ConstructInternalTextNode
// used in the chain of text nodes.
const uint32_t PartialTextLen = 128;

// ConstructInternalTextNode structure
class ConstructInternalTextNode {
public:
    uint8_t PartialText[PartialTextLen];
    ConstructInternalTextNode* NextTextNode_ptr;
    uint32_t PartialLength;

    void AddTextNode(uint8_t key[], int32_t size);   
    ConstructInternalTextNode();
    uint32_t CountMismatch(uint8_t key[], uint32_t keyLen, uint32_t depth);
    uint8_t GetKey(int prefixMismatch);
    void DeleteNode();
    void UpdateKey(int updateLocation);
};
#endif // CONSTRUCTINTERNALTEXTNODE_HPP
