/**
 * ConstructInternalNode class encapsulates the internal node data members 
 * and functions needed by the Construct class and the different operations
 * on theses internal nodes such as insert. search, delete and iteration
 * that can be performed on the internal nodes. 
 */

#include "ConstructInternalNode.hpp"

ConstructInternalNode::ConstructInternalNode(int8_t type) : Type(type), PrefixLength(0),
															Count (0), Prefix_ptr(NULL),
															PrevConstructNode_ptr(NULL){}

ConstructInternalNode::ConstructInternalNode(int8_t type, ConstructInternalNode* prev) :
					   Type(type), PrefixLength(0),Count (0), Prefix_ptr(NULL),
					   PrevConstructNode_ptr(prev){}

ConstructInternalNode::~ConstructInternalNode() {}

void ConstructInternalNode4::printChildren() {
	int i;
	ELOG(DEBUG) << "Printing Children for nodeType4: \n";
	for (i=0;i < this->Count; i++) {
		ELOG(DEBUG) << this->Key[i] << "\t";
	}
	ELOG(DEBUG) << "\n";
}
ConstructInternalNode** ConstructInternalNode::FindChild(uint8_t c) {
    int i, mask, bitfield;
    union {
        ConstructInternalNode4* node4;
        ConstructInternalNode16* node16;
        ConstructInternalNode48* node48;
        ConstructInternalNode256* node256;
    } node;
	ELOG(DEBUG) << "In NodeType: " << (int)this->Type << "\n";
    switch (this->Type) {
    	case NodeType4:
      		node.node4 = (ConstructInternalNode4*)this;
      		node.node4->printChildren();
            for (i=0;i < this->Count; i++) {
                if (node.node4->Key[i] == c)
                {
                    ELOG(DEBUG) << "found a match for " << c
                    		<< " ChildPtr: " << node.node4->Child[i] << "\n";
                	return &node.node4->Child[i];
                }
            }
            break;

        {
        __m128i cmp;
        case NodeType16:
            node.node16 = (ConstructInternalNode16*)this;

            // Compare the key to all 16 stored keys
            cmp = _mm_cmpeq_epi8(_mm_set1_epi8(c),
                    _mm_loadu_si128((__m128i*)node.node16->Key));

            // Use a mask to ignore children that don't exist
            mask = (1 << Count) - 1;
            bitfield = _mm_movemask_epi8(cmp) & mask;

            /*
             * If we have a match (any bit set) then we can
             * return the pointer match using ctz to get
             * the index.
             */
            if (bitfield)
                return &node.node16->Child[__builtin_ctz(bitfield)];
            break;
        }

        case NodeType48:
            node.node48 = (ConstructInternalNode48*)this;
            i = node.node48->ChildIndex[c];
            if (i)
                return &node.node48->Child[i-1];
            break;

        case NodeType256:
            node.node256 = (ConstructInternalNode256*)this;
            if (node.node256->Child[c])
                return &node.node256->Child[c];
            break;

        default:
        	ELOG(DEBUG) << "In default, so aborting\n";
            abort();
    }
    return NULL;
}



void ConstructInternalNode::AddChild(ConstructInternalNode** nodeRef_ptr, uint8_t c, ConstructInternalNode* child) {
    switch (this->Type) {
        case NodeType4:
        {
        	ConstructInternalNode4* node4 = dynamic_cast<ConstructInternalNode4*>(this);
            return node4->AddChild(nodeRef_ptr, c, child);
        }
        case NodeType16:
        {
        	ConstructInternalNode16* node16 = dynamic_cast<ConstructInternalNode16*>(this);
            return node16->AddChild(nodeRef_ptr, c, child);
        }
        case NodeType48:
        {
        	ConstructInternalNode48* node48 = dynamic_cast<ConstructInternalNode48*>(this);
            return node48->AddChild(nodeRef_ptr, c, child);
        }
        case NodeType256:
        {
        	ConstructInternalNode256* node256 = dynamic_cast<ConstructInternalNode256*>(this);
            return node256->AddChild(nodeRef_ptr, c, child);
        }
        default:
            abort();
    }
}

ConstructInternalNode4::ConstructInternalNode4(ConstructInternalNode* prev) 
					   : ConstructInternalNode(NodeType4, prev) {
	memset(Key, 0, sizeof(Key));
	memset(Child, 0, sizeof(Child));
}   


/**
 * CopyHeader Copies the header from one ConstructInternalNode to 
 * another new ConstructInternalNode.
 */

void CopyHeader(ConstructInternalNode* dest, ConstructInternalNode* src) {
	dest->PrefixLength = src->PrefixLength;
	dest->Count = src->Count;
	dest->Prefix_ptr = src->Prefix_ptr;
	dest->PrevConstructNode_ptr = src->PrevConstructNode_ptr;
}

