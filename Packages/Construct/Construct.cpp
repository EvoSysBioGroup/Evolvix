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
	// Number of ConstructInternalNode4
	NumberOfConstructInternalNode4 = 0;
	// Number of ConstructInternalNode16
	NumberOfConstructInternalNode16 = 0;
	// Number of ConstructInternalNode48
	NumberOfConstructInternalNode48 = 0;
	// Number of ConstructInternalNode256
	NumberOfConstructInternalNode256 = 0;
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
	// Root of the Construct
	RootNode = nullptr;
}

uint8_t FlipSign(uint8_t KeyByte) {
	// flip the sign bit, enables signed SSE comparison of unsigned values, used by TypeNode16
	return KeyByte^128;			
}

//TODO if you want a function inline, move it to a header file
inline unsigned countZeros(uint16_t bitField) {
	// count trailing zeros, only defined for  bitField>0
	#ifdef __GNUC__
		return __builtin_ctz(bitField);
	#else
		// Adapted from Hacker's Delight
		unsigned n = 1;
		if ((bitField&0xFF)==0) {n+=8; bitField=bitField>>8;}
		if ((bitField&0x0F)==0) {n+=4; bitField=bitField>>4;}
		if ((bitField&0x03)==0) {n+=2; bitField=bitField>>2;}
		return n-(bitField&1);
	#endif
}

inline ConstructInternalNode* SetLeaf(ConstructLeafNode* node_ptr) {
    return reinterpret_cast<ConstructInternalNode*>((uintptr_t)node_ptr|1);
}

inline ConstructLeafNode* GetLeafValue(ConstructInternalNode* node_ptr) {
    return reinterpret_cast<ConstructLeafNode*>((uintptr_t)node_ptr&~1);
}

inline bool IsLeaf(ConstructInternalNode* node_ptr) {
    return ((uintptr_t)node_ptr&1);
} 

inline ConstructLeafNode* MakeLeaf(uint8_t key[], uint32_t keylen, ConstructInternalNode* prev_ptr,
                                   uintptr_t value) {
    return new ConstructLeafNode(value, prev_ptr, key, keylen);
}


