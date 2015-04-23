/**
 * Construct class encapsulates the data structure needed for the Evolvix Memory
 * Manager. Construct class defines methods required for the different operations
 * that can be performed on the the data structure. 
 */

#include "Construct.hpp"

//TODO generally put newlines before commands
//TODO get rid of redundant comments and try to write self-documenting code

//TODO use member initialization syntax
Construct::Construct(TYPES Type) {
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
	// set the type to Type of the Construct
	this->Type = Type;
	//Initializing RootNode with nullptr
	RootNode = nullptr;
}

Construct::~Construct() {}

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

/*
uintptr_t Construct::_insert(Node** node_ptr, KeyType key[], KeyLenType keyLength, size_t depth, uintptr_t value, bool &isPresent_ptr) {
	ELOG(INFO) << "Inserting key: " << key << " to tree depth: " << depth << " node*: " << *node_ptr <<  " \n";
	if (!(*node_ptr)) {
		ELOG(INFO) << "Empty Construct, adding the key as a leaf node\n";
		auto rawleaf_ptr = new ConstructLeafNode(key, keyLength, value, nullptr);
		ELOG(DEBUG) << "raw leaf ptr: " << rawleaf_ptr << " \n";
		auto leaf_ptr =  std::unique_ptr<ConstructLeafNode>(rawleaf_ptr);
		ELOG(DEBUG) << "leaf ptr: " << leaf_ptr.get() << " \n";
		*node_ptr = leaf_ptr.get();
		ELOG(DEBUG) << "type: " << (*node_ptr)->IsLeaf();
		return (uintptr_t)nullptr;
	}
	// check if it is a leaf node
	if ((*node_ptr)->IsLeaf()) {
		ELOG(DEBUG) << "in leaf node\n";
		//ConstructLeafNode* leaf = (ConstructLeafNode*)node_ptr.get();
		// check if we are updating an existing value in the leafNode
		if ((*node_ptr)->Matches(&key[depth], keyLength-depth)) {
			// update value in the leaf node
			return (*node_ptr)->UpdateValue(value);
		}
		ELOG(DEBUG) << " after matches \n";
		// New value, we must split the leaf into a Nodetype4
		// TODO: create a new leaf with stale previous pointer. this previous pointer can be updated
		// only after creating a new node out of it.
		auto newLeaf_ptr= std::unique_ptr<ConstructLeafNode>(new ConstructLeafNode(&key[depth], keyLength-depth, value, *node_ptr));
		auto newNode_ptr = std::unique_ptr<Node>((*node_ptr)->UpgradeToNode(newLeaf_ptr.get()));
		*node_ptr = newNode_ptr.get();
		return (uintptr_t) nullptr;
	}
	if ((*node_ptr)->GetPrefixLength()) {
		ELOG(DEBUG) << "Internal node has a prefix\n";
		PrefixLenType prefixDiff = (*node_ptr)->FindCommonPrefix(&key[depth], keyLength-depth);
		ELOG(DEBUG) << "prefix mismatch index: " << prefixDiff << " prefixLen: "
				<< (*node_ptr)->GetPrefixLength() << "\n";
		if (prefixDiff >= (*node_ptr)->GetPrefixLength()) {
			depth += (*node_ptr)->GetPrefixLength();
			goto RECURSE_SEARCH;
		}
		// Split the commonPrfix and branch based on mismatch position
		// and add the new leaf to the newly created node
		auto newNode_ptr = std::unique_ptr<Node>((*node_ptr)->SplitPrefix(&key[depth],keyLength-depth,prefixDiff));
		*node_ptr = newNode_ptr.get();
		Node_ptr Leaf_ptr= std::unique_ptr<ConstructLeafNode>(new ConstructLeafNode(key, keyLength, value, *node_ptr));
		Leaf_ptr->UpdateLeaf(depth+prefixDiff);
		(*node_ptr)->Insert(key[depth+prefixDiff], Leaf_ptr.get());
		return (uintptr_t) nullptr;
	}
RECURSE_SEARCH:
	    // Find a child to recurse to
		ELOG(DEBUG) << "Trying to find a child in the node in a Construct \n";
		Node* child = (*node_ptr)->GetChild(key[depth]);
		ELOG(DEBUG) << "returned after FindChild Child: " << temp << "\n";
	    if (child) {
	    	//ELOG_Debug() << " findChild with Count: " << (*child)->Count << " depth: " << depth << "\n" ;
	    	if(!child->IsLeaf())
	    		ELOG(DEBUG) << " depth: " << depth << " childrenCount " << child->GetChildrenCount() << " \n" ;
	        return _insert(&child, key, keyLength, depth+1, value, isPresent_ptr);
	    }
	    else
	    	ELOG(DEBUG) << "Find child returned nullptr \n";

	    // No child, node goes within us
	    Node_ptr leaf = std::unique_ptr<ConstructLeafNode>(new ConstructLeafNode(key, keyLength, value, *node_ptr));
	    (*node_ptr)->Insert(key[depth], leaf.get());
	    leaf->UpdateLeaf(depth);
	    return (uintptr_t)nullptr;
}

*/

