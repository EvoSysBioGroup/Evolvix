/*
 * MockInsertBehavior.cpp
 *
 *  Created on: Mar 5, 2015
 *      Author: dinesh
 */

#include "MockInsertBehavior.hpp"

MockInsertBehavior::MockInsertBehavior() {
}

MockInsertBehavior::~MockInsertBehavior() {
}

void MockInsertNode4::Insert(NodeState_ptr state, std::uint8_t key,
		ConstructNode_ptr child) {
	int pos = 0;
	for (uint8_t nodeKey : state->getKeys()) {
		if (key < nodeKey)
			break;
		pos++;
	}
	auto keyIt = state->getKeys().begin() + pos;
	auto childIt = state->getChild().begin() + pos;

	auto resultKeyIt = state->getKeys().emplace(keyIt, { key });
	auto resultChildit = state->getChild().emplace(childIt, { child });

	state->IncrementSize();
}

void MockInsertNode16::Insert(NodeState_ptr state, std::uint8_t key,
		ConstructNode_ptr child) {
	__m128i cmp;

	// Compare the key to all 16 stored keys
	cmp = _mm_cmplt_epi8(_mm_set1_epi8(key),
			_mm_loadu_si128((__m128i *) state->getKeys()));

	// Use a mask to ignore children that don't exist
	unsigned mask = (1 << state->GetNodeSize()) - 1;
	unsigned bitfield = _mm_movemask_epi8(cmp) & mask;

	// Check if less than any
	unsigned idx;
	if (bitfield) {
		idx = __builtin_ctz(bitfield);
		auto keyIt = state->getKeys().begin() + idx;
		auto childIt = state->getChild().begin() + idx;
		auto resultKeyIt = state->getKeys().emplace(keyIt, { key });
		auto resultChildIt = state->getChild().emplace(childIt, { child });

	} else {
		auto resultKeyIt = state->getKeys().emplace_back(key);
		auto resultChildIt = state->getChild().emplace_back(child);
	}

	state->IncrementSize();
}

void MockInsertNode48::Insert(NodeState_ptr state, std::uint8_t key,
		ConstructNode_ptr child) {
	int pos = 0;
	ChildArrayType ChildArray = state->getChild();
	while (ChildArray[pos])
		pos++;
	ChildArray[pos] = child;
	state->getKeys()[key] = pos + 1;
	state->IncrementSize();
}

void MockInsertNode256::Insert(NodeState_ptr state, std::uint8_t key,
		ConstructNode_ptr child) {
	state->getChild()[key] = child;
	state->IncrementSize();
}
