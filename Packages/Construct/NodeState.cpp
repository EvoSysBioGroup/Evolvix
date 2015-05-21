/*
 * NodeState.cpp
 *
 *  Created on: Mar 3, 2015
 *      Author: dinesh
 */

#include "NodeState.hpp"

NodeState::NodeState() {
}

NodeState::~NodeState() {
}

NodeState& NodeState::Insert(KeyType key, ChildType_ptr child) {
	int pos = 0;
	KeyValuePair pair;
	auto it = this->begin();
	for (; it != this->end(); it++) {
		pair = *it;
		if (key < pair.first)
			break;
	}
	auto inPair = std::make_pair(key, &child);
	it.Insert(inPair);
	this->UpdateParentIndex();
	return this;
}

KeyValuePair NodeState::GetValue(KeyValueSize Index) {
	//return std::make_pair(this->GetKeys()[Index.first],
	//		this->GetChild()[Index.second].get());
	//std::cout << "In Node state get Value\n";
	return std::make_pair(this->GetKeys()[Index.first],
				&this->GetChild()[Index.second]);
}

KeyValueSize NodeState::IncrementIndex(KeyValueSize oldIndex) {
	++oldIndex.first;
	++oldIndex.second;
	//std::cout << "++: (" << oldIndex.first << " , " << oldIndex.second << " ) \n";
	return oldIndex;
}

KeyValueSize NodeState::DecrementIndex(KeyValueSize oldIndex) {
	--oldIndex.first;
	--oldIndex.second;
	return oldIndex;
}

void NodeState::InsertElements(KeyValuePair& inPair, KeyValueSize& Index) {
	auto keyIt = this->GetKeys().begin() + Index.first;
	auto childIt = this->GetChild().begin() + Index.second;
	auto resultKeyIt = this->GetKeys().emplace(keyIt, inPair.first);
	auto resultChildIt = this->GetChild().emplace(childIt, *inPair.second);
}

ChildType NodeState::GetFirstChild() {
	KeyValuePair pair = *(this->begin());
	return *(pair.second);
}

ChildType NodeState::GetLastChild() {
	NodeIterator it = this->end();
	--it;
	KeyValuePair pair = *(it);
	return *(pair.second);
}

KeyValuePair NodeState::GetFirstKeyValuePair() {
	return *(this->begin());
}

ChildType NodeState::GetNextChild(KeyValueSize index) {
	NodeIterator it(this, index);
	std::cout << " (" << index.first << " , " << index.second << " ) \n";
	++it;
	if (it != this->end()) {
		KeyValuePair elt = *it;
		return *(elt.second);
	}
	std::cout << "reached the End of iterator \n";
	return nullptr;
}

ChildType NodeState::GetPrevChild(KeyValueSize index) {
	NodeIterator it(this, index);
	std::cout << " (" << index.first << " , " << index.second << " ) \n";
	if (it == this->begin() ) {
		std::cout << "reached the first element of the iteerator \n";
		return nullptr;
	}
	--it;
	KeyValuePair elt = *it;
	return *(elt.second);
}

// updates the parent indexes of the child
void NodeState::UpdateParentIndex() {
	auto it = this->begin();
	for ( ; it != this->end(); ++it ) {
		KeyValuePair pair = *it;
		Node* child = *(pair.second);
		child->SetParentIndex(it.getIndex());
	}
}
/* This Constructor is called when the ConstructInternalNode is
 *  first initialized.
 */
NodeState4::NodeState4() :
	Keys(Max_Size), Children(Max_Size), length(0) {
}

NodeState4::NodeState4(NodeState& oldState) :
	Keys(Max_Size), Children(Max_Size), length(0) {
	auto it = oldState.begin();
	auto newIt = this->begin();
	for (; it != oldState.end(); it++) {
		KeyValuePair pair = *it;
		newIt.Insert(pair);
		newIt++;
	}
}

NodeState4::~NodeState4() {
}

KeyArrayType& NodeState4::GetKeys() {
	return Keys;
}