uintptr_t Construct::_insert(Node** node_ptr, KeyType key[], KeyLenType keyLength, size_t depth, uintptr_t value, bool &isPresent_ptr) {
	ELOG(INFO) << "Inserting key: " << key << " to tree depth: " << depth << " node*: " << node_ptr <<  " \n";
	if (!(*node_ptr)) {
		ELOG(INFO) << "Empty Construct, adding the key as a leaf node\n";
		*node_ptr = new ConstructLeafNode(key, keyLength, value, nullptr);
		return (uintptr_t)nullptr;
	}
	// check if it is a leaf node
	if ((*node_ptr)->IsLeaf()) {
		ELOG(DEBUG) << "in leaf node\n";
		//ConstructLeafNode* leaf = (ConstructLeafNode*)node_ptr.get();
		// check if we are updating an existing value in the leafNode
		if ((*node_ptr)->Matches(&key[depth], keyLength-depth)) {
			// update value in the leaf node
			return (*node_ptr)->UpdateValue(value);
		}
		// New value, we must split the leaf into a Nodetype4
		// TODO: create a new leaf with stale previous pointer. this previous pointer can be updated
		// only after creating a new node out of it.
		//auto newLeaf_ptr= std::unique_ptr<ConstructLeafNode>();
		auto newLeaf_ptr = new ConstructLeafNode(&key[depth], keyLength-depth, value, *node_ptr);
		//temp= std::unique_ptr<Node>((node_ptr)->UpgradeToNode(newLeaf_ptr.get()));
		*node_ptr = (*node_ptr)->UpgradeToNode(newLeaf_ptr, depth);
		return (uintptr_t) nullptr;
	}
	ELOG(DEBUG) << "number of children: " << (*node_ptr)->GetChildrenCount() << "\n";
	if ((*node_ptr)->GetPrefixLength()) {
		ELOG(DEBUG) << "Internal node has a prefix\n";
		PrefixLenType prefixDiff = (*node_ptr)->FindCommonPrefix(&key[depth], keyLength-depth);
		ELOG(DEBUG) << "prefix mismatch index: " << prefixDiff << " prefixLen: "
				<< (*node_ptr)->GetPrefixLength() << "\n";
		if (prefixDiff >= (*node_ptr)->GetPrefixLength()) {
			depth += (*node_ptr)->GetPrefixLength();
			goto RECURSE_SEARCH;
		}
		// Split the commonPrfix and branch based on mismatch position
		// and add the new leaf to the newly created node
		//temp = std::unique_ptr<Node>((node_ptr)->SplitPrefix(&key[depth],keyLength-depth,prefixDiff));
		*node_ptr = (*node_ptr)->SplitPrefix(&key[depth],keyLength-depth,prefixDiff);
		//Node_ptr Leaf_ptr= std::unique_ptr<ConstructLeafNode>(new ConstructLeafNode(key, keyLength, value, node_ptr));
		auto Leaf_ptr = new ConstructLeafNode(key, keyLength, value, *node_ptr);
		Leaf_ptr->UpdateLeaf(depth+prefixDiff);
		(*node_ptr)->Insert(key[depth+prefixDiff], Leaf_ptr);
		return (uintptr_t) nullptr;
	}
RECURSE_SEARCH:
	    // Find a child to recurse to
		ELOG(DEBUG) << "Trying to find a child in the node " << key[depth] << " in a Construct \n";
		Node** child = (*node_ptr)->GetChild(key[depth]);
		ELOG(DEBUG) << "returned after FindChild Child: " << child << "\n";
	    if (child) {
	    	//ELOG(DEBUG) << " depth: " << depth << "\n" ;
	    	//if(!(*child)->IsLeaf())
	    	//	ELOG(DEBUG) << " childrenCount " << (*child)->GetChildrenCount() << " \n" ;
	        return _insert(child, key, keyLength, depth+1, value, isPresent_ptr);
	    }
	    else
	    	ELOG(DEBUG) << "Find child returned nullptr \n";

	    // No child, node goes within us
	    //Node_ptr leaf = std::unique_ptr<ConstructLeafNode>(new ConstructLeafNode(key, keyLength, value, node_ptr));
	    auto leaf = new ConstructLeafNode(key, keyLength, value, *node_ptr);
	    (*node_ptr)->Insert(key[depth], leaf);
	    leaf->UpdateLeaf(depth);
	    leaf->Print();
	    return (uintptr_t)nullptr;
}


