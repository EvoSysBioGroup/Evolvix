//
//  main.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.

#define BOOST_TEST_MODULE SDM_Test
#include "Evolvix_Headers/Tools/ModelAnalyzers/SSA_SDM/Simulator.h"
#include "Evolvix_Headers/Tools/ModelAnalyzers/Defined_Propensity_Functions.h"
#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"
#include <boost/test/included/unit_test.hpp>

BOOST_AUTO_TEST_SUITE(DefaultConstructors_and_DefinedPropensityFunctions_Test_Suite)

BOOST_AUTO_TEST_CASE(Simulator_Default_Constructor) {
    Simulator Sim;
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Stop());
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Current());
    BOOST_CHECK_EQUAL(0, Sim.Get_Progress());
    BOOST_CHECK_EQUAL(0, Sim.Get_Total_Propensity());
    BOOST_CHECK(Sim.Get_Actions_Container().empty());
    BOOST_CHECK(Sim.Get_Parts_Container().empty());
    BOOST_CHECK(Sim.Get_PropensitiesToUpdate_ActionIDs().empty());
    BOOST_CHECK(Sim.Get_PropensitiesToUpdate_LazyUpdateFlags().empty());
    BOOST_CHECK(Sim.Get_SortedActionIDs().empty());
}

BOOST_AUTO_TEST_CASE(Part_Default_Constructor) {
    Part part;
    
    BOOST_CHECK_EQUAL(-1, part.Get_PartID());
    BOOST_CHECK_EQUAL(0, part.Get_Count());
}

BOOST_AUTO_TEST_CASE(Action_Default_Constructor) {
    Action action;
    
    BOOST_CHECK_EQUAL(-1, action.Get_ActionID());
    BOOST_CHECK_EQUAL(0, action.Get_Current_Propensity());
    BOOST_CHECK(action.Get_PartsAffected().empty());
    BOOST_CHECK(action.Get_Stoichiometry().empty());
    BOOST_CHECK(action.Get_DependentActions_ImmediateUpdate_ActionIDs().empty());
}

BOOST_AUTO_TEST_CASE(nCr_Function) {
    //nCr(some_number, 0) does not work, but it shouldn't be encountered
    
    BOOST_CHECK_EQUAL(0, nCr(0,1));
    BOOST_CHECK_EQUAL(1, nCr(1,1));
    BOOST_CHECK_EQUAL(0, nCr(2,3));
    BOOST_CHECK_EQUAL(3, nCr(3,2));
    BOOST_CHECK_EQUAL(252, nCr(10,5));
    BOOST_CHECK_EQUAL(100, nCr(100,1));
    BOOST_CHECK_EQUAL(17310309456440, nCr(100,10));
    BOOST_CHECK_EQUAL(1, nCr(4,4));
}

BOOST_AUTO_TEST_SUITE_END()


struct SDM_Initialize_Fixture {
    public:
        SDM_Initialize_Fixture() {}

        ~SDM_Initialize_Fixture() {}
    
        Simulator Sim;
        Evolvix_Internal_Representation Parsed_Model;
};
 
BOOST_FIXTURE_TEST_SUITE(SDM_Initialize_Test_Suite, SDM_Initialize_Fixture)

