/*
 * NodeState.hpp
 *
 *  Created on: Mar 3, 2015
 *      Author: dinesh
 */

#ifndef NODESTATE_HPP_
#define NODESTATE_HPP_

#include "Node.hpp"
#include <iostream>
#include <vector>
#include <cstdint>
#include <memory>
#include <iterator>
#include <sstream>
#include <limits>
#include <utility>

typedef std::vector<std::uint8_t> KeyArrayType;
//typedef std::vector<std::unique_ptr<Node>> ChildArrayType;
typedef std::vector<Node*> ChildArrayType;
typedef std::uint8_t KeyType;
typedef std::uint32_t KeyLenType;
typedef Node* ChildType;
typedef std::pair<KeyType, ChildType*> KeyValuePair;
typedef std::pair<size_t, size_t> KeyValueSize;
typedef std::unique_ptr<Node> ConstructInternalNode_ptr;
typedef KeyArrayType::iterator KeyIterator;
typedef ChildArrayType::iterator ChildIterator;

class NodeState {

public:
	bool DeleteNode = false;
	NodeState();
	virtual ~NodeState();
	virtual KeyValueSize Size(std::uint8_t startPos) const;
	virtual KeyValueSize Size() const = 0;
	virtual NodeState* Insert(KeyType key, ChildType child);
	virtual ChildType* Search(KeyType key) = 0;
	virtual NodeState* Delete(KeyType key) = 0;
	virtual void IncrementSize() = 0;
	virtual void DecrementSize() = 0;
	ChildType GetFirstChild();
	ChildType GetLastChild();
	ChildType GetNextChild(KeyValueSize index);
	ChildType GetPrevChild(KeyValueSize index);
	virtual void UpdateParentIndex();
	KeyValuePair GetFirstKeyValuePair();
	class NodeIterator: std::iterator<std::random_access_iterator_tag,
			KeyValuePair> {
	public:
		NodeIterator(NodeState* NodeState_ptr_par, KeyValueSize Index_par) :
				State_ptr(NodeState_ptr_par), Index(Index_par) {
			if (State_ptr && Index > State_ptr->Size()) {
				throw std::runtime_error("Invalid iterator access");
			}
		}

		virtual ~NodeIterator() {
		}
		;

		virtual NodeIterator& operator =(const NodeIterator& Other) {
			State_ptr = Other.State_ptr;
			Index = Other.Index;
			return *this;
		}

		virtual KeyValuePair operator *() const {
			if (!State_ptr) {
				throw std::runtime_error("Dereferenced a null pointer for Keys");
			}
			if (Index > State_ptr->Size()) {
				throw std::runtime_error("Dereferenced an out of bounds iterator");
			}
			return State_ptr->GetValue(Index);
		}
		virtual operator bool() const {
			if (!State_ptr)
				return false;
			return true;
		}
		virtual bool operator ==(const NodeIterator& Other) const {
			if (State_ptr == Other.State_ptr && Index == Other.Index)
				return true;
			return false;
		}
		virtual bool operator !=(const NodeIterator& other) const {
			if (*this == other)
				return false;
			return true;
		}
		virtual NodeIterator& operator ++() {
			Index = State_ptr->IncrementIndex(Index);
			if (Index > State_ptr->Size()) {
				std::cout << "Index: (" << Index.first << " , " << Index.second <<
						  " ) Size: (" << State_ptr->Size().first << " , " <<
						  State_ptr->Size().second << " ) \n";
				throw std::runtime_error("Out of bounds iterator in ++");
			}
			return *this;
		}

		virtual NodeIterator operator ++(int) {
			NodeIterator Copy(*this);
			++(*this);
			return Copy;
		}
		virtual NodeIterator& operator --() {
			if (Index == State_ptr->Size(0))
				throw std::runtime_error("Out of bounds iterator in --");
			Index = State_ptr->DecrementIndex(Index);
			return *this;
		}

		virtual NodeIterator operator --(int) {
			NodeIterator Copy(*this);
			--(*this);
			return Copy;
		}
		virtual NodeIterator& Insert(KeyValuePair pair) {
			if (!State_ptr)
				throw std::runtime_error("Dereferencing a null pointer");
			if (this->Index < std::make_pair<size_t,size_t>(0,0)
					&& this->Index > State_ptr->Size())
				throw std::runtime_error("Out of bounds Iterator");
			State_ptr->InsertElements(pair, Index);
			State_ptr->IncrementSize();
			std::cout << "setting parent index: ( " << Index.first << " , " << Index.second << " ) \n";
			(*pair.second)->SetParentIndex(Index);
			return *this;
		}
		virtual KeyValuePair operator [](KeyValueSize offset) const {
			if (!State_ptr)
				throw std::runtime_error("Tried to dereference a null pointer");
			KeyValueSize index;
			if (offset < std::make_pair<size_t ,size_t>(0,0) ) {
				// check if Index + offset >= 0
				if (std::make_pair<size_t,size_t>(-1*offset.first, -1*offset.second) > Index ) {
					throw std::runtime_error("Out of bounds iterator");
				}
				// convert offset to positive before we convert it to size_t
				index.first = Index.first - (-1 * offset.first);
				index.second = Index.second - (-1 * offset.second);
				return (State_ptr->GetValue(index));
			}
			index.first = Index.first + offset.first;
			index.second = Index.second + offset.second;
			if (index >= State_ptr->Size()) {
				throw std::runtime_error("Out of bounds iterator");
			}
			return State_ptr->GetValue(index);
		}
		virtual KeyValueSize getIndex() const{
			return Index;
		}
	protected:
		NodeState* State_ptr;
		KeyValueSize Index;

	};

