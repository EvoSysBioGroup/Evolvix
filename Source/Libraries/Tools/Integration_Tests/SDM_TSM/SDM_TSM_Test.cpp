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

/*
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
*/
/*
 BOOST_AUTO_TEST_CASE(OneAction_OnePart_OneLink) {
     /create your own query here and put it into TSSet
     TS_Container.insert(
         TimeSeries_input(
                          0,          // Part_ID
                          
                          "H2O",    // Part_UserName
                          
                          "0.0.1",     //  Part_UserIndex
                          
                          0,          // TS_ID
                          
                          0,          // TS_type 0:No_CountLimits 1:Count_Limits
                          
                          0,          // StartTime
                          
                          10,          // EndTime
                          
                          0,          // LowerLimit_Value
                          
                          0,          // UpperLimit_Value
                          
                          0,          // ChangesExceeding_Measure
                          
                          0,          // ChangesExceeding Limit_1
                          
                          0,          // ChangesExceeding Limit_2
                          
                          .1,          // ReportingTime_Interval
                          
                          "",         // Record_Counts_When_Crossing_Times
                           
                          "",         // Record_Times_When_Crossing_values
                          
                          0,          // File_Type
                          
                          "asdasdasd")// File_Name
    );
     
    EvolvixModel__Part part1(0);
    part1.Count_Global_Current = 10;
    part1.Part_UserName = "H2O";

    EvolvixModel__Action action;
    action.ActionID = 0;
    action.Law_MathFormula_AdaptedForThisAction = ".333333*H2O";

    //link(linkID, actionID, partID, sign, magnitude)
    EvolvixModel__Link_Action_To_Part link(0,0,0,1,1);

    Evolvix_Internal_Representation Parsed_Model;
    Parsed_Model.Parts.insert(part1);
    Parsed_Model.Actions.insert(action);
    Parsed_Model.Links_Action_To_Part.insert(link);

    SSA_Sim.Initialize(Parsed_Model);
    SSA_Sim.Set_Time_Stop(10);


    TSM.Initialize(SSA_Sim, TS_Container);

    SSA_Sim.Start(TSM);
}
*/
BOOST_AUTO_TEST_CASE(Lazy_Update_Example) {
    TS_Container.insert(
                        TimeSeries_input(
                                         0,          // Part_ID
                                         
                                         "H2O",    // Part_UserName
                                         
                                         "0.0.1",     //  Part_UserIndex
                                         
                                         0,          // TS_ID
                                         
                                         0,          // TS_type 0:No_CountLimits 1:Count_Limits
                                         
                                         0,          // StartTime
                                         
                                         20,          // EndTime
                                         
                                         0,          // LowerLimit_Value
                                         
                                         0,          // UpperLimit_Value
                                         
                                         0,          // ChangesExceeding_Measure
                                         
                                         0,          // ChangesExceeding Limit_1
                                         
                                         0,          // ChangesExceeding Limit_2
                                         
                                         .1,          // ReportingTime_Interval
                                         
                                         "",         // Record_Counts_When_Crossing_Times
                                         
                                         "",         // Record_Times_When_Crossing_values
                                         
                                         0,          // File_Type
                                         
                                         "asdasdasd")// File_Name
                        );
    
    TS_Container.insert(
                        TimeSeries_input(
                                         1,          // Part_ID
                                         
                                         "A",    // Part_UserName
                                         
                                         "0.0.1",     //  Part_UserIndex
                                         
                                         1,          // TS_ID
                                         
                                         0,          // TS_type 0:No_CountLimits 1:Count_Limits
                                         
                                         0,          // StartTime
                                         
                                         20,          // EndTime
                                         
                                         0,          // LowerLimit_Value
                                         
                                         0,          // UpperLimit_Value
                                         
                                         0,          // ChangesExceeding_Measure
                                         
                                         0,          // ChangesExceeding Limit_1
                                         
                                         0,          // ChangesExceeding Limit_2
                                         
                                         .1,          // ReportingTime_Interval
                                         
                                         "",         // Record_Counts_When_Crossing_Times
                                         
                                         "",         // Record_Times_When_Crossing_values
                                         
                                         0,          // File_Type
                                         
                                         "asdasdasd")// File_Name
                        );
    
    EvolvixModel__Part partH2O(0);
    EvolvixModel__Part partA(1);
    EvolvixModel__Part partB(2);
    EvolvixModel__Part partC(3);
    EvolvixModel__Part partD(4);
    EvolvixModel__Part partE(5);
    EvolvixModel__Part partF(6);
    EvolvixModel__Part partG(7);
    EvolvixModel__Part partH(8);
    EvolvixModel__Part partI(9);
    EvolvixModel__Part partJ(10);
    EvolvixModel__Part partK(11);
    EvolvixModel__Part partL(12);
    EvolvixModel__Part partM(13);
    EvolvixModel__Part partN(14);
    EvolvixModel__Part partO(15);
    EvolvixModel__Part partP(16);
    EvolvixModel__Part partQ(17);
    EvolvixModel__Part partR(18);
    EvolvixModel__Part partS(19);
    EvolvixModel__Part partT(20);
    
    partH2O.Count_Global_Current = 5000;
    partA.Count_Global_Current = 100;
    partB.Count_Global_Current = 100;
    partC.Count_Global_Current = 100;
    partD.Count_Global_Current = 100;
    partE.Count_Global_Current = 100;
    partF.Count_Global_Current = 100;
    partG.Count_Global_Current = 100;
    partH.Count_Global_Current = 100;
    partI.Count_Global_Current = 100;
    partJ.Count_Global_Current = 100;
    partK.Count_Global_Current = 100;
    partL.Count_Global_Current = 100;
    partM.Count_Global_Current = 100;
    partN.Count_Global_Current = 100;
    partO.Count_Global_Current = 100;
    partP.Count_Global_Current = 100;
    partQ.Count_Global_Current = 100;
    partR.Count_Global_Current = 100;
    partS.Count_Global_Current = 100;
    partT.Count_Global_Current = 100;
    
    partH2O.Part_UserName = "H2O";
    partA.Part_UserName = "A";
    partB.Part_UserName = "B";
    partC.Part_UserName = "C";
    partD.Part_UserName = "D";
    partE.Part_UserName = "E";
    partF.Part_UserName = "F";
    partG.Part_UserName = "G";
    partH.Part_UserName = "H";
    partI.Part_UserName = "I";
    partJ.Part_UserName = "J";
    partK.Part_UserName = "K";
    partL.Part_UserName = "L";
    partM.Part_UserName = "M";
    partN.Part_UserName = "N";
    partO.Part_UserName = "O";
    partP.Part_UserName = "P";
    partQ.Part_UserName = "Q";
    partR.Part_UserName = "R";
    partS.Part_UserName = "S";
    partT.Part_UserName = "S";
    
    EvolvixModel__Action actionB;
    EvolvixModel__Action actionC;
    EvolvixModel__Action actionD;
    EvolvixModel__Action actionE;
    EvolvixModel__Action actionF;
    EvolvixModel__Action actionG;
    EvolvixModel__Action actionH;
    EvolvixModel__Action actionI;
    EvolvixModel__Action actionJ;
    EvolvixModel__Action actionK;
    EvolvixModel__Action actionL;
    EvolvixModel__Action actionM;
    EvolvixModel__Action actionN;
    EvolvixModel__Action actionO;
    EvolvixModel__Action actionP;
    EvolvixModel__Action actionQ;
    EvolvixModel__Action actionR;
    EvolvixModel__Action actionS;
    EvolvixModel__Action actionT;

    actionB.ActionID = 0;
    actionC.ActionID = 1;
    actionD.ActionID = 2;
    actionE.ActionID = 3;
    actionF.ActionID = 4;
    actionG.ActionID = 5;
    actionH.ActionID = 6;
    actionI.ActionID = 7;
    actionJ.ActionID = 8;
    actionK.ActionID = 9;
    actionL.ActionID = 10;
    actionM.ActionID = 11;
    actionN.ActionID = 12;
    actionO.ActionID = 13;
    actionP.ActionID = 14;
    actionQ.ActionID = 15;
    actionR.ActionID = 16;
    actionS.ActionID = 17;
    actionT.ActionID = 18;

    
    actionB.Law_MathFormula_AdaptedForThisAction = ".003*A*H2O";
    actionC.Law_MathFormula_AdaptedForThisAction = ".003*B*H2O";
    actionD.Law_MathFormula_AdaptedForThisAction = ".003*C*H2O";
    actionE.Law_MathFormula_AdaptedForThisAction = ".003*D*H2O";
    actionF.Law_MathFormula_AdaptedForThisAction = ".003*E*H2O";
    actionG.Law_MathFormula_AdaptedForThisAction = ".003*F*H2O";
    actionH.Law_MathFormula_AdaptedForThisAction = ".003*G*H2O";
    actionI.Law_MathFormula_AdaptedForThisAction = ".003*H*H2O";
    actionJ.Law_MathFormula_AdaptedForThisAction = ".003*I*H2O";
    actionK.Law_MathFormula_AdaptedForThisAction = ".003*J*H2O";
    actionL.Law_MathFormula_AdaptedForThisAction = ".003*K*H2O";
    actionM.Law_MathFormula_AdaptedForThisAction = ".003*L*H2O";
    actionN.Law_MathFormula_AdaptedForThisAction = ".003*M*H2O";
    actionO.Law_MathFormula_AdaptedForThisAction = ".003*N*H2O";
    actionP.Law_MathFormula_AdaptedForThisAction = ".003*O*H2O";
    actionQ.Law_MathFormula_AdaptedForThisAction = ".003*P*H2O";
    actionR.Law_MathFormula_AdaptedForThisAction = ".003*Q*H2O";
    actionS.Law_MathFormula_AdaptedForThisAction = ".003*R*H2O";
    actionT.Law_MathFormula_AdaptedForThisAction = ".003*S*H2O";
    
    //link(linkID, actionID, partID, sign, magnitude)
    EvolvixModel__Link_Action_To_Part link0(0,0,0,-1,1);
    EvolvixModel__Link_Action_To_Part link1(1,1,0,-1,1);
    EvolvixModel__Link_Action_To_Part link2(2,2,0,-1,1);
    EvolvixModel__Link_Action_To_Part link3(3,3,0,-1,1);
    EvolvixModel__Link_Action_To_Part link4(4,4,0,-1,1);
    EvolvixModel__Link_Action_To_Part link5(5,5,0,-1,1);
    EvolvixModel__Link_Action_To_Part link6(6,6,0,-1,1);
    EvolvixModel__Link_Action_To_Part link7(7,7,0,-1,1);
    EvolvixModel__Link_Action_To_Part link8(8,8,0,-1,1);
    EvolvixModel__Link_Action_To_Part link9(9,9,0,-1,1);
    EvolvixModel__Link_Action_To_Part link10(10,10,0,-1,1);
    EvolvixModel__Link_Action_To_Part link11(11,11,0,-1,1);
    EvolvixModel__Link_Action_To_Part link12(12,12,0,-1,1);
    EvolvixModel__Link_Action_To_Part link13(13,13,0,-1,1);
    EvolvixModel__Link_Action_To_Part link14(14,14,0,-1,1);
    EvolvixModel__Link_Action_To_Part link15(15,15,0,-1,1);
    EvolvixModel__Link_Action_To_Part link16(16,16,0,-1,1);
    EvolvixModel__Link_Action_To_Part link17(17,17,0,-1,1);
    EvolvixModel__Link_Action_To_Part link18(18,18,0,-1,1);
    
    EvolvixModel__Link_Action_To_Part link19(19,0,1,-1,1);
    EvolvixModel__Link_Action_To_Part link20(20,1,2,-1,1);
    EvolvixModel__Link_Action_To_Part link21(21,2,3,-1,1);
    EvolvixModel__Link_Action_To_Part link22(22,3,4,-1,1);
    EvolvixModel__Link_Action_To_Part link23(23,4,5,-1,1);
    EvolvixModel__Link_Action_To_Part link24(24,5,6,-1,1);
    EvolvixModel__Link_Action_To_Part link25(25,6,7,-1,1);
    EvolvixModel__Link_Action_To_Part link26(26,7,8,-1,1);
    EvolvixModel__Link_Action_To_Part link27(27,8,9,-1,1);
    EvolvixModel__Link_Action_To_Part link28(28,9,10,-1,1);
    EvolvixModel__Link_Action_To_Part link29(29,10,11,-1,1);
    EvolvixModel__Link_Action_To_Part link30(30,11,12,-1,1);
    EvolvixModel__Link_Action_To_Part link31(31,12,13,-1,1);
    EvolvixModel__Link_Action_To_Part link32(32,13,14,-1,1);
    EvolvixModel__Link_Action_To_Part link33(33,14,15,-1,1);
    EvolvixModel__Link_Action_To_Part link34(34,15,16,-1,1);
    EvolvixModel__Link_Action_To_Part link35(35,16,17,-1,1);
    EvolvixModel__Link_Action_To_Part link36(36,17,18,-1,1);
    EvolvixModel__Link_Action_To_Part link37(37,18,19,-1,1);
    
    EvolvixModel__Link_Action_To_Part link38(38,0,2,1,1);
    EvolvixModel__Link_Action_To_Part link39(39,1,3,1,1);
    EvolvixModel__Link_Action_To_Part link40(40,2,4,1,1);
    EvolvixModel__Link_Action_To_Part link41(41,3,5,1,1);
    EvolvixModel__Link_Action_To_Part link42(42,4,6,1,1);
    EvolvixModel__Link_Action_To_Part link43(43,5,7,1,1);
    EvolvixModel__Link_Action_To_Part link44(44,6,8,1,1);
    EvolvixModel__Link_Action_To_Part link45(45,7,9,1,1);
    EvolvixModel__Link_Action_To_Part link46(46,8,10,1,1);
    EvolvixModel__Link_Action_To_Part link47(47,9,11,1,1);
    EvolvixModel__Link_Action_To_Part link48(48,10,12,1,1);
    EvolvixModel__Link_Action_To_Part link49(49,11,13,1,1);
    EvolvixModel__Link_Action_To_Part link50(50,12,14,1,1);
    EvolvixModel__Link_Action_To_Part link51(51,13,15,1,1);
    EvolvixModel__Link_Action_To_Part link52(52,14,16,1,1);
    EvolvixModel__Link_Action_To_Part link53(53,15,17,1,1);
    EvolvixModel__Link_Action_To_Part link54(54,16,18,1,1);
    EvolvixModel__Link_Action_To_Part link55(55,17,19,1,1);
    EvolvixModel__Link_Action_To_Part link56(56,18,20,1,1);
    
    Evolvix_Internal_Representation Parsed_Model;
    
    Parsed_Model.Parts.insert(partH2O);
    Parsed_Model.Parts.insert(partA);
    Parsed_Model.Parts.insert(partB);
    Parsed_Model.Parts.insert(partC);
    Parsed_Model.Parts.insert(partD);
    Parsed_Model.Parts.insert(partE);
    Parsed_Model.Parts.insert(partF);
    Parsed_Model.Parts.insert(partG);
    Parsed_Model.Parts.insert(partH);
    Parsed_Model.Parts.insert(partI);
    Parsed_Model.Parts.insert(partJ);
    Parsed_Model.Parts.insert(partK);
    Parsed_Model.Parts.insert(partL);
    Parsed_Model.Parts.insert(partM);
    Parsed_Model.Parts.insert(partN);
    Parsed_Model.Parts.insert(partO);
    Parsed_Model.Parts.insert(partP);
    Parsed_Model.Parts.insert(partQ);
    Parsed_Model.Parts.insert(partR);
    Parsed_Model.Parts.insert(partS);
    Parsed_Model.Parts.insert(partT);

    
    Parsed_Model.Actions.insert(actionB);
    Parsed_Model.Actions.insert(actionC);
    Parsed_Model.Actions.insert(actionD);
    Parsed_Model.Actions.insert(actionE);
    Parsed_Model.Actions.insert(actionF);
    Parsed_Model.Actions.insert(actionG);
    Parsed_Model.Actions.insert(actionH);
    Parsed_Model.Actions.insert(actionI);
    Parsed_Model.Actions.insert(actionJ);
    Parsed_Model.Actions.insert(actionK);
    Parsed_Model.Actions.insert(actionL);
    Parsed_Model.Actions.insert(actionM);
    Parsed_Model.Actions.insert(actionN);
    Parsed_Model.Actions.insert(actionO);
    Parsed_Model.Actions.insert(actionP);
    Parsed_Model.Actions.insert(actionQ);
    Parsed_Model.Actions.insert(actionR);
    Parsed_Model.Actions.insert(actionS);
    Parsed_Model.Actions.insert(actionT);
    
    Parsed_Model.Links_Action_To_Part.insert(link0);
    Parsed_Model.Links_Action_To_Part.insert(link1);
    Parsed_Model.Links_Action_To_Part.insert(link2);
    Parsed_Model.Links_Action_To_Part.insert(link3);
    Parsed_Model.Links_Action_To_Part.insert(link4);
    Parsed_Model.Links_Action_To_Part.insert(link5);
    Parsed_Model.Links_Action_To_Part.insert(link6);
    Parsed_Model.Links_Action_To_Part.insert(link7);
    Parsed_Model.Links_Action_To_Part.insert(link8);
    Parsed_Model.Links_Action_To_Part.insert(link9);
    Parsed_Model.Links_Action_To_Part.insert(link10);
    Parsed_Model.Links_Action_To_Part.insert(link11);
    Parsed_Model.Links_Action_To_Part.insert(link12);
    Parsed_Model.Links_Action_To_Part.insert(link13);
    Parsed_Model.Links_Action_To_Part.insert(link14);
    Parsed_Model.Links_Action_To_Part.insert(link15);
    Parsed_Model.Links_Action_To_Part.insert(link16);
    Parsed_Model.Links_Action_To_Part.insert(link17);
    Parsed_Model.Links_Action_To_Part.insert(link18);
    Parsed_Model.Links_Action_To_Part.insert(link19);
    Parsed_Model.Links_Action_To_Part.insert(link20);
    Parsed_Model.Links_Action_To_Part.insert(link21);
    Parsed_Model.Links_Action_To_Part.insert(link22);
    Parsed_Model.Links_Action_To_Part.insert(link23);
    Parsed_Model.Links_Action_To_Part.insert(link24);
    Parsed_Model.Links_Action_To_Part.insert(link25);
    Parsed_Model.Links_Action_To_Part.insert(link26);
    Parsed_Model.Links_Action_To_Part.insert(link27);
    Parsed_Model.Links_Action_To_Part.insert(link28);
    Parsed_Model.Links_Action_To_Part.insert(link29);
    Parsed_Model.Links_Action_To_Part.insert(link30);
    Parsed_Model.Links_Action_To_Part.insert(link31);
    Parsed_Model.Links_Action_To_Part.insert(link32);
    Parsed_Model.Links_Action_To_Part.insert(link33);
    Parsed_Model.Links_Action_To_Part.insert(link34);
    Parsed_Model.Links_Action_To_Part.insert(link35);
    Parsed_Model.Links_Action_To_Part.insert(link36);
    Parsed_Model.Links_Action_To_Part.insert(link37);
    Parsed_Model.Links_Action_To_Part.insert(link38);
    Parsed_Model.Links_Action_To_Part.insert(link39);
    Parsed_Model.Links_Action_To_Part.insert(link40);
    Parsed_Model.Links_Action_To_Part.insert(link41);
    Parsed_Model.Links_Action_To_Part.insert(link42);
    Parsed_Model.Links_Action_To_Part.insert(link43);
    Parsed_Model.Links_Action_To_Part.insert(link44);
    Parsed_Model.Links_Action_To_Part.insert(link45);
    Parsed_Model.Links_Action_To_Part.insert(link46);
    Parsed_Model.Links_Action_To_Part.insert(link47);
    Parsed_Model.Links_Action_To_Part.insert(link48);
    Parsed_Model.Links_Action_To_Part.insert(link49);
    Parsed_Model.Links_Action_To_Part.insert(link50);
    Parsed_Model.Links_Action_To_Part.insert(link51);
    Parsed_Model.Links_Action_To_Part.insert(link52);
    Parsed_Model.Links_Action_To_Part.insert(link53);
    Parsed_Model.Links_Action_To_Part.insert(link54);
    Parsed_Model.Links_Action_To_Part.insert(link55);
    Parsed_Model.Links_Action_To_Part.insert(link56);
    
    SSA_Sim.Initialize(Parsed_Model);
    SSA_Sim.Set_Time_Stop(10);
    
    
    TSM.Initialize(SSA_Sim, TS_Container);
    
    SSA_Sim.Start(TSM);
}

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
 