ChildArrayType& NodeState4::GetChild() {
	return Children;
}

KeyValueSize NodeState4::GetStartIndex() const {
	return std::make_pair(Min_Size-1, Min_Size-1 );
}

KeyValueSize NodeState4::Size() const {
	return std::make_pair(length, length);
}

void NodeState4::IncrementSize() {
	++length;
}

void NodeState4::DecrementSize() {
	--length;
}

NodeState* NodeState4::Insert(KeyType key, ChildType child) {
	if (length < Max_Size) {
		NodeState::Insert(key, child);
		return this;
	} else {
		std::cout << "Incrementing to NodeState16\n";
		//auto newState = std::move(std::unique_ptr<NodeState16>(new NodeState16(*this)));
		auto newState = new NodeState16(*this);
		newState->Insert(key, child);
		return newState;
	}
}

ChildType* NodeState4::Search(KeyType key) {
	auto it = this->begin();
	for ( ; it!=this->end(); it++) {
		KeyValuePair pair = *it;
		if (pair.first == key)
			return pair.second;
	}
//	return nullptr;
}

void NodeState4::print() {
	auto it = Keys.begin();
	for ( ; it != Keys.end(); ++it ) {
		std::cout << "key: " << *it << "\t";
	}
	std::cout << "\n";
/*
	for(const auto& pair : *this) {
		std::cout << "key: " << pair.first << "\t";
	}
	*/
}
bool compare (KeyType left, KeyType right) {
	std::cout << " ( " << left << " , " << right << " )\n";
	return (left < right);
}

NodeState* NodeState4::Delete(KeyType key) {
	// find the element in the key array and delete it
	this->print();
	//auto itPair = std::equal_range(Keys.begin(), Keys.end(), key, compare);
	auto it = std::find(Keys.begin(), Keys.end(), key);
	int pos = it - Keys.begin();
	Keys.erase(it);
	std::cout << "In node state4 delete, pos:  " << pos << "\n";
	Children.erase(Children.begin() + pos);
	this->DecrementSize();
	if (Size().second == Min_Size) {
		DeleteNode = true;
		return this;
	}
	this->UpdateParentIndex();
	return this;
}

NodeState16::NodeState16(NodeState& oldState) :
	Keys(Max_Size), Children(Max_Size), length(0) {
	auto it = oldState.begin();
	auto newIt = this->begin();
	for (; it != oldState.end(); it++) {
		KeyValuePair pair = *it;
		newIt.Insert(pair);
		newIt++;
	}
}

NodeState16::~NodeState16() {
}

KeyArrayType& NodeState16::GetKeys() {
	return Keys;
}

ChildArrayType& NodeState16::GetChild() {
	return Children;
}

KeyValueSize NodeState16::GetStartIndex() const {
	return std::make_pair(Min_Size-1, Min_Size-1 );
}

KeyValueSize NodeState16::Size() const {
	return std::make_pair(length, length);
}

void NodeState16::IncrementSize() {
	++length;
}

void NodeState16::DecrementSize() {
	--length;
}

NodeState* NodeState16::Insert(KeyType key, ChildType child) {
	if (length < Max_Size) {
		NodeState::Insert(key, child);
		return this;
	} else {
		std::cout << "Incrementing to NodeState48\n";
		//auto newState = std::unique_ptr<NodeState48>(new NodeState48(*this));
		auto newState = new NodeState48(*this);
		newState->Insert(key, child);
		return newState;
	}
}

ChildType* NodeState16::Search(KeyType key) {
	auto it = this->begin();
	for ( ; it!=this->end(); it++) {
		KeyValuePair pair = *it;
 		if (pair.first == key)
			return pair.second;
	}
//	return nullptr;
}

NodeState* NodeState16::Delete(KeyType key) {
	// find the element in the key array and delete it
	auto it = std::find(Keys.begin(), Keys.end(), key);
	int pos = it - Keys.begin();
	Keys.erase(it);
	std::cout << "In node state16 delete, pos:  " << pos << "\n";
	Children.erase(Children.begin() + pos);
	this->DecrementSize();
	if (Size().second == Min_Size) {
		std::cout << "Decrementing to NodeState4\n";
		auto newState = new NodeState4(*this);
		this->UpdateParentIndex();
		return newState;
	}
	this->UpdateParentIndex();
	return this;
}

