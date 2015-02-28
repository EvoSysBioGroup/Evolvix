/*
 * ConstructInternalNode.hpp
 *
 *  Created on: Mar 4, 2015
 *      Author: dinesh
 */

#ifndef CONSTRUCTINTERNALNODE_HPP_
#define CONSTRUCTINTERNALNODE_HPP_

#include "Construct.hpp"

typedef std::unique_ptr<NodeState> NodeState_ptr;
typedef std::shared_ptr<ConstructInternalNode>  ConstructNode_ptr;

class ConstructInternalNode {
public:
	ConstructInternalNode();
	virtual ~ConstructInternalNode();
	void Insert();
private:
	NodeState_ptr state;
	std::uint8_t NumberOfChildren;
	InsertBehavior InsertStretegy;
	ConstructNode_ptr ParentNode;
	void SetInsertStrategy(InsertBehavior& insertStrategy);
};











#endif /* CONSTRUCTINTERNALNODE_HPP_ */
