//
//  main.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.

#define BOOST_TEST_MODULE SDM_Test
#include <iostream>
#include <Simulator.h>
#include <boost/test/unit_test.hpp>

BOOST_AUTO_TEST_CASE(Default_Constructor) {
    Simulator Sim;
    
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Stop());
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Current());
    
    BOOST_CHECK(Sim.Get_Actions_Container().empty());
    BOOST_CHECK(Sim.Get_Parts_Container().empty());
}


struct SDM_Initialize_Fixture {
    public:
        SDM_Initialize_Fixture() {}

        ~SDM_Initialize_Fixture() {}
    
        Simulator Sim;
        Evolvix_Parsed_Model Parsed_Model;
};


//all of the following instances of BOOST_AUTO_TEST_CASE use the SDM_Basic_Test_Fixture until BOOST_AUTO_TEST_SUITE_END()
BOOST_FIXTURE_TEST_SUITE(Simulator_Test_Suite, SDM_Initialize_Fixture)


BOOST_AUTO_TEST_CASE(Initialize_Null_Model) {
    Sim.Initialize(Parsed_Model);
    
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Stop());
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Current());
    
    BOOST_CHECK(Sim.Get_Actions_Container().empty());
    BOOST_CHECK(Sim.Get_Parts_Container().empty());
}

BOOST_AUTO_TEST_CASE(One_Part_Nothing_Else) {
    Parsed_Model.Parts.inser
}

/*
BOOST_AUTO_TEST_CASE(Initialize_Small_Model_Test) {
    //test small model
}

BOOST_AUTO_TEST_CASE(Initialize_Large_Model_Test) {
    //test large model
}


//we assume all the Part, Link, and Action IDs are valid by the time they get to SDM's 
//initialize method.  The Evolvix Parser should guarantee it.
BOOST_AUTO_TEST_CASE(Initialize_Invalid_Model_Test_1) {
    
}

BOOST_AUTO_TEST_CASE(Initialize_Invalid_Model_Test_2) {
    
}

BOOST_AUTO_TEST_CASE(Initialize_Invalid_Model_Test_3) {
    
}
*/

//test other stuff in Simulator

BOOST_AUTO_TEST_SUITE_END()