NodeState48::NodeState48(NodeState& oldState) :
	Keys(Key_Size, 48), Children(Child_Size), childLength(0), keyLength(0) {
	auto it = oldState.begin();
	for (; it != oldState.end(); it++) {
		KeyValuePair pair = *it;
		this->Insert(pair.first, *pair.second);
	}
}

NodeState48::~NodeState48() {
}

KeyArrayType& NodeState48::GetKeys() {
	return Keys;
}

ChildArrayType& NodeState48::GetChild() {
	return Children;
}

KeyValueSize NodeState48::Size(std::uint8_t startPos) const {
	int key_pos = 0, child_pos = 0;
	auto keyIt = Keys.begin();
	for ( ; keyIt != Keys.end(); keyIt++ ) {
		if (*keyIt != 48) {
			child_pos = *keyIt;
			break;
		}
		key_pos++;
	}
	if (key_pos == Key_Size) {
		child_pos = 0;
		key_pos = 0;
	}
	return std::make_pair((size_t)key_pos, (size_t) child_pos);
}

KeyValueSize NodeState48::Size() const {
	return std::make_pair((size_t) keyLength + 1, (size_t) childLength);
}

void NodeState48::IncrementSize() {
	++childLength;
}

void NodeState48::DecrementSize() {
	--childLength;
}

NodeState* NodeState48::Insert(KeyType key, ChildType child) {
	if (childLength < Child_Size) {
		int pos;
		if ((pos = this->GetKeys()[key]) == 48) {
			auto it = this->GetChild().begin();
			pos = 0;
			for (; it != this->GetChild().end(); it++) {
				pos++;
				if (*it == nullptr)
					break;
			}
			this->GetKeys()[key] = (pos-1);
		}
		//ConstructInternalNode_ptr child_ptr(child);
		//this->GetChild()[pos-1] = std::move(child_ptr);
		this->GetChild()[pos-1] = (child);
		this->IncrementSize();
		// set parent index in child
		(child)->SetParentIndex(std::make_pair<size_t,size_t>(key,pos-1));
		keyLength = (key > keyLength) ? key:keyLength;
		return this;
	} else {
		std::cout << "Incrementing to NodeState256\n";
		//auto newState = std::unique_ptr<NodeState256>(new NodeState256(*this));
		auto newState = new NodeState256(*this);
		newState->Insert(key, child);
		return newState;
	}
}

ChildType* NodeState48::Search(KeyType key) {
	int pos = GetKeys()[key];
	if (pos != 48) {
		return &GetChild()[pos];
	}
	return nullptr;
	//return &GetChild()[GetKeys()[key]];
	/*int pos = GetKeys()[key];
	if (pos != 48) {
		//return GetChild()[pos].get();
		return GetChild()[pos];
	}
	*/
//	return nullptr;
}

NodeState* NodeState48::Delete(KeyType key) {
	// find the element in the key array and delete it
	std::uint8_t pos = Keys[key];
	Keys[key] = 48;
	Children[pos-1] = nullptr;
	this->DecrementSize();
	if (Size().second == Min_Size) {
		std::cout << "Decrementing to NodeState16\n";
		auto newState = new NodeState16(*this);
		return newState;
	}
	return this;
}

KeyValuePair NodeState48::GetValue(KeyValueSize Index) {
	//auto pair = std::make_pair(Index.first,
	//		this->GetChild()[Index.second].get());
	std::cout << "In Node 48 get Value\n";
	auto pair = std::make_pair(Index.first,
			&this->GetChild()[Index.second]);
	return pair;
}

KeyValueSize NodeState48::IncrementIndex(KeyValueSize oldIndex) {
	KeyValueSize temp = oldIndex;
	while (GetKeys()[++oldIndex.first] == 48);
	if (oldIndex.first == Key_Size) {
		temp.first++;
		temp.second++;
		return temp;
	}
	oldIndex.second = GetKeys()[oldIndex.first];
	return oldIndex;
}

