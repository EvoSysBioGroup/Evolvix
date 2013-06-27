
#include "boost/test/unit_test.hpp"

#include "Evolvix_Headers/Model_Analyzer/DAE_IDAS_Dense/DAE_IDAS_Dense.hpp"
#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp"
#include "Evolvix_Headers/Worker/Worker.hpp"
#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amounts_Manager.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Interface.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Mock_Internal_Rep.hpp"
#include "Evolvix_ProtoBuf_Special.pb.h"
#include <vector>
#include <string>
#include <fstream>

struct DAE_Fixture {
    Evolvix::Internal_Rep::Interface InterData;
    Evolvix::Worker Worker_DAE;
    Mock_Internal_Rep EIR;
    Evolvix::Internal_Rep::Protobuf::Quest Quest_ProtoBuf;
    Evolvix::Internal_Rep::Protobuf::Field_Simulation_Details_DAE_IDAS_dense DAE_IDAS_ProtoBuf;
    Evolvix::Internal_Rep::Protobuf::Simulation_Is_Section_Fields DAE_Sec_ProtoBuf;
    Evolvix::Internal_Rep::Protobuf::Simulation_Does_Section_Fields Time_ProtoBuf;
    Evolvix::Internal_Rep::Protobuf::Field_Part_Population Part_ProtoBuf;

    Evolvix::Internal_Rep::Protobuf::Simulation_Category SimCat_ProtoBuf;
    Evolvix::Internal_Rep::Protobuf::Simulation_Sections SimSec_ProtoBuf;

    size_t NumberOfParts;                    // number of parts
    std::vector<double> Initial_Amounts;      // initial y components
    std::vector<double> Absolute_Tolerance;  // absolute Tolerance
    double Relative_Tolerance;               // scalar relative tolerance
    double Time_Start;                     // Initial Time
    double Time_Stop;                        // Stop Time
    double InitialStepsize;                  // Initial Stepsize
    std::vector<std::string> Part_Memo_IDs;
    std::vector<std::string> muEquations;

};

BOOST_FIXTURE_TEST_SUITE(DAE_IDAS_Dense_Test_Suite, DAE_Fixture)

