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
typedef std::shared_ptr<Node> ChildType_Smart;
typedef Node* ChildType_ptr;
typedef std::vector<ChildType_Smart> ChildArrayType;
typedef std::uint8_t KeyType;
typedef std::uint32_t KeyLenType;
typedef std::pair<KeyType, ChildType_Smart&> KeyValuePair;
typedef std::pair<size_t, size_t> KeyValueSize;


class NodeState {

public:
	bool DeleteNode = false;

	NodeState();
	virtual ~NodeState();
	virtual KeyValueSize GetStartIndex() const;
	virtual KeyValueSize Size() const = 0;
	virtual NodeState& Insert(KeyType key, ChildType_ptr& child);
	virtual ChildType_Smart& Search(KeyType key) const = 0;
	virtual NodeState& Delete(KeyType key) = 0;
	virtual void IncrementSize() = 0;
	virtual void DecrementSize() = 0;
	ChildType_ptr GetFirstChild();
	ChildType_ptr GetLastChild();
	ChildType_ptr GetNextChild(KeyValueSize index);
	ChildType_ptr GetPrevChild(KeyValueSize index);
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
			if (Index == State_ptr->GetStartIndex())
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
		return NodeIterator((NodeState*) this, GetStartIndex());
	}
	virtual NodeIterator end() const {
		return NodeIterator((NodeState*) this, Size());
	}

protected:
	KeyArrayType Keys;
	ChildArrayType Children;

	virtual const KeyArrayType& GetKeys() const = 0;
	virtual const ChildArrayType& GetChild() const= 0;
	virtual const KeyValuePair GetValue(KeyValueSize Index) const;
	virtual KeyValueSize IncrementIndex(KeyValueSize oldIndex);
	virtual KeyValueSize DecrementIndex(KeyValueSize oldIndex);
	virtual void InsertElements(KeyValuePair& inPair, KeyValueSize& Index);
};

class NodeState4: public NodeState {

public:
	NodeState4();
	NodeState4(NodeState& oldState);
	virtual ~NodeState4();
	virtual KeyValueSize Size() const override;
	virtual NodeState& Insert(KeyType key, ChildType_ptr& child) override;
	virtual ChildType_Smart& Search(KeyType key) const override;
	virtual NodeState& Delete(KeyType key) override;
	virtual void IncrementSize() override;
	virtual void DecrementSize() override;

protected:
	virtual const KeyArrayType& GetKeys() const override;
	virtual const ChildArrayType& GetChild() const override ;

private:
	size_t length;
	static const uint8_t Max_Size = 4;
	static const uint8_t Min_Size = 1;
	void print();

};

class NodeState16: public NodeState {
public:
	NodeState16(NodeState& oldState);
	virtual ~NodeState16();
	virtual KeyValueSize Size() const;
	virtual NodeState& Insert(KeyType key, ChildType_ptr& child) override;
	virtual ChildType_Smart& Search(KeyType key) const override;
	virtual NodeState& Delete(KeyType key) override;
	virtual void IncrementSize() override;
	virtual void DecrementSize() override;

protected:
	virtual const KeyArrayType& GetKeys() const override;
	virtual const ChildArrayType& GetChild() const override ;

private:
	size_t length;
	static const uint8_t Max_Size = 16;
	static const uint8_t Min_Size = 3;
};

class NodeState48: public NodeState {
public:
	NodeState48(NodeState& oldState);
	virtual ~NodeState48();
	virtual KeyValueSize Size(std::uint8_t startPos) const;
	virtual KeyValueSize Size() const;
	virtual NodeState& Insert(KeyType key, ChildType_ptr& child) override;
	virtual ChildType_Smart& Search(KeyType key) const override;
	virtual NodeState& Delete(KeyType key) override;
	virtual void IncrementSize() override;
	virtual void DecrementSize() override;

protected:
	virtual const KeyArrayType& GetKeys() const override;
	virtual const ChildArrayType& GetChild() const override ;
	virtual const KeyValuePair GetValue(KeyValueSize Index) const override;
	virtual KeyValueSize IncrementIndex(KeyValueSize oldIndex) override;
	virtual KeyValueSize DecrementIndex(KeyValueSize oldIndex) override;

private:
	size_t childLength;
	size_t keyLength;
	static const size_t Key_Size = 256;
	static const size_t Child_Size = 48;
	static const uint8_t Min_Size = 12;
};

class NodeState256: public NodeState {
public:
	NodeState256(NodeState& oldState);
	virtual ~NodeState256();
	virtual KeyValueSize Size(std::uint8_t startPos) const;
	virtual KeyValueSize Size() const;
	virtual NodeState& Insert(KeyType key, ChildType_ptr& child) override;
	virtual ChildType_Smart& Search(KeyType key) const override;
	virtual NodeState& Delete(KeyType key) override;
	virtual void IncrementSize() override;
	virtual void DecrementSize() override;

protected:
	virtual const KeyArrayType& GetKeys() const override;
	virtual const ChildArrayType& GetChild() const override ;
	virtual const KeyValuePair GetValue(KeyValueSize Index) const override;
	virtual KeyValueSize IncrementIndex(KeyValueSize oldIndex) override;
	virtual KeyValueSize DecrementIndex(KeyValueSize oldIndex) override;

private:
	size_t length;
	size_t MaxIndexSeen;
	static const size_t Max_Size = 256;
	static const uint8_t Min_Size = 37;
};
#endif /* NODESTATE_HPP_ */
