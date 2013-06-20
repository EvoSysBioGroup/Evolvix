//
//  main.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.

#define BOOST_TEST_MODULE Worker_Test

#include <boost/test/unit_test.hpp>
#include "Evolvix_Headers/Model_Analyzer/DAE_IDAS_Dense/DAE_IDAS_Dense.hpp"
#include "Evolvix_Headers/Worker/Worker.hpp"

struct Coordinator {
public:
    Coordinator() {}
    
    ~Coordinator() {}
    Interface InterData;
    Worker Worker_DAE;
};

BOOST_FIXTURE_TEST_SUITE(Coordinator_Suite, Coordinator)

BOOST_AUTO_TEST_CASE(DAE) {
  //  Worker_DAE.Initialize();
  //  Worker_DAE.Start();
}

BOOST_AUTO_TEST_SUITE_END()
 