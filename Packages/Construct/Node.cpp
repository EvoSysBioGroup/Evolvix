/*
 * InternalNode.cpp
 *
 *  Created on: Apr 13, 2015
 *      Author: dineshr
 */

#include "Node.hpp"

Node::Node(NodeType type) : Type(type) {}
Node::~Node() {}
// Operations in InternalNode
void Node::Insert(KeyType key, Node* child) {
	throw "Unsupported Operation for this node";
}
void Node::Remove(KeyType key) {
	throw "Unsupported Operation for this node";
}
Node* Node::GetChild(KeyType key) {
	throw "Unsupported Operation for this node";
}
PrefixLenType Node::GetPrefixLength() {
	throw "Unsupported Operation for this node";
}
Node* Node::SplitPrefix(KeyType* key, KeyLenType currentkeylen, size_t commonPrefix) {
	throw "Unsupported Operation for this node";
}
size_t Node::GetChildrenCount() {
	throw "Unsupported Operation for this node";
}

// Operations in LeafNode
void Node::UpdateLeaf(size_t CommonPrefix) {
	throw "Unsupported Operation for this node";
}
void Node::UpdateLeaf(Node* prev_ptr) {
	throw "Unsupported Operation for this node";
}
Node* Node::UpgradeToNode(Node* newLeaf_ptr) {
	throw "Unsupported Operation for this node";
}
uintptr_t Node::UpdateValue(uintptr_t newValue) {
	throw "Unsupported Operation for this node";
}
//bool Node::Matches(KeyType* key, KeyLenType currentkeyLen) {
//	std::cout << "invalid operation on node \n";
//	throw "Unsupported Operation for this node";
//}
// Common APIs for both InternalNode and LeafNode
Node* Node::GetPreviousInternalNode() {
	throw "Unsupported Operation for this node";
}
size_t Node::FindCommonPrefix(KeyType* key, KeyLenType currentKeylen) {
	throw "Unsupported Operation for this node";
}

bool Node::IsLeaf() {
	return (this->Type == LeafNode) ? true : false ;
}
