/*
 * InsertBehavior.hpp
 *
 *  Created on: Feb 26, 2015
 *      Author: dinesh
 */

#ifndef INSERTBEHAVIOR_HPP_
#define INSERTBEHAVIOR_HPP_

#include "Construct.hpp"

typedef std::shared_ptr<ConstructInternalNode> ConstructNode_ptr;
typedef std::shared_ptr<std::shared_ptr<ConstructInternalNode>> ConstructNode_dptr;
typedef std::unique_ptr<NodeState> NodeState_ptr;

const uint8_t DefaultNodeSize = NodeType4;
const uint8_t NodeType48KeySize = 256;

class InsertBehavior {
public:
	InsertBehavior();
	virtual ~InsertBehavior();
	virtual void Insert(NodeState_ptr state, uint8_t key,
			ConstructNode_ptr child);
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
