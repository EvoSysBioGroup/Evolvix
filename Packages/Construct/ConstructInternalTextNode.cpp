/** AppendTextNode
 * ConstructInternalTextNode class encapsulates the data memebers and member
 * functions needed to support operations on the ConstructInternalTextNode, 
 * which stores the prefix in the Constructs in the Adapative Radix Trees
 */ 
#include "ConstructInternalTextNode.hpp"

ConstructInternalTextNode::ConstructInternalTextNode() :NextTextNode_ptr(nullptr), PartialLength(0) {
	memset(PartialText, 0, sizeof(PartialText));
}


void ConstructInternalTextNode::AppendTextNode(KeyType* key, size_t size) {
	if (size <= (PartialTextLen - PartialLength)) {
		// copy the key to the allocated node and set the partial length
		memcpy(PartialText + PartialLength, key, size);
		// set the partial len 
		PartialLength += size;
		// set the link to nullptr
		NextTextNode_ptr = std::move(nullptr);
	}
	else // size is greater than one node size 
	{
		int depth = 0;
		ConstructInternalTextNode* currentNode = this;
		while(size > (PartialTextLen  - currentNode->PartialLength))
		{
			// copy the contents to first node
			memcpy(currentNode->PartialText + currentNode->PartialLength, key+depth, PartialTextLen - currentNode->PartialLength);
			// now reduce the size and increase the depth
			size  -= (PartialTextLen - currentNode->PartialLength);
			depth += (PartialTextLen - currentNode->PartialLength);
			// allocate for the next node 
			currentNode->NextTextNode_ptr = std::move(std::unique_ptr<ConstructInternalTextNode>(new ConstructInternalTextNode()));
			currentNode->PartialLength  = PartialTextLen;
			// change the current node to next node 
			currentNode = NextTextNode_ptr.get();
		}
		memcpy(currentNode->PartialText, key+depth, size);
		// set the partial len 
		currentNode->PartialLength = size;
		// set the link to nullptr
		currentNode->NextTextNode_ptr = nullptr;
	}
	return;
}

void ConstructInternalTextNode::AppendTextNode(ConstructInternalTextNode* prefix_ptr, size_t size) {
	if (size <= (PartialTextLen - PartialLength)) {
		// copy the key to the allocated node and set the partial length
		memcpy(PartialText + PartialLength, prefix_ptr->PartialText, size);
		// set the partial len
		PartialLength += size;
		// set the link to nullptr
		NextTextNode_ptr = std::move(nullptr);
	}
	else // size is greater than one node size
	{
		int depth = 0;
		ConstructInternalTextNode* currentNode = this;
		while(size > (PartialTextLen  - currentNode->PartialLength))
		{
			// copy the contents to first node
			memcpy(currentNode->PartialText + currentNode->PartialLength, key+depth, PartialTextLen - currentNode->PartialLength);
			// now reduce the size and increase the depth
			size  -= (PartialTextLen - currentNode->PartialLength);
			depth += (PartialTextLen - currentNode->PartialLength);
			// allocate for the next node
			currentNode->NextTextNode_ptr = std::move(std::unique_ptr<ConstructInternalTextNode>(new ConstructInternalTextNode()));
			currentNode->PartialLength  = PartialTextLen;
			// change the current node to next node
			currentNode = NextTextNode_ptr.get();
		}
		memcpy(currentNode->PartialText, key+depth, size);
		// set the partial len
		currentNode->PartialLength = size;
		// set the link to nullptr
		currentNode->NextTextNode_ptr = nullptr;
	}
	return;
}

// returns the index of the first mismatch index in the text node
uint32_t ConstructInternalTextNode::CountMismatch(uint8_t* key, uint32_t currentKeylen) {
    int max_cmp;
    std::uint32_t globalIdx = 0;
    bool flag = false;
    ConstructInternalTextNode* currentNode = nullptr;
    std::uint32_t depth = 0;

    currentNode = this;
    ELOG(DEBUG) << "Finding the mismatch in TextNode \n";

    while (currentNode != nullptr)
    {
        if (currentNode->NextTextNode_ptr.get() == nullptr)
            max_cmp = std::min( currentNode->PartialLength, currentKeylen - depth);
        else
            max_cmp = std::min(PartialTextLen, currentKeylen - depth);

        for (int idx = 0 ; idx < max_cmp; idx++)
        {
        	ELOG(DEBUG) << "currentNode: " << currentNode->PartialText[idx] << " key: " <<
        		 key[depth+idx] << "\n";
        	if (currentNode->PartialText[idx] != key[depth+idx])
            {
                flag = true;
                break;
            }
            globalIdx++;
        }
        if (flag == true)
            break;
        depth += PartialTextLen;
        currentNode = currentNode->NextTextNode_ptr.get();
    }
    return globalIdx;


}

/**
 * returns the first ConstructKey from where the prefix mismatches ! 
 */
uint8_t ConstructInternalTextNode::GetKey(int prefixMismatch){
    if (prefixMismatch < PartialTextLen)
    {
        return this->PartialText[prefixMismatch];
    }
    else
    {
        ConstructInternalTextNode* currentNode = this;
        while (currentNode != nullptr && prefixMismatch < PartialTextLen ){
            prefixMismatch -= PartialTextLen;
            currentNode = currentNode->NextTextNode_ptr.get();
        }
        if (currentNode != nullptr)
        {
            if (prefixMismatch < currentNode->PartialLength)
            {
                return this->PartialText[prefixMismatch];
            }
        }   
    }
    return 0;
}

void ConstructInternalTextNode::DeleteNode(){
	ConstructInternalTextNode* node = this;
    if (node != nullptr)
    {
        ConstructInternalTextNode* next = this->NextTextNode_ptr.get();
        // assign the next node to the node;
        node = next;
    }
}



void ConstructInternalTextNode::UpdateKey(int updateLocation){
    if (updateLocation < PartialTextLen && updateLocation  < this->PartialLength){
        this->PartialLength -= (updateLocation + 1);
        memmove(this->PartialText, this->PartialText+updateLocation+1,this->PartialLength);
    }
    // this has to be done carefully
    else{
        int depth = updateLocation;
        while ( (depth + 1) > PartialTextLen){
            this->DeleteNode();
            depth -= PartialTextLen;
        }
		ConstructInternalTextNode* node = this;
        if (depth != 0){
            while (node->NextTextNode_ptr != nullptr){
                memmove(node->PartialText, node->PartialText+depth, ( PartialTextLen - depth));
                memmove(node->PartialText+(PartialTextLen - depth),
                            node->NextTextNode_ptr->PartialText, depth);
                node = node->NextTextNode_ptr.get();
            }
            // it is the last node 
            node->PartialLength -= (depth + 1);
            memmove(node->PartialText, node->PartialText+ depth,node->PartialLength);
        }
    }
}