uintptr_t _insert(ConstructInternalNode* node_ptr, ConstructInternalNode** nodeRef_ptr,
			 uint8_t key[], uint32_t depth, uintptr_t value, uint32_t keyLength, 
			 bool* isPresent_ptr) {
	//start in state of 4
	//in the state object, check if we need to change state
	//if we do, then create new state object (e.g. state16)
	//pass in the data to the state16 constructor

	/*
	state {
		virtual getKeys() const = 0;
		virtual getStart() const = 0;
	}

	state4 {
		void insert() {
			//change to state16
			newState = new state16(*this);
			newState.insert();
			return newState;
		}

		std::vector<...> getKeys() const {
			//grab all the keys, put them in a vector
			return vectorOfKeys;
		}

		strat getStrat() const {
			return node4Strat;
		}

	private:
		static node4Strat;
	}

	state16(const state& oldState) {
		//for now, oldstate.getKeys() returns an std::vector
		for(key : oldState.getKeys()) {
			//insert each key into state16 data structure
		}
	}
	state48(data)


	//in this insert function
	myState = myState.insert();


	if(currentSize < 4 && newSize >= 4) {
		myStrat = new InsertBehavior16;
	} elseif(currentSize >=4 && currentSize < 16 && newSize < 4) {
		myStrat = new InsertBehavior4;
	}

	myStrat.insert();
	*/
	ELOG(INFO) << "Inserting key: " << key << " to tree depth: " << depth << " \n";

	// Empty Construct
	if (node_ptr == nullptr) {
		ELOG(DEBUG) << "If the node_ptr is nullptr \n";
		*nodeRef_ptr = (ConstructInternalNode*)SetLeaf(MakeLeaf(key, keyLength, node_ptr, value));
		return (uintptr_t)nullptr;
	}

	// A construct branch with just a leaf node 
	if (IsLeaf(node_ptr)) {
		ELOG(DEBUG) << "in leaf node \n";

		// Replace the lead with NodeType4 and store both leaves in it. 
		ConstructLeafNode* currentLeaf = GetLeafValue(node_ptr);
		ELOG(DEBUG) << "currentLeaf key: " << currentLeaf->ConstructKey << "\n";

		// Check if we are updating an existing value in the leafNode
		if (currentLeaf->_leafMatches(key, keyLength, depth)) {

			*isPresent_ptr = true;
			uintptr_t oldVal = currentLeaf->ConstructValue;
			currentLeaf->ConstructValue = value;
			return oldVal;
		}
		// New Value, we must split the leaf into a NodeType4
		// TODO: add the PrevPtr in the constructor (Think its done, need to check)
		ConstructInternalNode4* newNode4 = (ConstructInternalNode4*) new ConstructInternalNode4(node_ptr);
		// Create a new leaf
		ConstructLeafNode* newLeaf = MakeLeaf(key, keyLength, node_ptr, value);
		// Determine longest prefix
		int longestPrefix = currentLeaf->_longestCommonPrefix(newLeaf, depth);
		newNode4->PrefixLength = longestPrefix;
		if (longestPrefix){
			// create a new text node
			newNode4->Prefix_ptr = new ConstructInternalTextNode();
			// add the text node to the node header
			newNode4->Prefix_ptr->AddTextNode(key+depth, longestPrefix );
		}
		// Add the leaves to the new NodeType4
		*nodeRef_ptr = (ConstructInternalNode*)newNode4;
		ELOG(DEBUG) << "Trying to addChild in the new Node, longestPrefix: " << longestPrefix  << "\n";
		newNode4->AddChild(nodeRef_ptr, currentLeaf->ConstructKey[longestPrefix], SetLeaf(currentLeaf));
		newNode4->AddChild(nodeRef_ptr, newLeaf->ConstructKey[depth+longestPrefix], SetLeaf(newLeaf));
		// remove the common prefix from the leaves 
		currentLeaf->Update(longestPrefix);
		newLeaf->Update(depth+longestPrefix);	
		return (uintptr_t)nullptr;	
	}
	// Check if given node has a prefix
	if (node_ptr->PrefixLength) {
		ELOG(DEBUG) << "If the node has prefix \n";
		// Determine if the prefixes differ, since we need to split
    	uint32_t prefixDiff = node_ptr->Prefix_ptr->CountMismatch(key, keyLength, depth);
		ELOG(DEBUG) << "prefix mismatch index: " <<  prefixDiff << " prefixLen: "
				<< node_ptr->PrefixLength << "\n";
		if (prefixDiff >= node_ptr->PrefixLength) {
			depth += node_ptr->PrefixLength;
			goto RECURSE_SEARCH;
		}

		// Create a new node
		ConstructInternalNode4 *newNode4 = new ConstructInternalNode4(node_ptr);
		*nodeRef_ptr = (ConstructInternalNode*)newNode4;
		newNode4->PrefixLength = prefixDiff;
		if (prefixDiff > 0 )
		{
			// create a text node for the newly created node 
			newNode4->Prefix_ptr = new ConstructInternalTextNode();
			// add the prefix diff in that
			newNode4->Prefix_ptr->AddTextNode(key+depth, prefixDiff);
			//printPartialNode(new->n.partial);

		}
		// Adjust the prefix of the old node
		{
			// get the key at the mismatched position from text node 
			uint8_t mismatchKey = node_ptr->Prefix_ptr->GetKey(prefixDiff);
			// add that key to new node created and add the old node 
			// as its child     
			newNode4->AddChild(nodeRef_ptr, mismatchKey, node_ptr);
			node_ptr->PrefixLength -= (prefixDiff + 1);
			// add to the text node for the changed prefix 
			node_ptr->Prefix_ptr->UpdateKey(prefixDiff);
		}

		// Insert the new leaf
		ConstructLeafNode* newLeaf = MakeLeaf(key, keyLength, node_ptr, value);
		newLeaf->Update (depth+prefixDiff);
		newNode4->AddChild(nodeRef_ptr, key[depth+prefixDiff], SetLeaf(newLeaf));
		return (uintptr_t)nullptr;
	}
RECURSE_SEARCH:;

    // Find a child to recurse to
	ELOG(DEBUG) << "Tring to find a child in the node in a Construct \n";
    ConstructInternalNode** child = node_ptr->FindChild(key[depth]);
    ELOG(DEBUG) << "retuned after FindChild Child: " << child << "\n";
    if (child) {
    	//ELOG_Debug() << " findChild with Count: " << (*child)->Count << " depth: " << depth << "\n" ;
        return _insert(*child, child, key, depth+1, value, keyLength, isPresent_ptr);
    }
    else
    	ELOG(DEBUG) << "Find child returned nullptr \n";

    // No child, node goes within us
    ConstructLeafNode *leaf = MakeLeaf(key, keyLength, node_ptr, value);
    node_ptr->AddChild(nodeRef_ptr, key[depth], SetLeaf(leaf));
    leaf->Update(depth);
    return (uintptr_t)nullptr;
}


uintptr_t Construct::Insert(uint8_t key[], uint32_t keyLength,uintptr_t value) {
	bool isPresent = false;
	ELOG(INFO) << "--------------------------------------------------------------\n";
	uintptr_t oldValue = _insert(RootNode, &RootNode, key, 0, value, keyLength, &isPresent);
	if (isPresent)
	{
		this->NumberOfKeys++;
	}
	return oldValue;
}

/**
 * Searches for a value in the ART tree
 * @arg t The tree
 * @arg key The key
 * @arg key_len The length of the key
 * @return nullptr if the item was not found, otherwise
 * the value pointer is returned.
 */
