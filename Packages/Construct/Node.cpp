/*
 * InternalNode.cpp
 *
 *  Created on: Apr 13, 2015
 *      Author: dineshr
 */

#include "Node.hpp"

Node::Node() {}
Node::~Node() {}
// Operations in InternalNode
Node* Node::Put(KeyType key[], KeyLenType keyLength, uintptr_t value, size_t depth) {
	throw "Unsupported Operation for this node";
}
uintptr_t Node::Get(KeyType key[], KeyLenType keyLength,size_t depth) {
	throw "Unsupported Operation for this node";
}

Node* Node::Erase(KeyType key[], KeyLenType keyLength, size_t depth) {
	throw "Unsupported Operation for this node";
}

void Node::CompressSingleChildNode(KeyType& key , Node& node) {
	throw "Unsupported Operation for this node";
}

void Node::CopyPrefixToArray(KeyType* key) {
	throw " Unsupported Operation for this node";
}

void Node::SetPrefixNode(ConstructInternalTextNode* Prefix_in) {
	throw " Unsupported Operation for this node";
}

ConstructInternalTextNode* Node::GetPrefixNode() {
	throw " Unsupported Operation for this node";
}



void Node::Insert(KeyType key, Node* child) {
	throw "Unsupported Operation for this node";
}
Node* Node::Delete(KeyType key) {
	throw "Unsupported Operation for this node";
}
Node** Node::GetChild(KeyType key) {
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

Node* Node::GetFirstElement() {
	throw "Unsupported Operation for this node";
}
Node* Node::GetLastElement() {
	throw "Unsupported Operation for this node";
}

void Node::UpdateChildIndex() {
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
bool Node::Matches(KeyType* key, KeyLenType currentkeyLen) {
	std::cout << "invalid operation on node \n";
	throw "Unsupported Operation for this node";
}

void Node::Print() {
	throw " Unsupported operation for this node";
}
uintptr_t Node::GetValue() {
	throw "Unsupported Operation for this node";
}
// Common APIs for both InternalNode and LeafNode
Node* Node::GetPreviousInternalNode() {
	throw "Unsupported Operation for this node";
}
size_t Node::FindCommonPrefix(KeyType* key, KeyLenType currentKeylen) {
	throw "Unsupported Operation for this node";
}

bool Node::IsLeaf() {
	return false;
}

KeyValueSize Node::GetParentIndex() const {
	throw "Unsupported operation for this node";
}

void Node::SetParentIndex(KeyValueSize index) {
	throw "Unsupported operation for this node";
}

Node* Node::GetNextLeafNode(KeyValueSize index) {
	throw "Unsupported operation on this node";
}

Node* Node::GetNextElement() {
	std::cout << " get next element " << this << "\n";
	Node* prevNode = this->GetPreviousInternalNode();
	Node* nextNode =  prevNode->GetNextLeafNode(this->GetParentIndex());
	return nextNode;
}

Node* Node::GetPreviousElement() {
	std::cout << " get previous element " << this << "\n";
	Node* prevNode = this->GetPreviousInternalNode();
	Node* nextNode =  prevNode->GetPrevLeafNode(this->GetParentIndex());
	return nextNode;
}

Node* Node::getFirstChild() {
	throw "Unsupported operation on this node";
}

Node* Node::getLastChild() {
	throw "Unsupported operation on this node";
}

Node* Node::GetPrevLeafNode(KeyValueSize index) {
	throw "Unsupported operation on this node";
}
