//
//  CommonTypes.h
//  SDM
//
//  Created by Kurt Ehlert on 6/21/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef SDM_CommonTypes_h
#define SDM_CommonTypes_h
#include <stack>
#include <vector>
#include <boost/dynamic_bitset.hpp>

typedef std::stack<uint64_t, std::vector<uint64_t> > PropensitiesToUpdate_stack_type;
typedef boost::dynamic_bitset<> LazyUpdateFlags_type;

#endif