BOOST_AUTO_TEST_CASE(OnePartActionLink) {
    EvolvixModel__Part part(0);
    part.Count_Global_Current = 500;
    part.Part_UserName = "H20";
    
    EvolvixModel__Action action;
    action.ActionID = 0;
    action.Law_MathFormula_AdaptedForThisAction = "H20*2";
    
    //we test a positive stoichiometry sign in a different test
    EvolvixModel__Link_Action_To_Part link(0,0,0,-1,3);
    
    Evolvix_Internal_Representation Parsed_Model;
    Parsed_Model.Parts.insert(part);
    Parsed_Model.Actions.insert(action);
    Parsed_Model.Links_Action_To_Part.insert(link);
    
    Sim.Initialize(Parsed_Model);

    //Test the part
    Part& part_ref = *Sim.Get_Parts_Container()[0];
    BOOST_CHECK_EQUAL(0, part_ref.Get_PartID());
    BOOST_CHECK_EQUAL(500, part_ref.Get_Count());
    
    //test the action
    Action& action_ref = *Sim.Get_Actions_Container()[0];
    BOOST_CHECK_EQUAL(0, action_ref.Get_ActionID());
    BOOST_CHECK_EQUAL(part.Count_Global_Current*2, action_ref.Get_Current_Propensity());
    BOOST_CHECK_EQUAL(1, action_ref.Get_PartsAffected().size());
    BOOST_CHECK_EQUAL(Sim.Get_Parts_Container()[0], action_ref.Get_PartsAffected()[0]);
    BOOST_CHECK_EQUAL(1, action_ref.Get_Stoichiometry().size());
    BOOST_CHECK_EQUAL(-3, action_ref.Get_Stoichiometry()[0]);
    BOOST_CHECK_EQUAL(1, action_ref.Get_DependentActions_ImmediateUpdate_ActionIDs().size());
    BOOST_CHECK_EQUAL(0, action_ref.Get_DependentActions_ImmediateUpdate_ActionIDs()[0]);
    
    //Test the simulator
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Stop());
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Current());
    BOOST_CHECK_EQUAL(0, Sim.Get_Progress());
    Sim.Set_Time_Current(20);
    Sim.Set_Time_Stop(100);
    BOOST_CHECK_EQUAL(.2, Sim.Get_Progress());
    BOOST_CHECK_EQUAL(1, Sim.Get_Actions_Container().size());
    BOOST_CHECK_EQUAL(1, Sim.Get_Parts_Container().size());
    BOOST_CHECK(Sim.Get_PropensitiesToUpdate_ActionIDs().empty());
    BOOST_CHECK_EQUAL(part.Count_Global_Current*2, Sim.Get_Total_Propensity());
    BOOST_CHECK_EQUAL(1, Sim.Get_SortedActionIDs().size());
    BOOST_CHECK_EQUAL(0, Sim.Get_SortedActionIDs()[0]);
    BOOST_CHECK_EQUAL(500, Sim.Get_Part_Count(0));
    
    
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
    //Initialize 10 parts
    
    EvolvixModel__Part part0(0);
    size_t Num_Ribosomes = 5;
    part0.Count_Global_Current = Num_Ribosomes;
    part0.Part_UserName = "Ribosome";
    
    EvolvixModel__Part part1(1);
    size_t Num_H2O = 10;
    part1.Count_Global_Current = Num_H2O;
    part1.Part_UserName = "H2O";
    
    EvolvixModel__Part part2(2);
    size_t Num_ATP = 15;
    part2.Count_Global_Current = Num_ATP;
    part2.Part_UserName = "ATP";
    
    EvolvixModel__Part part3(3);
    size_t Num_NADH = 20;
    part3.Count_Global_Current = Num_NADH;
    part3.Part_UserName = "NADH";
    
    EvolvixModel__Part part4(4);
    size_t Num_RNAase = 25;
    part4.Count_Global_Current = Num_RNAase;
    part4.Part_UserName = "RNAase";
    
    EvolvixModel__Part part5(5);
    size_t Num_DNAase = 30;
    part5.Count_Global_Current = Num_DNAase;
    part5.Part_UserName = "DNAase";
    
    EvolvixModel__Part part6(6);
    size_t Num_Gene1 = 35;
    part6.Count_Global_Current = Num_Gene1;
    part6.Part_UserName = "Gene1";
    
    EvolvixModel__Part part7(7);
    size_t Num_Gene2 = 40;
    part7.Count_Global_Current = Num_Gene2;
    part7.Part_UserName = "Gene2";
    
    EvolvixModel__Part part8(8);
    size_t Num_mRNA1 = 45;
    part8.Count_Global_Current = Num_mRNA1;
    part8.Part_UserName = "mRNA1";
    
    EvolvixModel__Part part9(9);
    size_t Num_mRNA2 = 50;
    part9.Count_Global_Current = Num_mRNA2;
    part9.Part_UserName = "mRNA2";
    
    std::vector<EvolvixModel__Part> EvolvixModel__Parts_Container;
    EvolvixModel__Parts_Container.push_back(part0);
    EvolvixModel__Parts_Container.push_back(part1);
    EvolvixModel__Parts_Container.push_back(part2);
    EvolvixModel__Parts_Container.push_back(part3);
    EvolvixModel__Parts_Container.push_back(part4);
    EvolvixModel__Parts_Container.push_back(part5);
    EvolvixModel__Parts_Container.push_back(part6);
    EvolvixModel__Parts_Container.push_back(part7);
    EvolvixModel__Parts_Container.push_back(part8);
    EvolvixModel__Parts_Container.push_back(part9);
    
    
    //Initialize 10 actions
    EvolvixModel__Action action0;
    action0.ActionID = 0;
    action0.Law_MathFormula_AdaptedForThisAction = "nCr(RNAase,2)";
    
    EvolvixModel__Action action1;
    action1.ActionID = 1;
    action1.Law_MathFormula_AdaptedForThisAction = "nCr(H2O,1)";
    
    EvolvixModel__Action action2;
    action2.ActionID = 2;
    action2.Law_MathFormula_AdaptedForThisAction = "nCr(H2O,1)*nCr(ATP,1)";
    
    EvolvixModel__Action action3;
    action3.ActionID = 3;
    action3.Law_MathFormula_AdaptedForThisAction = "nCr(NADH,1)*nCr(H2O,2)";
    
    EvolvixModel__Action action4;
    action4.ActionID = 4;
    action4.Law_MathFormula_AdaptedForThisAction = "0.15";
    
    EvolvixModel__Action action5;
    action5.ActionID = 5;
    action5.Law_MathFormula_AdaptedForThisAction = "nCr(Gene1,2)*nCr(Gene2,4)*nCr(NADH,7)";
    
    EvolvixModel__Action action6;
    action6.ActionID = 6;
    action6.Law_MathFormula_AdaptedForThisAction = "nCr(H2O,2)*nCr(Gene1,1)";
    
    EvolvixModel__Action action7;
    action7.ActionID = 7;
    action7.Law_MathFormula_AdaptedForThisAction = "nCr(RNAase,1)*nCr(DNAase,3)";
    
    EvolvixModel__Action action8;
    action8.ActionID = 8;
    action8.Law_MathFormula_AdaptedForThisAction = "nCr(mRNA1,4)*nCr(Gene2,3)";
    
    EvolvixModel__Action action9;
    action9.ActionID = 9;
    action9.Law_MathFormula_AdaptedForThisAction = "nCr(Ribosome,2)*nCr(ATP,1)";
    
    std::vector<EvolvixModel__Action> EvolvixModel__Actions_Container;
    EvolvixModel__Actions_Container.push_back(action0);
    EvolvixModel__Actions_Container.push_back(action1);
    EvolvixModel__Actions_Container.push_back(action2);
    EvolvixModel__Actions_Container.push_back(action3);
    EvolvixModel__Actions_Container.push_back(action4);
    EvolvixModel__Actions_Container.push_back(action5);
    EvolvixModel__Actions_Container.push_back(action6);
    EvolvixModel__Actions_Container.push_back(action7);
    EvolvixModel__Actions_Container.push_back(action8);
    EvolvixModel__Actions_Container.push_back(action9);
    
    
    //create as many links as necessary
    //link(linkID, actionID, partID, sign, magnitude)
    EvolvixModel__Link_Action_To_Part link0(0,0,4,-1,2);
    
    EvolvixModel__Link_Action_To_Part link1(1,1,1,-1,1);
    
    EvolvixModel__Link_Action_To_Part link2(2,2,1,-1,1);
    EvolvixModel__Link_Action_To_Part link3(3,2,2,-1,1);
    EvolvixModel__Link_Action_To_Part link4(4,2,3,1,1);
    
    EvolvixModel__Link_Action_To_Part link5(5,3,3,-1,1);
    EvolvixModel__Link_Action_To_Part link6(6,3,1,-1,2);
    EvolvixModel__Link_Action_To_Part link7(7,3,4,1,1);
    EvolvixModel__Link_Action_To_Part link8(8,3,5,1,1);
    EvolvixModel__Link_Action_To_Part link9(9,3,6,1,1);
    
    EvolvixModel__Link_Action_To_Part link10(10,4,9,1,3);
    EvolvixModel__Link_Action_To_Part link11(11,4,8,1,1);
    
    EvolvixModel__Link_Action_To_Part link12(12,5,6,-1,2);
    EvolvixModel__Link_Action_To_Part link13(13,5,7,-1,4);
    EvolvixModel__Link_Action_To_Part link14(14,5,3,-1,7);
    EvolvixModel__Link_Action_To_Part link15(15,5,1,1,2);
    EvolvixModel__Link_Action_To_Part link16(16,5,2,1,1);
    
    EvolvixModel__Link_Action_To_Part link17(17,6,1,-1,2);
    EvolvixModel__Link_Action_To_Part link18(18,6,6,-1,1);
    EvolvixModel__Link_Action_To_Part link19(19,6,4,1,2);
    EvolvixModel__Link_Action_To_Part link20(20,6,5,1,1);
    
    EvolvixModel__Link_Action_To_Part link21(21,7,4,-1,1);
    EvolvixModel__Link_Action_To_Part link22(22,7,5,-1,3);
    EvolvixModel__Link_Action_To_Part link23(23,7,2,1,2);
    EvolvixModel__Link_Action_To_Part link24(24,7,8,1,1);
    
    EvolvixModel__Link_Action_To_Part link25(25,8,8,-1,4);
    EvolvixModel__Link_Action_To_Part link26(26,8,7,-1,3);
    EvolvixModel__Link_Action_To_Part link27(27,8,0,1,2);
    EvolvixModel__Link_Action_To_Part link28(28,8,1,1,1);
    
    EvolvixModel__Link_Action_To_Part link29(29,9,0,-1,2);
    EvolvixModel__Link_Action_To_Part link30(30,9,2,-1,1);
    EvolvixModel__Link_Action_To_Part link31(31,9,2,1,2);
    
    std::vector<EvolvixModel__Link_Action_To_Part> EvolvixModel__Links_Container;
    EvolvixModel__Links_Container.push_back(link0);
    EvolvixModel__Links_Container.push_back(link1);
    EvolvixModel__Links_Container.push_back(link2);
    EvolvixModel__Links_Container.push_back(link3);
    EvolvixModel__Links_Container.push_back(link4);
    EvolvixModel__Links_Container.push_back(link5);
    EvolvixModel__Links_Container.push_back(link6);
    EvolvixModel__Links_Container.push_back(link7);
    EvolvixModel__Links_Container.push_back(link8);
    EvolvixModel__Links_Container.push_back(link9);
    EvolvixModel__Links_Container.push_back(link10);
    EvolvixModel__Links_Container.push_back(link11);
    EvolvixModel__Links_Container.push_back(link12);
    EvolvixModel__Links_Container.push_back(link13);
    EvolvixModel__Links_Container.push_back(link14);
    EvolvixModel__Links_Container.push_back(link15);
    EvolvixModel__Links_Container.push_back(link16);
    EvolvixModel__Links_Container.push_back(link17);
    EvolvixModel__Links_Container.push_back(link18);
    EvolvixModel__Links_Container.push_back(link19);
    EvolvixModel__Links_Container.push_back(link20);
    EvolvixModel__Links_Container.push_back(link21);
    EvolvixModel__Links_Container.push_back(link22);
    EvolvixModel__Links_Container.push_back(link23);
    EvolvixModel__Links_Container.push_back(link24);
    EvolvixModel__Links_Container.push_back(link25);
    EvolvixModel__Links_Container.push_back(link26);
    EvolvixModel__Links_Container.push_back(link27);
    EvolvixModel__Links_Container.push_back(link28);
    EvolvixModel__Links_Container.push_back(link29);
    EvolvixModel__Links_Container.push_back(link30);
    EvolvixModel__Links_Container.push_back(link31);
    
    //insert everything into the model
    Evolvix_Internal_Representation Parsed_Model;
    
    for(size_t i = 0; i < EvolvixModel__Parts_Container.size(); i++) {
        Parsed_Model.Parts.insert(EvolvixModel__Parts_Container[i]);
    }
    
    for(size_t i = 0; i < EvolvixModel__Actions_Container.size(); i++) {
        Parsed_Model.Actions.insert(EvolvixModel__Actions_Container[i]);
    }
    
    for(size_t i = 0; i < EvolvixModel__Links_Container.size(); i++) {
        Parsed_Model.Links_Action_To_Part.insert(EvolvixModel__Links_Container[i]);
    }
    
    
    //initialize the SDM Simulator
    Sim.Initialize(Parsed_Model);
    //we are now done intializating the Simulator, now we test everything
    
    //test the parts
    Part test_part;
    test_part = *Sim.Get_Parts_Container()[0];
    BOOST_CHECK_EQUAL(0, test_part.Get_PartID());
    BOOST_CHECK_EQUAL(Num_Ribosomes, test_part.Get_Count());
    BOOST_CHECK_EQUAL(5, Sim.Get_Part_Count(0));
    
    test_part = *Sim.Get_Parts_Container()[1];
    BOOST_CHECK_EQUAL(1, test_part.Get_PartID());
    BOOST_CHECK_EQUAL(Num_H2O, test_part.Get_Count());
    BOOST_CHECK_EQUAL(10, Sim.Get_Part_Count(1));
    
    test_part = *Sim.Get_Parts_Container()[2];
    BOOST_CHECK_EQUAL(2, test_part.Get_PartID());
    BOOST_CHECK_EQUAL(Num_ATP, test_part.Get_Count());
    BOOST_CHECK_EQUAL(15, Sim.Get_Part_Count(2));
    
    test_part = *Sim.Get_Parts_Container()[3];
    BOOST_CHECK_EQUAL(3, test_part.Get_PartID());
    BOOST_CHECK_EQUAL(Num_NADH, test_part.Get_Count());
    BOOST_CHECK_EQUAL(20, Sim.Get_Part_Count(3));
    
    test_part = *Sim.Get_Parts_Container()[4];
    BOOST_CHECK_EQUAL(4, test_part.Get_PartID());
    BOOST_CHECK_EQUAL(Num_RNAase, test_part.Get_Count());
    BOOST_CHECK_EQUAL(25, Sim.Get_Part_Count(4));
    
    test_part = *Sim.Get_Parts_Container()[5];
    BOOST_CHECK_EQUAL(5, test_part.Get_PartID());
    BOOST_CHECK_EQUAL(Num_DNAase, test_part.Get_Count());
    BOOST_CHECK_EQUAL(30, Sim.Get_Part_Count(5));
    
    test_part = *Sim.Get_Parts_Container()[6];
    BOOST_CHECK_EQUAL(6, test_part.Get_PartID());
    BOOST_CHECK_EQUAL(Num_Gene1, test_part.Get_Count());
    BOOST_CHECK_EQUAL(35, Sim.Get_Part_Count(6));
    
    test_part = *Sim.Get_Parts_Container()[7];
    BOOST_CHECK_EQUAL(7, test_part.Get_PartID());
    BOOST_CHECK_EQUAL(Num_Gene2, test_part.Get_Count());
    BOOST_CHECK_EQUAL(40, Sim.Get_Part_Count(7));
    
    test_part = *Sim.Get_Parts_Container()[8];
    BOOST_CHECK_EQUAL(8, test_part.Get_PartID());
    BOOST_CHECK_EQUAL(Num_mRNA1, test_part.Get_Count());
    BOOST_CHECK_EQUAL(45, Sim.Get_Part_Count(8));
    
    test_part = *Sim.Get_Parts_Container()[9];
    BOOST_CHECK_EQUAL(9, test_part.Get_PartID());
    BOOST_CHECK_EQUAL(Num_mRNA2, test_part.Get_Count());
    BOOST_CHECK_EQUAL(50, Sim.Get_Part_Count(9));
    
    //test the actions
    Action test_action;
    //action 0
    test_action = *Sim.Get_Actions_Container()[0];
    BOOST_CHECK_EQUAL(0, test_action.Get_ActionID());
    BOOST_CHECK_EQUAL(nCr(Num_RNAase,2), test_action.Get_Current_Propensity());
    BOOST_CHECK_EQUAL(1, test_action.Get_PartsAffected().size());
    BOOST_CHECK_EQUAL(4, test_action.Get_PartsAffected()[0]->Get_PartID());
    BOOST_CHECK_EQUAL(1, test_action.Get_Stoichiometry().size());
    BOOST_CHECK_EQUAL(-2, test_action.Get_Stoichiometry()[0]);
    
    
    BOOST_CHECK_EQUAL(2, test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().size());
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 0));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 7));
    
    //action 1
    test_action = *Sim.Get_Actions_Container()[1];
    BOOST_CHECK_EQUAL(1, test_action.Get_ActionID());
    BOOST_CHECK_EQUAL(Num_H2O, test_action.Get_Current_Propensity());
    BOOST_CHECK_EQUAL(1, test_action.Get_PartsAffected().size());
    BOOST_CHECK_EQUAL(1, test_action.Get_PartsAffected()[0]->Get_PartID());
    BOOST_CHECK_EQUAL(1, test_action.Get_Stoichiometry().size());
    BOOST_CHECK_EQUAL(-1, test_action.Get_Stoichiometry()[0]);
    
    BOOST_CHECK_EQUAL(4, test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().size());
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 1));
    
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 2));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 3));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 6));
    
    //action 2
    test_action = *Sim.Get_Actions_Container()[2];
    BOOST_CHECK_EQUAL(2, test_action.Get_ActionID());
    BOOST_CHECK_EQUAL(Num_H2O*Num_ATP, test_action.Get_Current_Propensity());
    BOOST_CHECK_EQUAL(3, test_action.Get_PartsAffected().size());
    BOOST_CHECK_EQUAL(1, test_action.Get_PartsAffected()[0]->Get_PartID());
    BOOST_CHECK_EQUAL(2, test_action.Get_PartsAffected()[1]->Get_PartID());
    BOOST_CHECK_EQUAL(3, test_action.Get_PartsAffected()[2]->Get_PartID());
    BOOST_CHECK_EQUAL(3, test_action.Get_Stoichiometry().size());
    BOOST_CHECK_EQUAL(-1, test_action.Get_Stoichiometry()[0]);
    BOOST_CHECK_EQUAL(-1, test_action.Get_Stoichiometry()[1]);
    BOOST_CHECK_EQUAL(1, test_action.Get_Stoichiometry()[2]);
    
    BOOST_CHECK_EQUAL(6, test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().size());
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 1));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 3));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 6));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 9));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 2));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 5));
    
    //action 3
    test_action = *Sim.Get_Actions_Container()[3];
    BOOST_CHECK_EQUAL(3, test_action.Get_ActionID());
    BOOST_CHECK_EQUAL(Num_NADH*nCr(Num_H2O,2), test_action.Get_Current_Propensity());
    BOOST_CHECK_EQUAL(5, test_action.Get_PartsAffected().size());
    BOOST_CHECK_EQUAL(3, test_action.Get_PartsAffected()[0]->Get_PartID());
    BOOST_CHECK_EQUAL(1, test_action.Get_PartsAffected()[1]->Get_PartID());
    BOOST_CHECK_EQUAL(4, test_action.Get_PartsAffected()[2]->Get_PartID());
    BOOST_CHECK_EQUAL(5, test_action.Get_PartsAffected()[3]->Get_PartID());
    BOOST_CHECK_EQUAL(6, test_action.Get_PartsAffected()[4]->Get_PartID());
    BOOST_CHECK_EQUAL(5, test_action.Get_Stoichiometry().size());
    BOOST_CHECK_EQUAL(-1, test_action.Get_Stoichiometry()[0]);
    BOOST_CHECK_EQUAL(-2, test_action.Get_Stoichiometry()[1]);
    BOOST_CHECK_EQUAL(1, test_action.Get_Stoichiometry()[2]);
    BOOST_CHECK_EQUAL(1, test_action.Get_Stoichiometry()[3]);
    BOOST_CHECK_EQUAL(1, test_action.Get_Stoichiometry()[4]);
    
    BOOST_CHECK_EQUAL(7, test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().size());
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 1));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 2));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 6));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 3));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 0));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 5));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 7));
    
    //action 4
    test_action = *Sim.Get_Actions_Container()[4];
    BOOST_CHECK_EQUAL(4, test_action.Get_ActionID());
    BOOST_CHECK_EQUAL(0.15, test_action.Get_Current_Propensity());
    BOOST_CHECK_EQUAL(2, test_action.Get_PartsAffected().size());
    BOOST_CHECK_EQUAL(9, test_action.Get_PartsAffected()[0]->Get_PartID());
    BOOST_CHECK_EQUAL(8, test_action.Get_PartsAffected()[1]->Get_PartID());
    BOOST_CHECK_EQUAL(2, test_action.Get_Stoichiometry().size());
    BOOST_CHECK_EQUAL(3, test_action.Get_Stoichiometry()[0]);
    BOOST_CHECK_EQUAL(1, test_action.Get_Stoichiometry()[1]);
    
    BOOST_CHECK_EQUAL(1, test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().size());
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(),8));
    
    //action 5
    test_action = *Sim.Get_Actions_Container()[5];
    BOOST_CHECK_EQUAL(5, test_action.Get_ActionID());
    BOOST_CHECK_EQUAL(nCr(Num_Gene1,2)*nCr(Num_Gene2,4)*nCr(Num_NADH,7), test_action.Get_Current_Propensity());
    BOOST_CHECK_EQUAL(5, test_action.Get_PartsAffected().size());
    BOOST_CHECK_EQUAL(6, test_action.Get_PartsAffected()[0]->Get_PartID());
    BOOST_CHECK_EQUAL(7, test_action.Get_PartsAffected()[1]->Get_PartID());
    BOOST_CHECK_EQUAL(3, test_action.Get_PartsAffected()[2]->Get_PartID());
    BOOST_CHECK_EQUAL(1, test_action.Get_PartsAffected()[3]->Get_PartID());
    BOOST_CHECK_EQUAL(2, test_action.Get_PartsAffected()[4]->Get_PartID());
    BOOST_CHECK_EQUAL(5, test_action.Get_Stoichiometry().size());
    BOOST_CHECK_EQUAL(-2, test_action.Get_Stoichiometry()[0]);
    BOOST_CHECK_EQUAL(-4, test_action.Get_Stoichiometry()[1]);
    BOOST_CHECK_EQUAL(-7, test_action.Get_Stoichiometry()[2]);
    BOOST_CHECK_EQUAL(2, test_action.Get_Stoichiometry()[3]);
    BOOST_CHECK_EQUAL(1, test_action.Get_Stoichiometry()[4]);
    
    BOOST_CHECK_EQUAL(7, test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().size());
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 1));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 2));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 3));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 5));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 6));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 8));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 9));
    
    //action 6
    test_action = *Sim.Get_Actions_Container()[6];
    BOOST_CHECK_EQUAL(6, test_action.Get_ActionID());
    BOOST_CHECK_EQUAL(nCr(Num_H2O,2)*Num_Gene1, test_action.Get_Current_Propensity());
    BOOST_CHECK_EQUAL(4, test_action.Get_PartsAffected().size());
    BOOST_CHECK_EQUAL(1, test_action.Get_PartsAffected()[0]->Get_PartID());
    BOOST_CHECK_EQUAL(6, test_action.Get_PartsAffected()[1]->Get_PartID());
    BOOST_CHECK_EQUAL(4, test_action.Get_PartsAffected()[2]->Get_PartID());
    BOOST_CHECK_EQUAL(5, test_action.Get_PartsAffected()[3]->Get_PartID());
    BOOST_CHECK_EQUAL(4, test_action.Get_Stoichiometry().size());
    BOOST_CHECK_EQUAL(-2, test_action.Get_Stoichiometry()[0]);
    BOOST_CHECK_EQUAL(-1, test_action.Get_Stoichiometry()[1]);
    BOOST_CHECK_EQUAL(2, test_action.Get_Stoichiometry()[2]);
    BOOST_CHECK_EQUAL(1, test_action.Get_Stoichiometry()[3]);
    
    //fix this
    BOOST_CHECK_EQUAL(7, test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().size());
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 0));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 1));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 2));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 5));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 6));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 7));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 3));
    
    //action 7
    test_action = *Sim.Get_Actions_Container()[7];
    BOOST_CHECK_EQUAL(7, test_action.Get_ActionID());
    BOOST_CHECK_EQUAL(Num_RNAase*nCr(Num_DNAase,3), test_action.Get_Current_Propensity());
    BOOST_CHECK_EQUAL(4, test_action.Get_PartsAffected().size());
    BOOST_CHECK_EQUAL(4, test_action.Get_PartsAffected()[0]->Get_PartID());
    BOOST_CHECK_EQUAL(5, test_action.Get_PartsAffected()[1]->Get_PartID());
    BOOST_CHECK_EQUAL(2, test_action.Get_PartsAffected()[2]->Get_PartID());
    BOOST_CHECK_EQUAL(8, test_action.Get_PartsAffected()[3]->Get_PartID());
    BOOST_CHECK_EQUAL(4, test_action.Get_Stoichiometry().size());
    BOOST_CHECK_EQUAL(-1, test_action.Get_Stoichiometry()[0]);
    BOOST_CHECK_EQUAL(-3, test_action.Get_Stoichiometry()[1]);
    BOOST_CHECK_EQUAL(2, test_action.Get_Stoichiometry()[2]);
    BOOST_CHECK_EQUAL(1, test_action.Get_Stoichiometry()[3]);
    
    BOOST_CHECK_EQUAL(5, test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().size());
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 0));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 2));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 7));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 8));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 9));
    
    //action 8
    test_action = *Sim.Get_Actions_Container()[8];
    BOOST_CHECK_EQUAL(8, test_action.Get_ActionID());
    BOOST_CHECK_EQUAL(nCr(Num_mRNA1,4)*nCr(Num_Gene2,3), test_action.Get_Current_Propensity());
    BOOST_CHECK_EQUAL(4, test_action.Get_PartsAffected().size());
    BOOST_CHECK_EQUAL(8, test_action.Get_PartsAffected()[0]->Get_PartID());
    BOOST_CHECK_EQUAL(7, test_action.Get_PartsAffected()[1]->Get_PartID());
    BOOST_CHECK_EQUAL(0, test_action.Get_PartsAffected()[2]->Get_PartID());
    BOOST_CHECK_EQUAL(1, test_action.Get_PartsAffected()[3]->Get_PartID());
    BOOST_CHECK_EQUAL(4, test_action.Get_Stoichiometry().size());
    BOOST_CHECK_EQUAL(-4, test_action.Get_Stoichiometry()[0]);
    BOOST_CHECK_EQUAL(-3, test_action.Get_Stoichiometry()[1]);
    BOOST_CHECK_EQUAL(2, test_action.Get_Stoichiometry()[2]);
    BOOST_CHECK_EQUAL(1, test_action.Get_Stoichiometry()[3]);

    BOOST_CHECK_EQUAL(7, test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().size());
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 1));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 2));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 5));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 6));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 8));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 9));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 3));
                      
    //action 9
    test_action = *Sim.Get_Actions_Container()[9];
    BOOST_CHECK_EQUAL(9, test_action.Get_ActionID());
    BOOST_CHECK_EQUAL(nCr(Num_Ribosomes,2)*Num_ATP, test_action.Get_Current_Propensity());
    BOOST_CHECK_EQUAL(3, test_action.Get_PartsAffected().size());
    BOOST_CHECK_EQUAL(0, test_action.Get_PartsAffected()[0]->Get_PartID());
    BOOST_CHECK_EQUAL(2, test_action.Get_PartsAffected()[1]->Get_PartID());
    BOOST_CHECK_EQUAL(2, test_action.Get_PartsAffected()[2]->Get_PartID());
    BOOST_CHECK_EQUAL(3, test_action.Get_Stoichiometry().size());
    BOOST_CHECK_EQUAL(-2, test_action.Get_Stoichiometry()[0]);
    BOOST_CHECK_EQUAL(-1, test_action.Get_Stoichiometry()[1]);
    BOOST_CHECK_EQUAL(2, test_action.Get_Stoichiometry()[2]);

    BOOST_CHECK_EQUAL(2, test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().size());
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 2));
    
    BOOST_CHECK_EQUAL(1, std::count(test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().begin(), test_action.Get_DependentActions_ImmediateUpdate_ActionIDs().end(), 9));
    
    //test the simulator
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Stop());
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Current());
    BOOST_CHECK_EQUAL(10, Sim.Get_Actions_Container().size());
    BOOST_CHECK_EQUAL(10, Sim.Get_Parts_Container().size());
    BOOST_CHECK(Sim.Get_PropensitiesToUpdate_ActionIDs().empty());
    BOOST_CHECK_EQUAL(nCr(Num_RNAase,2) + Num_H2O + Num_H2O*Num_ATP + Num_NADH*nCr(Num_H2O,2) + 0.15 + nCr(Num_Gene1,2)*nCr(Num_Gene2,4)*nCr(Num_NADH,7) + nCr(Num_H2O,2)*Num_Gene1 + Num_RNAase*nCr(Num_DNAase,3) + nCr(Num_mRNA1,4)*nCr(Num_Gene2,3) + nCr(Num_Ribosomes,2)*Num_ATP, Sim.Get_Total_Propensity());
    
    BOOST_CHECK_EQUAL(10, Sim.Get_SortedActionIDs().size());
    BOOST_CHECK_EQUAL(0, Sim.Get_SortedActionIDs()[0]);
    BOOST_CHECK_EQUAL(1, Sim.Get_SortedActionIDs()[1]);
    BOOST_CHECK_EQUAL(2, Sim.Get_SortedActionIDs()[2]);
    BOOST_CHECK_EQUAL(3, Sim.Get_SortedActionIDs()[3]);
    BOOST_CHECK_EQUAL(4, Sim.Get_SortedActionIDs()[4]);
    BOOST_CHECK_EQUAL(5, Sim.Get_SortedActionIDs()[5]);
    BOOST_CHECK_EQUAL(6, Sim.Get_SortedActionIDs()[6]);
    BOOST_CHECK_EQUAL(7, Sim.Get_SortedActionIDs()[7]);
    BOOST_CHECK_EQUAL(8, Sim.Get_SortedActionIDs()[8]);
    BOOST_CHECK_EQUAL(9, Sim.Get_SortedActionIDs()[9]);
        
    //test the clear function
    Sim.Clear();
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Stop());
    BOOST_CHECK_EQUAL(0, Sim.Get_Time_Current());
    BOOST_CHECK_EQUAL(0, Sim.Get_Progress());
    Sim.Set_Time_Current(20);
    Sim.Set_Time_Stop(100);
    BOOST_CHECK_EQUAL(.2, Sim.Get_Progress());
    BOOST_CHECK(Sim.Get_Actions_Container().empty());
    BOOST_CHECK(Sim.Get_Parts_Container().empty());
    BOOST_CHECK(Sim.Get_PropensitiesToUpdate_ActionIDs().empty());
    BOOST_CHECK_EQUAL(0, Sim.Get_Total_Propensity());
    BOOST_CHECK(Sim.Get_SortedActionIDs().empty());
}


