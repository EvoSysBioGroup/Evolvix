/*
 * NodeStateTest.cpp
 *
 *  Created on: Mar 4, 2015
 *      Author: dinesh
 */

#include "NodeState.hpp"
#include "ConstructInternalNode.hpp"
#include "gtest/gtest.h"


TEST(NodeState, Initialization) {
	//auto state = std::make_shared<NodeState4>();
	NodeState4 state;
	ChildType child1 = new ConstructInternalNode;
	state.Insert('b', 1, child1);
	ChildType child2 = new ConstructInternalNode;
	state.Insert('a', 1, child2);
	ChildType child3 = new ConstructInternalNode;
	state.Insert('d', 1, child3);
	ChildType child4 = new ConstructInternalNode;
	state.Insert('c', 1, child4);

	std::cout << "Now iterating through the vector:\n";
	for (auto it = state.begin(); it != state.end(); it++) {
		KeyValuePair pair = *it;
		std::cout << "Key: " << pair.first << " Child: " << pair.second << std::endl;
	}
}


