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

BOOST_AUTO_TEST_CASE(Simulator_Default_Constructor) {
    Simulator Sim;
    
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Stop());
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Current());
    
    BOOST_CHECK(Sim.Get_Actions_Container().empty());
    BOOST_CHECK(Sim.Get_Parts_Container().empty());
}

BOOST_AUTO_TEST_CASE(Part_Default_Constructor) {
    Part part;
    
    BOOST_CHECK_EQUAL(-1, part.Get_PartID());
    BOOST_CHECK_EQUAL(0, part.Get_Counter());
}

BOOST_AUTO_TEST_CASE(Action_Default_Constructor) {
    Action action;
    
    BOOST_CHECK_EQUAL(-1, action.Get_ActionID());
    BOOST_CHECK_EQUAL(0, action.Get_Current_Propensity());
    BOOST_CHECK(action.Get_PartsAffected().empty());
    BOOST_CHECK(action.Get_Stoichiometry().empty());
    BOOST_CHECK(action.Get_DependentActions_ActionIDs().empty());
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

BOOST_AUTO_TEST_CASE(OnePartActionLink) {
    EvolvixModel__Part part(0);
    part.Count_Global_Current = 500;
    
    EvolvixModel__Action action;
    action.ActionID = 0;
    action.Law_MathFormula_AdaptedForThisAction = "2*3+1";
    
    //we test a positive stoichiometry sign in a different test
    EvolvixModel__Link_Action_To_Part link(0,0,0,-1,3);
    
    Evolvix_Parsed_Model Parsed_Model;
    Parsed_Model.Parts.insert(part);
    Parsed_Model.Actions.insert(action);
    Parsed_Model.Links_Action_To_Part.insert(link);
    
    Sim.Initialize(Parsed_Model);
    
    //Test the simulator
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Stop());
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Current());
    BOOST_CHECK_EQUAL(1, Sim.Get_Actions_Container().size());
    BOOST_CHECK_EQUAL(1, Sim.Get_Parts_Container().size());
    BOOST_CHECK(Sim.Get_PropensitiesToUpdate_ActionIDs().empty());
    BOOST_CHECK_EQUAL(7, Sim.Get_Total_Propensity());
    BOOST_CHECK_EQUAL(1, Sim.Get_SortedActionIDs().size());
    BOOST_CHECK_EQUAL(0, Sim.Get_SortedActionIDs()[0]);
    
    //Test the part
    Part& part_ref = *Sim.Get_Parts_Container()[0];
    BOOST_CHECK_EQUAL(0, part_ref.Get_PartID());
    BOOST_CHECK_EQUAL(500, part_ref.Get_Counter());
    
    //test the action
    Action& action_ref = *Sim.Get_Actions_Container()[0];
    BOOST_CHECK_EQUAL(0, action_ref.Get_ActionID());
    BOOST_CHECK_EQUAL(7, action_ref.Get_Current_Propensity());
    BOOST_CHECK_EQUAL(1, action_ref.Get_PartsAffected().size());
    BOOST_CHECK_EQUAL(Sim.Get_Parts_Container()[0], action_ref.Get_PartsAffected()[0]);
    BOOST_CHECK_EQUAL(1, action_ref.Get_Stoichiometry().size());
    BOOST_CHECK_EQUAL(-3, action_ref.Get_Stoichiometry()[0]);
    BOOST_CHECK_EQUAL(1, action_ref.Get_DependentActions_ActionIDs().size());
    BOOST_CHECK_EQUAL(0, action_ref.Get_DependentActions_ActionIDs()[0]);
    
    
    //test the clear function
    Sim.Clear();
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Stop());
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Current());
    BOOST_CHECK(Sim.Get_Actions_Container().empty());
    BOOST_CHECK(Sim.Get_Parts_Container().empty());
    BOOST_CHECK(Sim.Get_PropensitiesToUpdate_ActionIDs().empty());
    BOOST_CHECK_EQUAL(0, Sim.Get_Total_Propensity());
    BOOST_CHECK(Sim.Get_SortedActionIDs().empty());
}

BOOST_AUTO_TEST_CASE(ManyPartsActionsLinks) {
    //put some code here
}

BOOST_AUTO_TEST_SUITE_END()