void ConstructInternalNode4::AddChild(ConstructInternalNode** nodeRef_ptr, uint8_t key,
									  ConstructInternalNode* child) {
int pos;
if (Count< 4) {
	int idx;
	for (idx=0; idx < Count; idx++) {
		if (key < Key[idx]) break;
	}

	// Shift to make room
	memmove(Key+idx+1, Key+idx, Count - idx);
	memmove(Child+idx+1, Child+idx,
			(Count - idx)*sizeof(ConstructInternalNode*));

	// Insert element
	Key[idx] = key;
	Child[idx] = child;
	Count++;
	ELOG(DEBUG) << "Trying to add key " << key << " in the pos: " << idx << " to the node" << "\n";
	// TODO: also increment the NodeType4 tracker in the Construct
} else {
	ConstructInternalNode16* newNode16 = new ConstructInternalNode16(this->PrevConstructNode_ptr);

	// Copy the child pointers and the key map
	memcpy(newNode16->Child, Child,
			sizeof(ConstructInternalNode4*) * Count);
	memcpy(newNode16->Key, Key,
			sizeof(uint8_t)*Count);
	
	CopyHeader((ConstructInternalNode *)newNode16, (ConstructInternalNode*)this);
	*nodeRef_ptr = (ConstructInternalNode*)newNode16;
	newNode16->AddChild(nodeRef_ptr, key, child);
	delete this;
}

}

ConstructInternalNode16::ConstructInternalNode16(ConstructInternalNode* prev) 
						: ConstructInternalNode(NodeType16, prev) {
	memset(Key, 0, sizeof(Key));
	memset(Child, 0, sizeof(Child));
}   

void ConstructInternalNode16::AddChild(ConstructInternalNode** nodeRef_ptr, uint8_t c,
									   ConstructInternalNode* child) {
    if (Count < 16) {
        __m128i cmp;

        // Compare the key to all 16 stored keys
        cmp = _mm_cmplt_epi8(_mm_set1_epi8(c),
                _mm_loadu_si128((__m128i*)Key));

        // Use a mask to ignore children that don't exist
        unsigned mask = (1 << Count) - 1;
        unsigned bitfield = _mm_movemask_epi8(cmp) & mask;

        // Check if less than any
        unsigned idx;
        if (bitfield) {
            idx = __builtin_ctz(bitfield);
            memmove(Key+idx+1,Key+idx,Count-idx);
            memmove(Child+idx+1,Child+idx,
                    (Count-idx)*sizeof(ConstructInternalNode*));
        } else
            idx = Count;

        // Set the child
        Key[idx] = c;
        Child[idx] = child;
        Count++;
        // TODO: increment the count of CoonstructInternalNode16

    } else {
    	ConstructInternalNode48* newNode48 = new ConstructInternalNode48(this->PrevConstructNode_ptr);
        // Copy the child pointers and populate the key map
        memcpy(newNode48->Child, this->Child,
                sizeof(ConstructInternalNode*)*this->Count);
        for (int i=0;i<this->Count;i++) {
            newNode48->ChildIndex[this->Key[i]] = i + 1;
        }
        CopyHeader((ConstructInternalNode*)newNode48, (ConstructInternalNode*)this);
        *nodeRef_ptr = (ConstructInternalNode*)newNode48;
        newNode48->AddChild(nodeRef_ptr, c, child);
        delete this;
    }
}

ConstructInternalNode48::ConstructInternalNode48(ConstructInternalNode* prev) 
						: ConstructInternalNode(NodeType48, prev) {
	memset(ChildIndex, emptyMarker, sizeof(emptyMarker));
	memset(Child, 0, sizeof(Child));
}   

void ConstructInternalNode48::AddChild(ConstructInternalNode** nodeRef_ptr, uint8_t c,
									   ConstructInternalNode* child) {
    if (Count < 48) {
        int pos = 0;
        while (Child[pos]) pos++;
        Child[pos] = child;
        ChildIndex[c] = pos + 1;
        Count++;
    } else {
        ConstructInternalNode256* newNode256 = new ConstructInternalNode256(this->PrevConstructNode_ptr);
        for (int i=0;i<256;i++) {
            if (this->ChildIndex[i]) {
                newNode256->Child[i] = this->Child[this->ChildIndex[i] - 1];
            }
        }
        CopyHeader((ConstructInternalNode*)newNode256, (ConstructInternalNode*)this);
        *nodeRef_ptr = (ConstructInternalNode*)newNode256;
        newNode256->AddChild(nodeRef_ptr, c, child);
        delete this;
    }
}


ConstructInternalNode256::ConstructInternalNode256(ConstructInternalNode* prev) 
						 : ConstructInternalNode(NodeType256, prev) {
	memset(Child, 0, sizeof(Child));
}

void ConstructInternalNode256::AddChild(ConstructInternalNode** nodeRef_ptr, uint8_t c,
										ConstructInternalNode* child) {
    Count++;
    Child[c] = child;
}
