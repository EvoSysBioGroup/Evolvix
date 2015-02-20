/**
 * ConstructInternalNode class encapsulates the internal node data members 
 * and functions needed by the Construct class and the different operations
 * on theses internal nodes such as insert. search, delete and iteration
 * that can be performed on the internal nodes. 
 */
#ifndef CONSTRUCTINTERNALNODE_HPP
#define CONSTRUCTINTERNALNODE_HPP

#include "Construct.hpp"
class ConstructInternalTextNode;

static const uint8_t emptyMarker = 48; 

class ConstructInternalNode {
public:
	// length of the compressed path (ConstructInternalTextNode)
    uint32_t PrefixLength;
    // number of non-null children, max 256 children per node 
    uint8_t Count;
    // node type
    uint8_t Type;
    // compressed path (ContructInternalTextNode)
    ConstructInternalTextNode* Prefix_ptr;
    // Back pointer to trace back
    ConstructInternalNode* PrevConstructNode_ptr;

    ConstructInternalNode(int8_t type);
    virtual ~ConstructInternalNode();
    ConstructInternalNode(int8_t type, ConstructInternalNode* prev);
    ConstructInternalNode** FindChild(uint8_t c);
    ConstructInternalNode** FindChild(uint8_t c, int debug);

    void AddChild(ConstructInternalNode** nodeRef_ptr, uint8_t c, ConstructInternalNode* child);
};	

class ConstructInternalNode4 : public ConstructInternalNode {
public:
	uint8_t Key[4];
    ConstructInternalNode *Child[4];

    ConstructInternalNode4(ConstructInternalNode* prev);
    void AddChild(ConstructInternalNode** nodeRef_ptr, uint8_t key, ConstructInternalNode* child);
    void printChildren();

};  

class ConstructInternalNode16 : public ConstructInternalNode {
public:
	uint8_t Key[16];
    ConstructInternalNode *Child[16];

    ConstructInternalNode16(ConstructInternalNode* prev);
    void AddChild(ConstructInternalNode** nodeRef_ptr, uint8_t c, ConstructInternalNode* child);

};


class ConstructInternalNode48 : public ConstructInternalNode {
public:
	uint8_t ChildIndex[256];
    ConstructInternalNode *Child[48];

    ConstructInternalNode48(ConstructInternalNode* prev);
    void AddChild(ConstructInternalNode** nodeRef_ptr, uint8_t c, ConstructInternalNode* child);

};

class ConstructInternalNode256 : public ConstructInternalNode {
public:
	ConstructInternalNode *Child[256];

    ConstructInternalNode256(ConstructInternalNode* prev);
    void AddChild(ConstructInternalNode** nodeRef_ptr, uint8_t c, ConstructInternalNode* child);

};
#endif // CONSTRUCTINTERNALNODE_HPP
