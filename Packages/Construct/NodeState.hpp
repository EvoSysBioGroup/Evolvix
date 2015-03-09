/*
 * NodeState.hpp
 *
 *  Created on: Mar 3, 2015
 *      Author: dinesh
 */

#ifndef NODESTATE_HPP_
#define NODESTATE_HPP_

#include "ConstructInternalNode.hpp"

#include <vector>
#include <cstdint>
#include <memory>
#include <iterator>
#include <sstream>
#include <limits>
#include <utility>

class ConstructInternalNode;

typedef std::vector<std::uint8_t> KeyArrayType;
typedef std::vector<std::shared_ptr<ConstructInternalNode> > ChildArrayType;
typedef std::uint8_t KeyType;
typedef std::uint32_t KeyLenType;
//typedef std::shared_ptr<ConstructInternalNode> ChildType;
typedef ConstructInternalNode* ChildType;
typedef std::pair<KeyType, ChildType> KeyValuePair;
typedef std::pair<size_t, size_t> KeyValueSize;

typedef KeyArrayType::iterator KeyIterator;
typedef ChildArrayType::iterator ChildIterator;

class NodeState {

public:
	NodeState();
	virtual ~NodeState();
	virtual KeyValueSize Size(std::uint8_t startPos) const;
	virtual KeyValueSize Size() const = 0;
	virtual void Insert(KeyType key, KeyLenType keyLen, ChildType child);
	virtual KeyArrayType& GetKeys() = 0;
	virtual ChildArrayType& GetChild() = 0;
	virtual void IncrementSize() = 0;

	class NodeIterator: std::iterator<std::random_access_iterator_tag,
			KeyValuePair> {
	public:
		NodeIterator(NodeState* NodeState_ptr_par, KeyValueSize Index_par) :
				NodeState_ptr(NodeState_ptr_par), Index(Index_par) {
			if (NodeState_ptr && Index > NodeState_ptr->Size()) {
				std::cout << "Invalid NodeIterator access: KeyIndex: "
						<< Index.first << " ChildIndex: " << Index.second
						<< std::endl;
			}
		}

		virtual ~NodeIterator() {
		}
		;

		virtual NodeIterator& operator =(const NodeIterator& Other) {
			NodeState_ptr = Other.NodeState_ptr;
			Index = Other.Index;
			return *this;
		}

		virtual KeyValuePair operator *() const {
			if (!NodeState_ptr) {
				std::cout << "Dereferenced a null pointer for Keys"
						<< std::endl;
			}
			if (Index > NodeState_ptr->Size()) {
				std::cout << "Dereferenced an out of bounds iterator"
						<< std::endl;
			}
			auto pair = std::make_pair(NodeState_ptr->GetKeys()[Index.first],
					NodeState_ptr->GetChild()[Index.second].get());
			return pair;
		}
		virtual operator bool() const {
			if (!NodeState_ptr)
				return false;
			return true;
		}
		virtual bool operator ==(const NodeIterator& Other) const {
			if (NodeState_ptr == Other.NodeState_ptr && Index == Other.Index)
				return true;
			return false;
		}
		virtual bool operator !=(const NodeIterator& other) const {
			if (*this == other)
				return false;
			return true;
		}
		virtual NodeIterator& operator ++() {
			++Index.first;
			++Index.second;
			if (Index > NodeState_ptr->Size())
				std::cout << "Out of bounds iterator" << std::endl;
			return *this;
		}

		virtual NodeIterator operator ++(int) {
			NodeIterator Copy(*this);
			++(*this);
			return Copy;
		}
		virtual NodeIterator& operator --() {
			if (Index == std::make_pair((size_t) 0, (size_t) 0))
				std::cout << "Out of bounds iterator" << std::endl;
			--Index.first;
			--Index.second;
			return *this;
		}

		virtual NodeIterator operator --(int) {
			NodeIterator Copy(*this);
			--(*this);
			return Copy;
		}
		virtual NodeIterator& Insert(KeyValuePair pair) {
			if (!NodeState_ptr)
				std::cout << "Dereferencing a null pointer" << std::endl;
			if (this->Index < std::make_pair((size_t) 0, (size_t) 0)
					&& this->Index > NodeState_ptr->Size())
				std::cout << "Out of bounds Iterator" << std::endl;
			auto keyIt = NodeState_ptr->GetKeys().begin() + Index.first;
			auto childIt = NodeState_ptr->GetChild().begin() + Index.second;
			auto resultKeyIt = NodeState_ptr->GetKeys().emplace(keyIt, pair.first);
			auto resultChildIt = NodeState_ptr->GetChild().emplace(childIt, pair.second);
			NodeState_ptr->IncrementSize();
			return *this;
		}
	private:
		NodeState* NodeState_ptr;
		KeyValueSize Index;

	};

	virtual NodeIterator begin() const {
		return NodeIterator((NodeState*)this, Size(0));
	}
	virtual NodeIterator end() const {
		return NodeIterator((NodeState*)this, Size());
	}

};

class NodeState4: public NodeState {
public:
	NodeState4();
	virtual ~NodeState4();
	virtual KeyArrayType& GetKeys();
	virtual ChildArrayType& GetChild();
	virtual KeyValueSize Size() const;
	virtual void Insert(KeyType key, KeyLenType keyLen, ChildType child);
	virtual void IncrementSize() ;
private:
	KeyArrayType Keys;
	ChildArrayType Children;
	size_t length;
	static const uint8_t Max_Size = 4;

};
#endif /* NODESTATE_HPP_ */