KeyValueSize NodeState48::DecrementIndex(KeyValueSize oldIndex) {
	while (GetKeys()[--oldIndex.first] == 48);
	oldIndex.second = GetKeys()[oldIndex.first];
	return oldIndex;
}

NodeState256::NodeState256(NodeState& oldState) :
	Children(Max_Size, nullptr), length(0), Keys(0), MaxIndexSeen(0) {
	auto it = oldState.begin();
	for (; it != oldState.end(); it++) {
		KeyValuePair pair = *it;
		this->Insert(pair.first, *pair.second);
	}
}

NodeState256::~NodeState256() {
}


KeyArrayType& NodeState256::GetKeys() {
	return Keys;
}

ChildArrayType& NodeState256::GetChild() {
	return Children;
}

KeyValueSize NodeState256::Size(std::uint8_t startPos) const {
	int pos = 0;
	auto childIt = Children.begin();
	for ( ; childIt != Children.end(); childIt++ ) {
		if (*childIt != nullptr)
			break;
		pos++;
	}
	pos = (pos == Max_Size) ? 0:pos;
	return std::make_pair((size_t)pos, (size_t) pos);
}

KeyValueSize NodeState256::Size() const {
	return std::make_pair((size_t) MaxIndexSeen + 1, (size_t) MaxIndexSeen + 1);
}

void NodeState256::IncrementSize() {
	++length;
}

void NodeState256::DecrementSize() {
	--length;
}

NodeState* NodeState256::Insert(KeyType key, ChildType child) {
		//ChildType child_ptr(child);
		if (this->GetChild()[key]) {
			this->IncrementSize();
		}
		//this->GetChild()[key] = std::move(child_ptr);
		this->GetChild()[key] = (child);
		// set parent Index
		(child)->SetParentIndex(std::make_pair<size_t,size_t>(key,key));
		MaxIndexSeen = (key > MaxIndexSeen) ? key :MaxIndexSeen;
		return this;
}

ChildType* NodeState256::Search(KeyType key) {
	if (key == 'y')
		std::cout << "child: " << GetChild()[key] << "\n";
	if (!GetChild()[key])
		return nullptr;
	return &GetChild()[key];
	/*Node* child = GetChild()[key].get();
	Node* child = GetChild()[key];
	if (child) {
		return child;
	}
	//return nullptr;
	 * */
}

NodeState* NodeState256::Delete(KeyType key) {
	// find the element in the key array and delete
	Children[key] = nullptr;
	this->DecrementSize();
	if (Size().second == Min_Size) {
		std::cout << "Decrementing to NodeState16\n";
		auto newState = new NodeState16(*this);
		return newState;
	}
	return this;
}

KeyValuePair NodeState256::GetValue(KeyValueSize Index) {
	//auto pair = std::make_pair(Index.first,
	//		this->GetChild()[Index.first].get());
	std::cout << "In Node 256 get Value\n";
	auto pair = std::make_pair(Index.first,
			&this->GetChild()[Index.first]);
	return pair;
}

KeyValueSize NodeState256::IncrementIndex(KeyValueSize oldIndex) {
	KeyValueSize temp = oldIndex;
 	while (!GetChild()[++oldIndex.first]);
	if (oldIndex.first == Max_Size + 1) {
			std::cout << "in max size \n";
			temp.first++;
			temp.second++;
			return temp;
	}
	oldIndex.second = oldIndex.first;
	return oldIndex;
}

KeyValueSize NodeState256::DecrementIndex(KeyValueSize oldIndex) {
	std::cout << "first: " << oldIndex.first << " second: " << oldIndex.second << "\n";
	while (!GetChild()[--oldIndex.first]);
	oldIndex.second = oldIndex.first;
	std::cout << "first: " << oldIndex.first << " second: " << oldIndex.second << "\n";
	return oldIndex;
}