uintptr_t Construct::Search(uint8_t key[], uint32_t keyLen) {
    ConstructInternalNode** child;
    ConstructInternalNode* node = this->RootNode;
	ELOG(INFO) << "--------------------------------------------------------------\n";
    ELOG(INFO) << "Calling search for the key: " << key << "\n";
    ELOG(DEBUG) << "RootNode = " << this->RootNode << "\n";
    int prefixLen, depth = 0;
    while (node) {
    	// Might be a leaf
        if (IsLeaf(node)) {
        	ELOG(DEBUG) << " Is leaf \n";
            ConstructLeafNode* leaf = GetLeafValue(node);
            // Check if the expanded path matches
            if (leaf->_leafMatches(key, keyLen, depth)) {
        		ELOG(DEBUG) << " Leaf key matches " << leaf->ConstructKey << "\n";
                return leaf->ConstructValue;
            }
            return (uintptr_t)nullptr;
        }

        // Bail if the prefix does not match
        if (node->PrefixLength) {
            prefixLen = node->Prefix_ptr->CountMismatch(key, keyLen, depth);
            if (prefixLen != node->PrefixLength)
                return (uintptr_t)nullptr;
            depth = depth + node->PrefixLength;
        }
        // Recursively search
        ELOG(DEBUG) << "In searching for node type: " << (int)node->Type << "\n";
        child = node->FindChild(key[depth]);
        node = (child) ? *child : nullptr;
        depth++;
    }
    return (uintptr_t)nullptr;
}
/**
 * Prints the statistics of the Construct
 */
void Construct::PrintStatistics() {
	ELOG(INFO) << "-------------------------------------------------------------------\n";
	ELOG(INFO) << "Printing the statistics of the Construct:\n";
	ELOG(INFO) << "Number of Keys: " << this->NumberOfKeys << "\n";
	ELOG(INFO) << "Number of ConstructInternalNode4: " << this->NumberOfConstructInternalNode4 << "\n";
	ELOG(INFO) << "Number of ConstructInternalNode16: " << this->NumberOfConstructInternalNode16 << "\n";
	ELOG(INFO) << "Number of ConstructInternalNode48: " << this->NumberOfConstructInternalNode48 << "\n";
	ELOG(INFO) << "Number of ConstructInternalNode256: " << this->NumberOfConstructInternalNode256 << "\n";
	ELOG(INFO) << "Number of ConstructInternalTextNode: " << this->NumberOfConstructInternalTextNode << "\n";
	ELOG(INFO) << "-------------------------------------------------------------------\n";
}

/*
static ConstructLeafNode* _delete(ConstructInternalNode* node_ptr, ConstructInternalNode** nodeRef_ptr,
								  uint8_t key[], uint32_t keyLen, uint32_t depth) {
    // Search terminated
    if (!node_ptr) {
    	ELOG(FATAL) << "Search to delete a key terminated by a nullptr pointer\n";
    	return (uintptr_t)nullptr;
    }

    // Handle hitting a leaf node
    if (IsLeaf(node_ptr)) {
        ConstructLeafNode* currentLeaf = GetLeafValue(node_ptr);
        if (currentLeaf->_leafMatches(key, keyLen, depth)) {
            *nodeRef_ptr = nullptr;
            return currentLeaf;
        }
        return (uintptr_t)nullptr;
    }

    // Bail if the prefix does not match
    if (node_ptr->PrefixLength) {
        int prefixLen = node_ptr->Prefix_ptr->CountMismatch(key, keyLen, depth);
        if (prefixLen != node_ptr->PrefixLength) {
            return (uintptr_t)nullptr;
        }
        depth = depth + node_ptr->PrefixLength;
    }

    // Find child node
    ConstructInternalNode** child = node_ptr->FindChild(key[depth]);
    if (!child) return (uintptr_t)nullptr;

    // If the child is leaf, delete from this node
    if (IsLeaf(*child)) {
        ConstructLeafNode* leaf = GetLeafValue(*child);
        if (leaf->_leafMatches(key, keyLen, depth)) {
            node_ptr->RemoveChild(nodeRef_ptr, key[depth], child);
            return leaf;
        }
        return (uintptr_t)nullptr;

    // Recurse
    } else {
        return _delete(*child, child, key, keyLen, depth+1);
    }
}

*/

/**
 * Deletes a value from Construct
 * @arg key The key
 * @arg key_len The length of the key
 * @return (uintptr_t)nullptr if the item was not found, otherwise
 * the value pointer is returned.
 */
/*
uintptr_t Construct::Delete(uint8_t key[], uint32_t keyLen) {
    ConstructLeafNode* leaf = _delete(this->RootNode, &this->RootNode, key, keyLen, 0);
    if (leaf) {
        this->NumberOfKeys--;
        uintptr_t old = leaf->ConstructValue;
        delete leaf;
        return old;
    }
    return (uintptr_t)nullptr;
}

*/

