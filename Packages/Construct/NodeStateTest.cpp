/*
 * NodeStateTest.cpp
 *
 *  Created on: Mar 4, 2015
 *      Author: dinesh
 */


#include <iostream>
#include "NodeState.hpp"
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <string>


TEST(NodeState, Initialization) {
	auto state = new std::make_unique<NodeState>();
	ASSERT_EQ(state4, state->currentState);
}

TEST(NodeState, IncrementingToNode16) {
	auto state = new std::make_unique<NodeState>();
	ASSERT_EQ(state4, state->currentState);
	// now increment by adding more keys to the node
	// and changing it to the next type

}

TEST(NodeState, IncrementingToNode48) {

}

TEST(NodeState, IncrementingToNode256) {

}

TEST(NodeState, DecrementingToNode48) {

}

TEST(NodeState, DecrementingToNode16) {

}

TEST(NodeState, DecrementingToNode4) {

}

