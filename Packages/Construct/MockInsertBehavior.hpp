/*
 * MockInsertBehavior.hpp
 *
 *  Created on: Mar 5, 2015
 *      Author: dinesh
 */

#ifndef MOCKINSERTBEHAVIOR_HPP_
#define MOCKINSERTBEHAVIOR_HPP_

#include "gmock/gmock.h"
#include "InsertBehavior.hpp"


class MockInsertBehavior: public InsertBehavior {
public:
	MockInsertBehavior();
	virtual ~MockInsertBehavior();
	virtual MOCK_METHOD3(Insert, void(NodeState_ptr state , uint8_t key,
			ConstructNode_ptr child));
};
/*
class MockInsertNode4: public MockInsertBehavior {
public:
	MockInsertNode4() {};
	~MockInsertNode4() {};
	virtual MOCK_METHOD3(Insert, void(NodeState_ptr state , uint8_t key,
				ConstructNode_ptr child));
};

class MockInsertNode16: public MockInsertBehavior {
public:
	MockInsertNode16() {};
	~MockInsertNode16() {};
	virtual MOCK_METHOD3(Insert, void(NodeState_ptr state , uint8_t key,
				ConstructNode_ptr child));
};

class MockInsertNode48: public MockInsertBehavior {
public:
	MockInsertNode48() {};
	~MockInsertNode48() {};
	virtual MOCK_METHOD3(Insert, void(NodeState_ptr state , uint8_t key,
				ConstructNode_ptr child));
};

class MockInsertNode256: public MockInsertBehavior {
public:
	MockInsertNode256() {};
	~MockInsertNode256() {};
	virtual MOCK_METHOD3(Insert, void(NodeState_ptr state , uint8_t key,
				ConstructNode_ptr child));
};
*/
#endif /* MOCKINSERTBEHAVIOR_HPP_ */