BOOST_AUTO_TEST_SUITE_END()

struct TSM_Test_Fixture {
public:
    TSM_Test_Fixture() {}
    
    ~TSM_Test_Fixture() {}
    
    Simulator SSA_Sim;
    Evolvix_Internal_Representation Evolvix_Internal_Represenation;
    TS_set TS_Container;
    TimeSeries_Counts_Manager TSM;
};

BOOST_FIXTURE_TEST_SUITE(TimeSeriesManager_Test_Suite, TSM_Test_Fixture)

BOOST_AUTO_TEST_CASE(SimpleTest) {
    
//create your own query here and put it into TSSet
    
    TS_Container.insert(
                        TimeSeries_input(
                                          
                                          1,          // Part_ID
                                          
                                          0,          // TS_ID
                                          
                                          1,          // TS_type 0:No_CountLimits 1:Count_Limits
                                          
                                          0,          // StartTime
                                          
                                          200,        // EndTime
                                          
                                          10,          // LowerLimit_Value
                                          
                                          30,          // UpperLimit_Value
                                          
                                          0,          // ChangesExceeding_Measure
                                          
                                          0,          // ChangesExceeding Limit_1
                                          
                                          0,          // ChangesExceeding Limit_2
                                          
                                          0,          // ReportingTime_Interval
                                          
                                          "20",         // Record_Values_When_Crossing_Times
                                          
                                          "",         // Record_Times_When_Crossing_values
                                          
                                          0,          // File_Type
                                          
                                          ""));       // File_Name
    
    
    
    TSM.Initialize(SSA_Sim, TS_Container);

    SSA_Sim.Start(TSM);
}

BOOST_AUTO_TEST_SUITE_END()















