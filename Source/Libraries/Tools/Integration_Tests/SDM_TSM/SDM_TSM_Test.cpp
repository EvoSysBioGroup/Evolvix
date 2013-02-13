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


BOOST_AUTO_TEST_CASE(Predator_Prey) {
    TS_Container.insert(
        TimeSeries_input(
                     1,          // Part_ID
                     
                     "Mol_A",    // Part_UserName
                     
                     "0.0.1",     //  Part_UserIndex
                     
                     0,          // TS_ID
                     
                     0,          // TS_type 0:No_CountLimits 1:Count_Limits
                     
                     .01,          // StartTime
                     
                     20,          // EndTime
                     
                     0,          // LowerLimit_Value
                     
                     0,          // UpperLimit_Value
                     
                     0,          // ChangesExceeding_Measure
                     
                     0,          // ChangesExceeding Limit_1
                     
                     0,          // ChangesExceeding Limit_2
                     
                     0,          // ReportingTime_Interval
                     
                     "",         // Record_Counts_When_Crossing_Times
                     
                     "",         // Record_Times_When_Crossing_values
                     
                     0,          // File_Type
                     
                     "")// File_Name
        );
    
        EvolvixModel__Part part1(1);
        part1.Count_Global_Current = 100;
        part1.Part_UserName = "Rabbits";
        
        EvolvixModel__Part part2(2);
        part2.Count_Global_Current = 100;
        part2.Part_UserName = "Foxes";
        
        EvolvixModel__Action Rabbit_Birth_Action;
        Rabbit_Birth_Action.ActionID = 0;
        Rabbit_Birth_Action.Law_MathFormula_AdaptedForThisAction = ".1*nCr(Rabbits,1)";
        
        EvolvixModel__Action Rabbits_Eaten_Action;
        Rabbits_Eaten_Action.ActionID = 1;
        Rabbits_Eaten_Action.Law_MathFormula_AdaptedForThisAction = ".01*nCr(Rabbits,1)*nCr(Foxes,1)";
        
        EvolvixModel__Action Foxes_Birth_Action;
        Foxes_Birth_Action.ActionID = 2;
        Foxes_Birth_Action.Law_MathFormula_AdaptedForThisAction = ".01*nCr(Rabbits,1)*nCr(Foxes,1)";
        
        EvolvixModel__Action Foxes_Die_Action;
        Foxes_Die_Action.ActionID = 3;
        Foxes_Die_Action.Law_MathFormula_AdaptedForThisAction = ".1*nCr(Foxes,1)";
        
        //we test a positive stoichiometry sign in a different test
        //link(linkID, actionID, partID, sign, magnitude)
        EvolvixModel__Link_Action_To_Part link0(0,0,1,1,1);
        EvolvixModel__Link_Action_To_Part link1(1,1,1,-1,1);
        EvolvixModel__Link_Action_To_Part link2(2,2,2,1,1);
        EvolvixModel__Link_Action_To_Part link3(3,3,2,-1,1);
        
        Evolvix_Internal_Representation Parsed_Model;
        Parsed_Model.Parts.insert(part1);
        Parsed_Model.Parts.insert(part2);
        
        Parsed_Model.Actions.insert(Rabbit_Birth_Action);
        Parsed_Model.Actions.insert(Rabbits_Eaten_Action);
        Parsed_Model.Actions.insert(Foxes_Birth_Action);
        Parsed_Model.Actions.insert(Foxes_Die_Action);
        
        Parsed_Model.Links_Action_To_Part.insert(link0);
        Parsed_Model.Links_Action_To_Part.insert(link1);
        Parsed_Model.Links_Action_To_Part.insert(link2);
        Parsed_Model.Links_Action_To_Part.insert(link3);
        
        SSA_Sim.Initialize(Parsed_Model);
        SSA_Sim.Set_Time_Stop(20);
        
        
        TSM.Initialize(SSA_Sim, TS_Container);
    
        SSA_Sim.Start(TSM);
}
/*
 BOOST_AUTO_TEST_CASE(OneAction_OnePart_OneLink) {
     //create your own query here and put it into TSSet
     TS_Container.insert(
        TimeSeries_input(
            1,          // Part_ID

            0,          // TS_ID

            0,          // TS_type 0:No_CountLimits 1:Count_Limits

            0,          // StartTime

            200,        // EndTime

            0,          // LowerLimit_Value

            0,          // UpperLimit_Value

            0,          // ChangesExceeding_Measure

            0,          // ChangesExceeding Limit_1

            0,          // ChangesExceeding Limit_2

            0,          // ReportingTime_Interval

            "",         // Record_Values_When_Crossing_Times

            "",         // Record_Times_When_Crossing_values

            0,          // File_Type

            "")// File_Name
    );
     
     EvolvixModel__Part part(0);
     part.Count_Global_Current = 500;
     part.Part_UserName = "H2O";
     
     EvolvixModel__Action action;
     action.ActionID = 0;
     action.Law_MathFormula_AdaptedForThisAction = ".001*nCr(H2O,1)";
     
     //we test a positive stoichiometry sign in a different test
     EvolvixModel__Link_Action_To_Part link(0,0,0,-1,3);
     
     Evolvix_Internal_Representation Parsed_Model;
     Parsed_Model.Parts.insert(part);
     Parsed_Model.Actions.insert(action);
     Parsed_Model.Links_Action_To_Part.insert(link);
     
     SSA_Sim.Initialize(Parsed_Model);
     SSA_Sim.Set_Time_Stop(200);     

 
     TSM.Initialize(SSA_Sim, TS_Container);

     SSA_Sim.Start(TSM);
}
*/
/*
BOOST_AUTO_TEST_CASE(TenActions_TenParts_ManyLinks) {
    //create your own query here and put it into TSSet
TS_Container.insert(
    TimeSeries_input(
         1,          // Part_ID
         
         0,          // TS_ID
         
         0,          // TS_type 0:No_CountLimits 1:Count_Limits
         
         0,          // StartTime
         
         200,        // EndTime
         
         0,          // LowerLimit_Value
         
         0,          // UpperLimit_Value
         
         0,          // ChangesExceeding_Measure
         
         0,          // ChangesExceeding Limit_1
         
         0,          // ChangesExceeding Limit_2
         
         0,          // ReportingTime_Interval
         
         "",         // Record_Values_When_Crossing_Times
         
         "",         // Record_Times_When_Crossing_values
         
         0,          // File_Type
         
         "")// File_Name
);

TS_Container.insert(
    TimeSeries_input(
        2,          // Part_ID
         
        1,          // TS_ID

        0,          // TS_type 0:No_CountLimits 1:Count_Limits

        0,          // StartTime

        200,        // EndTime

        0,          // LowerLimit_Value

        0,          // UpperLimit_Value

        0,          // ChangesExceeding_Measure

        0,          // ChangesExceeding Limit_1

        0,          // ChangesExceeding Limit_2

        0,          // ReportingTime_Interval

        "",         // Record_Values_When_Crossing_Times

        "",         // Record_Times_When_Crossing_values

        0,          // File_Type

        "")// File_Name
);
    
    //Initialize 10 parts
    EvolvixModel__Part part0(0);
    double Num_Ribosomes = 50;
    part0.Count_Global_Current = Num_Ribosomes;
    part0.Part_UserName = "Ribosome";
    
    EvolvixModel__Part part1(1);
    double Num_H2O = 100;
    part1.Count_Global_Current = Num_H2O;
    part1.Part_UserName = "H2O";
    
    EvolvixModel__Part part2(2);
    double Num_ATP = 150;
    part2.Count_Global_Current = Num_ATP;
    part2.Part_UserName = "ATP";
    
    EvolvixModel__Part part3(3);
    double Num_NADH = 200;
    part3.Count_Global_Current = Num_NADH;
    part3.Part_UserName = "NADH";
    
    EvolvixModel__Part part4(4);
    double Num_RNAase = 250;
    part4.Count_Global_Current = Num_RNAase;
    part4.Part_UserName = "RNAase";
    
    EvolvixModel__Part part5(5);
    double Num_DNAase = 300;
    part5.Count_Global_Current = Num_DNAase;
    part5.Part_UserName = "DNAase";
    
    EvolvixModel__Part part6(6);
    double Num_Gene1 = 350;
    part6.Count_Global_Current = Num_Gene1;
    part6.Part_UserName = "Gene1";
    
    EvolvixModel__Part part7(7);
    double Num_Gene2 = 400;
    part7.Count_Global_Current = Num_Gene2;
    part7.Part_UserName = "Gene2";
    
    EvolvixModel__Part part8(8);
    double Num_mRNA1 = 450;
    part8.Count_Global_Current = Num_mRNA1;
    part8.Part_UserName = "mRNA1";
    
    EvolvixModel__Part part9(9);
    double Num_mRNA2 = 500;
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
    SSA_Sim.Initialize(Parsed_Model);
    SSA_Sim.Set_Time_Stop(200);   
    
    TSM.Initialize(SSA_Sim, TS_Container);
    
    SSA_Sim.Start(TSM);
}
 */
 BOOST_AUTO_TEST_SUITE_END()
 