	virtual NodeIterator begin() const {
		return NodeIterator((NodeState*) this, Size(0));
	}
	virtual NodeIterator end() const {
		return NodeIterator((NodeState*) this, Size());
	}
protected:
	virtual KeyArrayType& GetKeys() = 0;
	virtual ChildArrayType& GetChild() = 0;
	virtual KeyValuePair GetValue(KeyValueSize Index);
	virtual KeyValueSize IncrementIndex(KeyValueSize oldIndex);
	virtual KeyValueSize DecrementIndex(KeyValueSize oldIndex);
	virtual void InsertElements(KeyValuePair& inPair, KeyValueSize& Index);
};

class NodeState4: public NodeState {
public:
	NodeState4();
	NodeState4(NodeState& oldState);
	virtual ~NodeState4();
	virtual KeyValueSize Size() const;
	virtual NodeState* Insert(KeyType key, ChildType child);
	virtual ChildType* Search(KeyType key);
	virtual NodeState* Delete(KeyType key);
	virtual void IncrementSize();
	virtual void DecrementSize();
private:
	KeyArrayType Keys;
	ChildArrayType Children;
	size_t length;
	static const uint8_t Max_Size = 4;
	static const uint8_t Min_Size = 1;
protected:
	virtual KeyArrayType& GetKeys();
	virtual ChildArrayType& GetChild();
};

class NodeState16: public NodeState {
public:
	NodeState16(NodeState& oldState);
	virtual ~NodeState16();
	virtual KeyValueSize Size() const;
	virtual NodeState* Insert(KeyType key, ChildType child);
	virtual ChildType* Search(KeyType key);
	virtual NodeState* Delete(KeyType key);
	virtual void IncrementSize();
	virtual void DecrementSize();
private:
	KeyArrayType Keys;
	ChildArrayType Children;
	size_t length;
	static const uint8_t Max_Size = 16;
	static const uint8_t Min_Size = 3;
protected:
	virtual KeyArrayType& GetKeys();
	virtual ChildArrayType& GetChild();
};

class NodeState48: public NodeState {
public:
	NodeState48(NodeState& oldState);
	virtual ~NodeState48();
	virtual KeyValueSize Size(std::uint8_t startPos) const;
	virtual KeyValueSize Size() const;
	virtual NodeState* Insert(KeyType key, ChildType child);
	virtual ChildType* Search(KeyType key);
	virtual NodeState* Delete(KeyType key);
	virtual void IncrementSize();
	virtual void DecrementSize();
private:
	KeyArrayType Keys;
	ChildArrayType Children;
	size_t childLength;
	size_t keyLength;
	static const size_t Key_Size = 256;
	static const size_t Child_Size = 48;
	static const uint8_t Min_Size = 12;
protected:
	virtual KeyArrayType& GetKeys();
	virtual ChildArrayType& GetChild();
	virtual KeyValuePair GetValue(KeyValueSize Index);
	virtual KeyValueSize IncrementIndex(KeyValueSize oldIndex);
	virtual KeyValueSize DecrementIndex(KeyValueSize oldIndex);
};

class NodeState256: public NodeState {
public:
	NodeState256(NodeState& oldState);
	virtual ~NodeState256();
	virtual KeyValueSize Size(std::uint8_t startPos) const;
	virtual KeyValueSize Size() const;
	virtual NodeState* Insert(KeyType key, ChildType child);
	virtual ChildType* Search(KeyType key);
	virtual NodeState* Delete(KeyType key);
	virtual void IncrementSize();
	virtual void DecrementSize();
private:
	KeyArrayType Keys;
	ChildArrayType Children;
	size_t length;
	size_t MaxIndexSeen;
	static const size_t Max_Size = 256;
	static const uint8_t Min_Size = 37;
protected:
	virtual KeyArrayType& GetKeys();
	virtual ChildArrayType& GetChild();
	virtual KeyValuePair GetValue(KeyValueSize Index);
	virtual KeyValueSize IncrementIndex(KeyValueSize oldIndex);
	virtual KeyValueSize DecrementIndex(KeyValueSize oldIndex);
};
#endif /* NODESTATE_HPP_ */