/*
uintptr_t _insert(Node_ptr node_ptr,
			 KeyType key[], uint32_t depth, uintptr_t value, KeyLenType keyLength,
			 bool* isPresent_ptr) {
	ELOG(INFO) << "Inserting key: " << key << " to tree depth: " << depth << " \n";

	// Empty Construct
	if (!node_ptr) {
		ELOG(INFO) << "If the node_ptr is nullptr \n";
		node_ptr = std::make_shared<ConstructInternalNode>(*(SetLeaf(MakeLeaf(key, keyLength, node_ptr.get(), value))));
		return (uintptr_t)nullptr;
	}

	// A construct branch with just a leaf node 
	if (IsLeaf(node_ptr.get())) {
		ELOG(DEBUG) << "in leaf node \n";

		// Replace the lead with NodeType4 and store both leaves in it. 
		ConstructLeafNode* currentLeaf = (ConstructLeafNode*)GetLeafValue(node_ptr.get());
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
		ConstructInternalNode_ptr newNode = std::make_shared<ConstructInternalNode>(node_ptr.get());
		// Create a new leaf
		ConstructLeafNode* newLeaf = MakeLeaf(key, keyLength, node_ptr.get(), value);
		// Determine longest prefix
		int longestPrefix = currentLeaf->_longestCommonPrefix(newLeaf, depth);
		newNode->PrefixLength = longestPrefix;
		if (longestPrefix){
			// create a new text node
			newNode->Prefix_ptr = std::make_shared<ConstructInternalTextNode>();
			// add the text node to the node header
			newNode->Prefix_ptr->AddTextNode(key+depth, longestPrefix );
		}
		// Add the leaves to the new NodeType4
		node_ptr = newNode;
		ELOG(DEBUG) << "Trying to addChild in the new Node, longestPrefix: " << longestPrefix  << "\n";
		newNode->Insert(currentLeaf->ConstructKey[longestPrefix], SetLeaf(currentLeaf));
		newNode->Insert(newLeaf->ConstructKey[depth+longestPrefix], SetLeaf(newLeaf));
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
		ConstructInternalNode_ptr newNode = std::make_shared<ConstructInternalNode>(node_ptr.get());
		node_ptr = newNode;
		newNode->PrefixLength = prefixDiff;
		if (prefixDiff > 0 )
		{
			// create a text node for the newly created node 
			newNode->Prefix_ptr = std::make_shared<ConstructInternalTextNode>();
			// add the prefix diff in that
			newNode->Prefix_ptr->AddTextNode(key+depth, prefixDiff);
			//printPartialNode(new->n.partial);

		}
		// Adjust the prefix of the old node
		{
			// get the key at the mismatched position from text node 
			uint8_t mismatchKey = node_ptr->Prefix_ptr->GetKey(prefixDiff);
			// add that key to new node created and add the old node 
			// as its child     
			newNode->Insert(mismatchKey, node_ptr.get());
			node_ptr->PrefixLength -= (prefixDiff + 1);
			// add to the text node for the changed prefix 
			node_ptr->Prefix_ptr->UpdateKey(prefixDiff);
		}

		// Insert the new leaf
		ConstructLeafNode* newLeaf = MakeLeaf(key, keyLength, node_ptr.get(), value);
		newLeaf->Update (depth+prefixDiff);
		newNode->Insert(key[depth+prefixDiff], SetLeaf(newLeaf));
		return (uintptr_t)nullptr;
	}
RECURSE_SEARCH:

    // Find a child to recurse to
	ELOG(DEBUG) << "Trying to find a child in the node in a Construct \n";
    ConstructInternalNode_ptr child(node_ptr->Search(key[depth]));
    ELOG(DEBUG) << "returned after FindChild Child: " << child << "\n";
    if (child) {
    	//ELOG_Debug() << " findChild with Count: " << (*child)->Count << " depth: " << depth << "\n" ;
        return _insert(child, key, depth+1, value, keyLength, isPresent_ptr);
    }
    else
    	ELOG(DEBUG) << "Find child returned nullptr \n";

    // No child, node goes within us
    ConstructLeafNode *leaf = MakeLeaf(key, keyLength, node_ptr.get(), value);
    node_ptr->Insert(key[depth], SetLeaf(leaf));
    leaf->Update(depth);
    return (uintptr_t)nullptr;
}
*/

