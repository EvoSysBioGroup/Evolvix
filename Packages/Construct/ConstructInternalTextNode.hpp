/** 
 * ConstructInternalTextNode class encapsulates the data members and member
 * functions needed to support operations on the ConstructInternalTextNode, 
 * which stores the prefix in the Constructs in the Adaptive Radix Trees
 */ 
#ifndef CONSTRUCTINTERNALTEXTNODE_HPP
#define CONSTRUCTINTERNALTEXTNODE_HPP

#include "ConstructInternalNode.hpp"
#include "Construct.hpp"

class ConstructInternalNode;

typedef std::uint8_t Byte;
typedef std::vector<Byte> KeyType;
typedef std::uint32_t KeyLenType;


// This is the tunable partial length of the ConstructInternalTextNode
// used in the chain of text nodes.
const uint32_t PartialTextLen = 128;

// ConstructInternalTextNode structure
class ConstructInternalTextNode {
public:
    std::uint8_t PartialText[PartialTextLen];
    std::unique_ptr<ConstructInternalTextNode> NextTextNode_ptr;
    std::uint32_t PartialLength;

    void AppendTextNode(KeyType* key, size_t size);
    void AppendTextNode(ConstructInternalTextNode* key);
    void CopyToArray(KeyType* keyArray);
    ConstructInternalTextNode();
    uint32_t CountMismatch(KeyType* key, KeyLenType currentKeylen);
    uint8_t GetKey(int prefixMismatch);
    void DeleteNode();
    void UpdateKey(int updateLocation);
};
#endif // CONSTRUCTINTERNALTEXTNODE_HPP