BOOST_AUTO_TEST_CASE(Predator_Prey_Model) {
    std::fstream output("ProtoTest", std::ios::out | std::ios::binary);
    std::cout << "lelel face" << std::endl;
    Quest_ProtoBuf.add_part();
    Quest_ProtoBuf.add_simulation();
    Quest_ProtoBuf.SerializeToOstream(&output);
    
    if(SimCat_ProtoBuf.has_specific()){
    std::cout << "owowowowow" << std::endl;
    }
    if(SimSec_ProtoBuf.has_does() && SimSec_ProtoBuf.has_is()){
      std::cout << "lelelelel" << std::endl;      
    };
    
    if(DAE_Sec_ProtoBuf.has_details_dae_idas_dense()){
       std::cout << "hueheuheuh" << std::endl;        
    }
    
    Time_ProtoBuf.set_time_start(0.0);
    Time_ProtoBuf.set_time_stop(50);
    Time_ProtoBuf.SerializeToOstream(&output);
    
    ////////////////////////////////////////////////////////////////////////////////
    //PREDATOR-PREY MODEL
    
    NumberOfParts = 2;
    Part_ProtoBuf.add_amount_initial_population(15);
    Part_ProtoBuf.add_amount_initial_population(4);
    Part_ProtoBuf.add_amount_initial_population(0);
    Part_ProtoBuf.add_amount_initial_population(0);
 //   Part_ProtoBuf.add_part_memoid("Rabbits");
 //   Part_ProtoBuf.add_part_memoid("Foxes");
 //   Part_ProtoBuf.add_part_memoid("xd");
 //   Part_ProtoBuf.add_part_memoid("yd");
    
    Part_ProtoBuf.SerializeToOstream(&output);
    
    DAE_IDAS_ProtoBuf.set_initialstepsize(1);
    DAE_IDAS_ProtoBuf.set_relativetolerance(1.0e-4);
    DAE_IDAS_ProtoBuf.add_dae_equation_muparserstring();
    DAE_IDAS_ProtoBuf.set_dae_equation_muparserstring(0, "-xd + 0.65*Rabbits - 0.10*Rabbits*Foxes");

    DAE_IDAS_ProtoBuf.add_dae_equation_muparserstring();
    DAE_IDAS_ProtoBuf.set_dae_equation_muparserstring(1, "-yd + 0.06*Rabbits*Foxes - 0.32*Foxes");
    
    DAE_IDAS_ProtoBuf.SerializeToOstream(&output);
    Time_ProtoBuf.SerializeToOstream(&output);
    
    Part_Memo_IDs.push_back("Rabbits");
    Part_Memo_IDs.push_back("Foxes");
    Part_Memo_IDs.push_back("xd");
    Part_Memo_IDs.push_back("yd");
    
    EIR.TimeSeries_input(
                          0,          // Part_ID
                          
                          "Rabbits",    // Part_Memo_ID
                          
                          "0.0.1",     //  Part_UserIndex
                          
                          0,          // TS_type 0:No_AmountLimits 1:Amount_Limits
                          
                          0,          // Time_Start
                          
                          50,          // EndTime
                          
                          0,          // LowerLimit_Value
                          
                          0,          // UpperLimit_Value
                          
                          1,          // ChangesExceeding_Measure
                          
                          0.5,          // ChangesExceeding Limit_1
                          
                          0,          // ChangesExceeding Limit_2
                          
                          0,          // ReportingTime_Interval
                          
                          "",         // Record_Amounts_When_Crossing_Times
                          
                          "",         // Record_Times_When_Crossing_values
                          
                          0,          // File_Type
                          
                          "");// File_Name
    
    
    EIR.TimeSeries_input(
                          1,          // Part_ID
                          
                          "Foxes",    // Part_Memo_ID
                          
                          "0.0.2",     //  Part_UserIndex
                          
                          0,          // TS_type 0:No_AmountLimits 1:Amount_Limits
                          
                          0,          // Time_Start
                          
                          50,          // EndTime
                          
                          0,          // LowerLimit_Value
                          
                          0,          // UpperLimit_Value
                          
                          1,          // ChangesExceeding_Measure
                          
                          0.5,          // ChangesExceeding Limit_1
                          
                          0,          // ChangesExceeding Limit_2
                          
                          0,          // ReportingTime_Interval
                          
                          "",         // Record_Amounts_When_Crossing_Times
                          
                          "",         // Record_Times_When_Crossing_values
                          
                          0,          // File_Type
                          
                          "");// File_Name
    
    ////////////////////////////////////////////////////////////////////////////////
    
    EIR.Task_input(0,
                    1,
                    true,
                    1);
    
    EIR.DAE_Input_Index(
                         NumberOfParts,
                         Initial_Amounts,
                         Absolute_Tolerance,
                         Relative_Tolerance,
                         Time_Start,
                         Time_Stop,
                         InitialStepsize,
                         Part_Memo_IDs,
                         muEquations
                         );
    
    
    InterData.Link(EIR);
    Worker_DAE.Initialize(InterData);
    Worker_DAE.Start();
}
BOOST_AUTO_TEST_CASE(Roberts_Model) {
    /*
    ////////////////////////////////////////////////////////////////////////////////
    //ROBERTS MODEL
    Time_Stop = 1.e6;
    InitialStepsize = .04;
    NumberOfParts = 3;
    Initial_Amounts.push_back(1.0);
    Initial_Amounts.push_back(0.0);
    Initial_Amounts.push_back(1.0);
    Initial_Amounts.push_back(-0.04);
    Initial_Amounts.push_back(0.04);
    Initial_Amounts.push_back(0.0);
    
    Part_Memo_IDs.push_back("Mol_A");
    Part_Memo_IDs.push_back("Mol_B");
    Part_Memo_IDs.push_back("Mol_C");
    Part_Memo_IDs.push_back("yd1");
    Part_Memo_IDs.push_back("yd2");
    Part_Memo_IDs.push_back("yd3");
    
    muEquations.push_back("- yd1 - 0.04*Mol_A + 1.0e4*Mol_B*Mol_C");
    muEquations.push_back("- yd2 + 0.04*Mol_A - 1.0e4*Mol_B*Mol_C - 3.0e7*Mol_B*Mol_B");
    muEquations.push_back("- yd3 + 3.0e7*Mol_B*Mol_B");
    muEquations.push_back("Mol_A + Mol_B + Mol_C - 1");
    
     EIR.TimeSeries_input(
     1,          // Part_ID
     
     "Mol_A",    // Part_Memo_ID
     
     "0.0.1",     //  Part_UserIndex
     
     0,          // TS_type 0:No_AmountLimits 1:Amount_Limits
     
     1,          // Time_Start
     
     1.e6,          // EndTime
     
     0,          // LowerLimit_Value
     
     0,          // UpperLimit_Value
     
     1,          // ChangesExceeding_Measure
     
     0,          // ChangesExceeding Limit_1
     
     0,          // ChangesExceeding Limit_2
     
     0,          // ReportingTime_Interval
     
     "",         // Record_Amounts_When_Crossing_Times
     
     "",         // Record_Times_When_Crossing_values
     
     0,          // File_Type
     
     "");// File_Name
     
     
     EIR.TimeSeries_input(
     2,          // Part_ID
     
     "Mol_B",    // Part_Memo_ID
     
     "0.0.2",     //  Part_UserIndex
     
     0,          // TS_type 0:No_AmountLimits 1:Amount_Limits
     
     1,          // Time_Start
     
     1.e6,          // EndTime
     
     0,          // LowerLimit_Value
     
     0,          // UpperLimit_Value
     
     0,          // ChangesExceeding_Measure
     
     0,          // ChangesExceeding Limit_1
     
     0,          // ChangesExceeding Limit_2
     
     5,          // ReportingTime_Interval
     
     "",         // Record_Amounts_When_Crossing_Times
     
     "",         // Record_Times_When_Crossing_values
     
     0,          // File_Type
     
     "");// File_Name
     
     
     EIR.TimeSeries_input(
     3,          // Part_ID
     
     "Mol_C",    // Part_Memo_ID
     
     "0.0.3",     //  Part_UserIndex
     
     0,          // TS_type 0:No_AmountLimits 1:Amount_Limits
     
     1,          // Time_Start
     
     1.e6,          // EndTime
     
     0,          // LowerLimit_Value
     
     0,          // UpperLimit_Value
     
     0,          // ChangesExceeding_Measure
     
     0,          // ChangesExceeding Limit_1
     
     0,          // ChangesExceeding Limit_2
     
     0,          // ReportingTime_Interval
     
     "500,5000,50000,100000",         // Record_Amounts_When_Crossing_Times
     
     "",         // Record_Times_When_Crossing_values
     
     0,          // File_Type
     
     "");// File_Name
     */
}


BOOST_AUTO_TEST_SUITE_END()
