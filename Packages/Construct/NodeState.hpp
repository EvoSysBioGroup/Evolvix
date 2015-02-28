/*
 * NodeState.hpp
 *
 *  Created on: Mar 3, 2015
 *      Author: dinesh
 */

#ifndef NODESTATE_HPP_
#define NODESTATE_HPP_

#include "Construct.hpp"
typedef std::unique_ptr<ConstructInternalNode> ConstructNode_ptr;

typedef std::vector<std::uint8_t> KeyArrayType;
typedef std::vector< std::unique_ptr<ConstructInternalNode> > ChildArrayType;

typedef KeyArrayType::iterator KeyIterator;
typedef ChildArrayType::iterator ChildIterator;

class NodeState {
public:
	const std::uint8_t state4     = 0;
	const std::uint8_t state16    = 1;
	const std::uint8_t state48    = 2;
	const std::uint8_t state256   = 3;
	const std::uint8_t stateError = 255;

	std::uint8_t currentState;
	NodeState();
	NodeState(std::uint8_t state);
	std::uint8_t NextState(std::uint8_t nextSize);
	virtual ~NodeState();

	virtual KeyArrayType& getKeys() const;
	virtual ChildArrayType& getChild() const;
	void IncrementSize();
	void DecrementSize();
	std::uint8_t GetNodeSize() const;
private:
	std::uint8_t size;
};

class NodeState4: NodeState {
public:
	NodeState4();
	NodeState4::NodeState4(const NodeState& oldState);
	~NodeState4();

	virtual KeyArrayType& getKeys() const;
	virtual ChildArrayType& getChild() const;

private:
	KeyArrayType Key;
	ChildArrayType Child;
};

class NodeState16: NodeState {
public:
	NodeState16(const NodeState& oldState);
	~NodeState16();

	virtual KeyArrayType& getKeys() const;
	virtual ChildArrayType& getChild() const;

private:
	KeyArrayType Key;
	ChildArrayType Child;
};

class NodeState48: NodeState {
	NodeState48(const NodeState& oldState);
	~NodeState48();

	virtual KeyArrayType& getKeys() const;
	virtual ChildArrayType& getChild() const;

private:
	KeyArrayType Key;
	ChildArrayType Child;
};

class NodeState256: NodeState {
public:
	NodeState256(const NodeState& oldState);
	~NodeState256();

	virtual KeyArrayType& getKeys() const;
	virtual ChildArrayType& getChild() const;

private:
	ChildArrayType Child;
};
#endif /* NODESTATE_HPP_ */