uintptr_t Construct::Insert(KeyType key[], KeyLenType keyLength,uintptr_t value) {
	bool isPresent = false;
	ELOG(INFO) << "--------------------------------------------------------------\n";
	//Node* root = RootNode.get();
	uintptr_t oldValue = this->_insert(&RootNode, key, keyLength, 0, value, isPresent);
	//RootNode = std::move(std::unique_ptr<Node>(root));
	//ELOG(DEBUG) << "type of root node " << RootNode->IsLeaf() << " \n";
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


uintptr_t Construct::Search(KeyType key[], KeyLenType keyLen) {
    Node* node = this->RootNode;
    Node** child;
	ELOG(INFO) << "--------------------------------------------------------------\n";
    ELOG(INFO) << "Calling search for the key: " << key << " keylen: " << keyLen  <<"\n";
    ELOG(DEBUG) << "RootNode = " << this->RootNode << "\n";
    PrefixLenType prefixLen, depth = 0;
    while (node) {
    	// Might be a leaf
        if (node->IsLeaf()) {
        	ELOG(DEBUG) << "depth: " << depth << " Is leaf \n";
            // Check if the expanded path matches
            if (node->Matches(&key[depth], keyLen-depth)) {
        		ELOG(DEBUG) << " Leaf key matches \n";
                return node->GetValue();
            }
            return (uintptr_t)nullptr;
        }

        // Bail if the prefix does not match
        if (node->GetPrefixLength()) {
        	ELOG(DEBUG) << "prefix while searching\n";
        	prefixLen = (node)->FindCommonPrefix(&key[depth], keyLen-depth);
            if (prefixLen != node->GetPrefixLength())
                return (uintptr_t)nullptr;
            depth = depth + node->GetPrefixLength();
        }
        // Recursively search
        child = node->GetChild(key[depth]);
        node = (child) ? *child : nullptr;
        if (node)
            ELOG(DEBUG) << "searching for " << key[depth] << " child: " << child << "\n";
        depth++;
    }
    return (uintptr_t)nullptr;
}

/*
uintptr_t Construct::Search(KeyType key[], KeyLenType keyLen) {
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
*/

/**
 * Prints the statistics of the Construct
 */

/*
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
*/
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

