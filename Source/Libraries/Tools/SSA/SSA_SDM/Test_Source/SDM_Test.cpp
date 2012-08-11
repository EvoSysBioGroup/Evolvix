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

struct SDM_Basic_Test_Fixture {
    public:
        SDM_Basic_Test_Fixture() {}

        ~SDM_Basic_Test_Fixture() {}
    
        Simulator Sim;
};

//all of the following instances of BOOST_AUTO_TEST_CASE use the SDM_Basic_Test_Fixture until BOOST_AUTO_TEST_SUITE_END()
BOOST_FIXTURE_TEST_SUITE(Simulator_Test_Suite, SDM_Basic_Test_Fixture)

BOOST_AUTO_TEST_CASE(Default_Constructor_Test) {
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Stop());
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Current());
    
    //the actions and parts containers should be empty
    BOOST_CHECK(Sim.Get_Actions_Container().empty());
    BOOST_CHECK(Sim.Get_Parts_Container().empty());
}

BOOST_AUTO_TEST_CASE(Initialize_Null_Model_Test) {
    Evolvix_Parsed_Model Parsed_Model;
    //BOOST_CHECK_THROW(Sim.Initialize(Parsed_Model), SDM_Exception_Initialize);
    
    try {
        Sim.Initialize(Parsed_Model);
    } catch (SDM_Exception_Initialize& Initialize_Exception) {
        std::cout << std::endl << std::endl <<  Initialize_Exception.what() << std::endl << std::endl;
    }
    
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Stop());
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Current());
    
    //the actions and parts containers should be empty
    BOOST_CHECK(Sim.Get_Actions_Container().empty());
    BOOST_CHECK(Sim.Get_Parts_Container().empty());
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
