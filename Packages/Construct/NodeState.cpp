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

KeyValueSize NodeState::Size(uint8_t startPos) const {
	return std::make_pair(startPos, startPos);
}

NodeState* NodeState::Insert(KeyType key, KeyLenType keyLen, ChildType child) {
	int pos = 0;
	KeyValuePair pair;
	auto it = this->begin();
	for (; it != this->end(); it++) {
		pair = *it;
		if (key < pair.first)
			break;
	}
	auto inPair = std::make_pair(key, child);
	it.Insert(inPair);
	return this;
}

KeyValuePair NodeState::GetValue(KeyValueSize Index) {
	return std::make_pair(this->GetKeys()[Index.first],
			this->GetChild()[Index.second].get());
}

KeyValueSize NodeState::IncrementIndex(KeyValueSize oldIndex) {
	++oldIndex.first;
	++oldIndex.second;
	return oldIndex;
}

KeyValueSize NodeState::DecrementIndex(KeyValueSize oldIndex) {
	++oldIndex.first;
	++oldIndex.second;
	return oldIndex;
}

void NodeState::InsertElements(KeyValuePair& inPair, KeyValueSize& Index) {
	auto keyIt = this->GetKeys().begin() + Index.first;
	auto childIt = this->GetChild().begin() + Index.second;
	auto resultKeyIt = this->GetKeys().emplace(keyIt, inPair.first);
	auto resultChildIt = this->GetChild().emplace(childIt, inPair.second);
}

/* This Constructor is called when the ConstructInternalNode is
 *  first initialized.
 */
NodeState4::NodeState4() :
	Keys(Max_Size), Children(Max_Size), length(0) {
}

NodeState4::~NodeState4() {
}

KeyArrayType& NodeState4::GetKeys() {
	return Keys;
}

ChildArrayType& NodeState4::GetChild() {
	return Children;
}

KeyValueSize NodeState4::Size() const {
	return std::make_pair(length, length);
}

void NodeState4::IncrementSize() {
	length++;
}

NodeState* NodeState4::Insert(KeyType key, KeyLenType keyLen, ChildType child) {
	if (length < Max_Size) {
		NodeState::Insert(key, keyLen, child);
		return this;
	} else {
		auto newState = new NodeState16(*this);
		newState->Insert(key, keyLen, child);
		return newState;
	}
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

KeyValueSize NodeState16::Size() const {
	return std::make_pair(length, length);
}

void NodeState16::IncrementSize() {
	length++;
}

NodeState* NodeState16::Insert(KeyType key, KeyLenType keyLen, ChildType child) {
	if (length < Max_Size) {
		NodeState::Insert(key, keyLen, child);
		return this;
	} else {
		std::cout << "Incrementing to NodeState48\n";
		auto newState = new NodeState48(*this);
		newState->Insert(key, keyLen, child);
		return newState;
	}
}

NodeState48::NodeState48(NodeState& oldState) :
	Keys(Key_Size, 48), Children(Child_Size, nullptr), childLength(0), keyLength(0) {
	auto it = oldState.begin();
	for (; it != oldState.end(); it++) {
		KeyValuePair pair = *it;
		std::cout << "in constructor, key: " << pair.first << " child: "
				<< pair.second << std::endl;
		this->Insert(pair.first, 0, pair.second);
	}
	std::cout << "After constructor \n";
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
	std::cout << "returning startPos: ( " << key_pos << " , " << child_pos << " )\n";
	return std::make_pair((size_t)key_pos, (size_t) child_pos);
}

KeyValueSize NodeState48::Size() const {
	//std::cout << "keyLength: " << keyLength << " childLength: " << childLength << std::endl;;
	return std::make_pair((size_t) keyLength, (size_t) childLength);
}

void NodeState48::IncrementSize() {
	std::cout << "Incrementing childLength " << childLength;
	++childLength;
	std::cout << " to " << childLength << std::endl;

}

NodeState* NodeState48::Insert(KeyType key, KeyLenType keyLen, ChildType child) {
	if (childLength < Child_Size) {
		int pos;
		if ((pos = this->GetKeys()[key]) == 48) {
			std::cout
					<< "InsertNode48, Adding the element " << key << " for the first time\n";
			auto it = this->GetChild().begin();
			pos = 0;
			for (; it != this->GetChild().end(); it++) {
				pos++;
				if (*it == nullptr) {
					std::cout << "pos: " << pos << std::endl;
					break;
				}

			}
			this->GetKeys()[key] = pos-1;
		}
		this->GetChild()[pos-1] = std::move(std::make_shared<ConstructInternalNode>(*child));
		this->IncrementSize();
		return this;
	}
}

KeyValuePair NodeState48::GetValue(KeyValueSize Index) {
	auto pair = std::make_pair(Index.first,
			this->GetChild()[Index.second].get());
	return pair;
}

KeyValueSize NodeState48::IncrementIndex(KeyValueSize oldIndex) {
	int pos;
	while ((pos = GetKeys()[oldIndex.first++]) == 48);
	std::cout << "keyIndex: " << oldIndex.first << " childIndex: " << GetKeys()[oldIndex.first] << std::endl;
	oldIndex.second = GetKeys()[oldIndex.first];
	keyLength = (oldIndex.first > keyLength) ? oldIndex.first:keyLength;
	return oldIndex;
}

KeyValueSize NodeState48::DecrementIndex(KeyValueSize oldIndex) {
	oldIndex.first--;
	oldIndex.second--;
	return oldIndex;
}
