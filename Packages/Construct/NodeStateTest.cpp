/*
 * NodeStateTest.cpp
 *
 *  Created on: Mar 4, 2015
 *      Author: dinesh
 */

#include "NodeState.hpp"
#include "ConstructInternalNode.hpp"
#include "gtest/gtest.h"


TEST(NodeState, InitializationAndNodeState4) {
	//auto state = std::make_shared<NodeState4>();
	NodeState* state = new NodeState4();
	ChildType child1 = new ConstructInternalNode(nullptr);
	std::cout << "Inserting key: b with value: " << child1 << std::endl;
	state = state->Insert('b', child1);
	ChildType child2 = new ConstructInternalNode(nullptr);
	state = state->Insert('a', child2);
	ChildType child3 = new ConstructInternalNode(nullptr);
	state = state->Insert('d', child3);
	ChildType child4 = new ConstructInternalNode(nullptr);
	state = state->Insert('c', child4);

	std::cout << "Now iterating through the vector:\n";
	for (auto it = state->begin(); it != state->end(); it++) {
		KeyValuePair pair = *it;
		std::cout << "Key: " << pair.first << " Child: " << pair.second << std::endl;
	}
}

TEST(NodeState, IncrementtoNodeState16) {
	NodeState* state = new NodeState4();
	ChildType child1 = new ConstructInternalNode(nullptr);
	state = state->Insert('b', child1);
	ChildType child2 = new ConstructInternalNode(nullptr);
	state = state->Insert('a', child2);
	ChildType child3 = new ConstructInternalNode(nullptr);
	state = state->Insert('d', child3);
	ChildType child4 = new ConstructInternalNode(nullptr);
	state = state->Insert('c', child4);

	std::cout << "Now iterating through the vector:\n";
	for (auto it = state->begin(); it != state->end(); it++) {
		KeyValuePair pair = *it;
		std::cout << "Key: " << pair.first << " Child: " << pair.second << std::endl;
	}

	std::cout << "Inserting a new element to increment the node to NodeState16\n";
	ChildType child5 = new ConstructInternalNode(nullptr);
	state = state->Insert('A', child5);

	std::cout << "Now iterating through the vector:\n";
		for (auto it = state->begin(); it != state->end(); it++) {
			KeyValuePair pair = *it;
			std::cout << "Key: " << pair.first << " Child: " << pair.second << std::endl;
		}
}



TEST(NodeState, IncrementtoNodeState48) {

	NodeState* state = new NodeState4();
	ChildType child1;
	KeyType key;
	for (int i = 0; i < 48 ; i++ ) {
		child1 = new ConstructInternalNode(nullptr);
		key = 'a' + i;
		std::cout << "Inserting key: " << key << " with value: " << child1 << std::endl;
		state = state->Insert(key, child1);
	}
	std::cout << "Now iterating through the vector\n";
	auto it = state->begin();

	for ( ; it != state->end(); it++) {
		KeyValuePair pair = *it;
		std::cout << "Key: " << pair.first << " Child: " << pair.second << std::endl;
	}

	std::cout << "Now iterating from the end\n";
	it = state->end();
	do {
		it--;
		KeyValuePair pair = *it;
		std::cout << "Key: " << pair.first << " Child: " << pair.second << std::endl;
	}while(it != state->begin());

}

TEST(NodeState, IncrementtoNodeState256) {

	NodeState* state = new NodeState4();
	ChildType child1;
	KeyType key;
	for (int i = 0; i < 256 ; i++ ) {
		child1 = new ConstructInternalNode(nullptr);
		key = i;
		std::cout << "Inserting key: " << (int)key << " with value: " << child1 << std::endl;
		state = state->Insert(key, child1);
	}
	std::cout << "Now iterating through the vector\n";
	auto it = state->begin();

	for ( ; it != state->end(); it++) {
		KeyValuePair pair = *it;
		std::cout << "Key: " << pair.first << " Child: " << pair.second << std::endl;
	}

	std::cout << "Now iterating from the end\n";
	it = state->end();
	do {
		it--;
		KeyValuePair pair = *it;
		std::cout << "Key: " << pair.first << " Child: " << pair.second << std::endl;
	}while(it != state->begin());

}
