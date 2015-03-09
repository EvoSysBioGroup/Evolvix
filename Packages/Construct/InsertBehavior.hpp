/*
 * InsertBehavior.hpp
 *
 *  Created on: Feb 26, 2015
 *      Author: dinesh
 */

#ifndef INSERTBEHAVIOR_HPP_
#define INSERTBEHAVIOR_HPP_

#include "ConstructInternalNode.hpp"
#include "NodeState.hpp"

#include <memory>

class ConstructInternalNode;
class NodeState;

typedef std::shared_ptr<ConstructInternalNode> ConstructNode_ptr;
typedef std::shared_ptr<std::shared_ptr<ConstructInternalNode>> ConstructNode_dptr;
typedef std::shared_ptr<NodeState> NodeState_ptr;

const uint16_t NodeType48KeySize = 256;

class InsertBehavior {
public:
	InsertBehavior();
	virtual ~InsertBehavior();
	virtual void Insert(NodeState_ptr state, uint8_t key,
			ConstructNode_ptr child) = 0;
};

class InsertNode4: InsertBehavior {
public:
	InsertNode4() {};
	~InsertNode4() {};
	virtual void Insert(NodeState_ptr state , uint8_t key,
			ConstructNode_ptr child);
};

class InsertNode16: InsertBehavior {
public:
	InsertNode16() {};
	~InsertNode16() {};
	virtual void Insert(NodeState_ptr state, uint8_t key,
			ConstructNode_ptr child);
};

class InsertNode48: InsertBehavior {
public:
	InsertNode48() {};
	~InsertNode48() {};
	virtual void Insert(NodeState_ptr state, uint8_t key,
			ConstructNode_ptr child);
};

class InsertNode256: InsertBehavior {
public:
	InsertNode256() {};
	~InsertNode256() {};
	virtual void Insert(NodeState_ptr state, uint8_t key,
			ConstructNode_ptr child);
};
#endif /* INSERTBEHAVIOR_HPP_ */
