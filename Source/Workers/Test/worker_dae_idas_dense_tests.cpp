//
//  @file  Worker_DAE_IDAS_Dense_Tests.cpp
//
//  Licensing of this file is governed by the Evolvix Contributors License Agreement
//  as described at http://evolvix.org/intro/legal
//
//  The license chosen for this file is the BSD-3-Clause
//  ( http://opensource.org/licenses/BSD-3-Clause ):
//
//  Copyright (c) 7/11/13  Authors and contributors as listed in the corresponding
//                code repository of this file and associated organizations if applicable.
//                All rights reserved.
//////////////////////////////////////////////////////////////////////////////
//  Redistribution and use in source and binary forms, with or without modification,
//  are permitted provided that the following conditions are met:
//   - Redistributions of source code must retain the above copyright notice,
//     this list of conditions and the following disclaimer.
//   - Redistributions in binary form must reproduce the above copyright notice,
//     this list of conditions and the following disclaimer in the documentation
//     and/or other materials provided with the distribution.
//   - Neither the names of authors nor the names of their organizations nor
//     the names of other contributors to the project may be used to endorse or promote
//     products derived from this software without specific prior written permission.
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
//  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
//  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
//  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
//  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
//  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
//  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
//  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
//  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
//  OF THE POSSIBILITY OF SUCH DAMAGE.
//////////////////////////////////////////////////////////////////////////////

#include <vector>
#include <string>
#include <fstream>

#include "gtest/gtest.h"

#include "Evolvix_Headers/evolvix.hpp"
#include "Evolvix_Headers/Model_Analyzer/DAE_IDAS_Dense/dae_idas_dense.hpp"
#include "Evolvix_Headers/Model_Analyzer/model_analyzer.hpp"
#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/timeseries_values_observer.hpp"
#include "Evolvix_Headers/internal_rep.hpp"


TEST(myCase, myTest) {
    EXPECT_EQ(3,3);
}

/*
struct DAE_Fixture {
    Evolvix::Worker Worker_DAE;
    Evolvix::Internal_Rep::Protobuf::Quest Quest_ProtoBuf;

    size_t NumberOfParts;                    // number of parts
    std::vector<double> Initial_Amounts;      // initial y components
    std::vector<double> Absolute_Tolerance;  // absolute Tolerance
    double Relative_Tolerance;               // scalar relative tolerance
    double Time_Start;                     // Initial Time
    double Time_Stop;                        // Stop Time
    double InitialStepsize;                  // Initial Stepsize
    std::vector<std::string> Part_Memo_IDs;
    std::vector<std::string> muEquations;
    
    Simulation_Category *SimCat_ProtoBuf;
    Part_Category* PartCat_ProtoBuf;
    TimeSeries_Category* TSCat_ProtoBuf;
    
    void AddNewPartToProto(double Init_Value, std::string Memo_Name, std::string UserIndex_Name){

        Item_ID_Core *Item_ProtoBuf = new Item_ID_Core;
        String_Source *String_ProtoBuf = new String_Source;
        Field_Part_Population *Part_ProtoBuf = new Field_Part_Population;
        
        
        PartCat_ProtoBuf =  Quest_ProtoBuf.add_part();
        
        Item_ProtoBuf->set_memo_id(Memo_Name);
        Item_ProtoBuf->set_current_id(Quest_ProtoBuf.part_size()-1);
        
        Quest_ProtoBuf.mutable_part(Quest_ProtoBuf.part_size()-1)->
        mutable_general()->mutable_is()->mutable_identity()->
        set_allocated_item_id(Item_ProtoBuf);
        
        
        String_ProtoBuf->set_value_current(UserIndex_Name);
        
        Quest_ProtoBuf.mutable_part(Quest_ProtoBuf.part_size()-1)->
        mutable_general()->mutable_is()->mutable_identity()->
        set_allocated_userindex(String_ProtoBuf);
        
        Part_ProtoBuf->set_amount_initial_population(Init_Value);
        
        Quest_ProtoBuf.mutable_part(Quest_ProtoBuf.part_size()-1)->
        mutable_specific()->mutable_does()->
        set_allocated_population(Part_ProtoBuf);
    

    }
    
    bool to_bool(std::string const& s) {
        return s != "0";
    }
    
    void AddNewTimeSeriesToProto(
                                  Evolvix::Part_ID Observed_Part,   // Part_ID
                                  
                                  double StartTime,                 // Time_Start
                                  
                                  double StopTime,                  // EndTime
                                  
                                  double LowerLimit,                // LowerLimit_Value
                                  
                                  double UpperLimit,                // UpperLimit_Value
                                  
                                  Evolvix::int32 Error_ComputationMethod_ID,// ChangesExceeding_Measure [ DEFAULT = 0 ]
                                  
                                  size_t ErrorTolerance,            // ChangesExceeding Limit_1 [ DEFAULT = 0 ]
                                  
                                  size_t ErrorTolerance_2,          // ChangesExceeding Limit_2 [ DEFAULT = 0 ]
                                  
                                  double ReportingTime_Interval,    // ReportingTime_Interval [ DEFAULT = 0 ]
                                 
                                  std::string Crossing_Times,       // Record_Amounts_When_Crossing_Times [ DEFAULT empty ]
                                  
                                  std::string Crossing_Amounts,     // Record_Times_When_Crossing_values [ DEFAULT empty ]
                                  
                                  double File_type,                 // File_Type [ DEFAULT = 0 ]
                                  
                                  std::string Filename )              // File_Name  [ DEFAULT empty ]
    {


        Item_ID_Core *Item_ProtoBuf = new Item_ID_Core;
        Field_TimeSeries_Amount_Details *TS_ProtoBuf = new Field_TimeSeries_Amount_Details;
        
        
        TSCat_ProtoBuf =  Quest_ProtoBuf.add_timeseries();
        
        
        Item_ProtoBuf->set_current_id(Quest_ProtoBuf.timeseries_size()-1);
       
        Quest_ProtoBuf.mutable_timeseries(Quest_ProtoBuf.timeseries_size()-1)
        ->mutable_general()->mutable_is()->mutable_identity()
        ->set_allocated_item_id(Item_ProtoBuf);
        
        
        TS_ProtoBuf->mutable_observed_part()->mutable_item_id()->set_current_id(Observed_Part);
        TS_ProtoBuf->set_starttime(StartTime);
        TS_ProtoBuf->set_stoptime(StopTime);
        TS_ProtoBuf->set_lowerlimit(LowerLimit);
        TS_ProtoBuf->set_upperlimit(UpperLimit);
        TS_ProtoBuf->set_reportingtime_interval(ReportingTime_Interval);
        TS_ProtoBuf->set_record_value_when_crossing_times(Crossing_Times);
        TS_ProtoBuf->set_record_time_when_crossing_amounts(Crossing_Amounts);
        TS_ProtoBuf->set_file_name(Filename);
        
        Quest_ProtoBuf.mutable_timeseries(Quest_ProtoBuf.timeseries_size()-1)
        ->mutable_specific()->mutable_does()
        ->set_allocated_amount_details(TS_ProtoBuf);
    }
    
    void AddSimulator_DAE(
                         double Relative_Tolerance,
                         double Time_Start,
                         double Time_Stop,
                         double InitialStepsize,
                         std::vector<std::string> muEquations
                         )
    {
        
        Simulation_Is_Section_Fields *SimIs_ProtoBuf = new Simulation_Is_Section_Fields ;
        Simulation_Does_Section_Fields *SimDoes_ProtoBuf = new Simulation_Does_Section_Fields;
        Field_Simulation_Details_DAE_IDAS_dense *DAE_IDAS_ProtoBuf = new Field_Simulation_Details_DAE_IDAS_dense;
        Item_ID_Core *Item_ProtoBuf = new Item_ID_Core;
        
        SimCat_ProtoBuf =  Quest_ProtoBuf.add_simulation(); // Use the new Call 2014: create a new EIR_2014::SimulationTask (QuestRun_ptr) ...
        
        Item_ProtoBuf->set_current_id(Quest_ProtoBuf.simulation_size()-1);
        Quest_ProtoBuf.mutable_simulation(Quest_ProtoBuf.simulation_size()-1)
        ->mutable_general()->mutable_is()->mutable_identity()
        ->set_allocated_item_id(Item_ProtoBuf);
        
        SimDoes_ProtoBuf->set_time_start(Time_Start);
        SimDoes_ProtoBuf->set_time_stop(Time_Stop);
        Quest_ProtoBuf.mutable_simulation(Quest_ProtoBuf.simulation_size()-1)
        ->mutable_specific()
        ->set_allocated_does(SimDoes_ProtoBuf);
        
        
        SimIs_ProtoBuf->set_simulation_type("DAE_IDAS_Dense");
        Quest_ProtoBuf.mutable_simulation(Quest_ProtoBuf.simulation_size()-1)
        ->mutable_specific()
        ->set_allocated_is(SimIs_ProtoBuf);
        
        DAE_IDAS_ProtoBuf->set_initialstepsize(InitialStepsize);
        DAE_IDAS_ProtoBuf->set_relativetolerance(Relative_Tolerance);
        for (int i = 0; i < muEquations.size(); i++){DAE_IDAS_ProtoBuf->add_dae_equation_muparserstring(muEquations[i].c_str());}
        
        Quest_ProtoBuf.mutable_simulation(Quest_ProtoBuf.simulation_size()-1)
        ->mutable_specific()
        ->mutable_is()
        ->set_allocated_details_dae_idas_dense(DAE_IDAS_ProtoBuf);
        
    }

};

BOOST_FIXTURE_TEST_SUITE(DAE_IDAS_Dense_Test_Suite, DAE_Fixture)

BOOST_AUTO_TEST_CASE(Predator_Prey_Model) {
    //std::string Filename = "ProtoTest";
    //std::fstream output(Filename.c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
    Evolvix::Internal_Rep::Interface_Output InterData(&Quest_ProtoBuf);
    
    ////////////////////////////////////////////////////////////////////////////////
    //PREDATOR-PREY MODEL
    
    std::cout << "STARTING PARTS" << std::endl;
    
    AddNewPartToProto(15, "Rabbits", "0.0.1");
    AddNewPartToProto(4, "Foxes", "0.0.2");
    
    std::cout << "STARTING SIMULATION" << std::endl;

    muEquations.push_back("-Rabbitsd + 0.65*Rabbits - 0.10*Rabbits*Foxes");
    muEquations.push_back("-Foxesd + 0.06*Rabbits*Foxes - 0.32*Foxes");
    
    AddSimulator_DAE(
                    1.0e-4,     // Relative Tolerance
                    0,          // Time Start
                    50,         // Time Stop
                    1,          // InitialStepsize
                    muEquations // Equations
                    );

    std::cout << "STARTING TIMESERIES" << std::endl;
    
    AddNewTimeSeriesToProto(
                          0,          // Part_ID
                          
                          0,          // Time_Start
                          
                          50,         // EndTime
                          
                          0,          // LowerLimit_Value
                          
                          0,          // UpperLimit_Value
                          
                          0,          // ChangesExceeding_Measure
                          
                          0,          // ChangesExceeding Limit_1
                          
                          0,          // ChangesExceeding Limit_2
                          
                          0,          // ReportingTime_Interval
                          
                          "",         // Record_Amounts_When_Crossing_Times
                          
                          "",         // Record_Times_When_Crossing_values
                          
                          0,          // File_Type
                          
                          "");// File_Name
    
    
    AddNewTimeSeriesToProto(
                            1,          // Part_ID
                            
                            0,          // Time_Start
                            
                            50,         // EndTime
                            
                            0,          // LowerLimit_Value
                            
                            0,          // UpperLimit_Value
                            
                            0,          // ChangesExceeding_Measure
                            
                            0,          // ChangesExceeding Limit_1
                            
                            0,          // ChangesExceeding Limit_2
                            
                            0,          // ReportingTime_Interval
                            
                            "",         // Record_Amounts_When_Crossing_Times
                            
                            "",         // Record_Times_When_Crossing_values
                            
                            0,          // File_Type
                            
                            "");// File_Name

    
    ////////////////////////////////////////////////////////////////////////////////
    
    std::cout << Quest_ProtoBuf.DebugString();
    
    Worker_DAE.Initialize(InterData);
    Worker_DAE.Start();

}
BOOST_AUTO_TEST_CASE(Roberts_Model) {
    Evolvix::Internal_Rep::Interface_Output InterData(&Quest_ProtoBuf);
    ////////////////////////////////////////////////////////////////////////////////
    //ROBERTS MODEL
    
    muEquations.push_back("- Mol_Ad - 0.04*Mol_A + 1.0e4*Mol_B*Mol_C");
    muEquations.push_back("- Mol_Bd + 0.04*Mol_A - 1.0e4*Mol_B*Mol_C - 3.0e7*Mol_B*Mol_B");
    muEquations.push_back("- Mol_Cd + 3.0e7*Mol_B*Mol_B");
    muEquations.push_back("Mol_A + Mol_B + Mol_C - 1");
    
    AddNewPartToProto(1.0, "Mol_A", "0.0.1");
    AddNewPartToProto(0.0, "Mol_B", "0.0.2");
    AddNewPartToProto(1.0, "Mol_C", "0.0.3");

    
    std::cout << "STARTING SIMULATION" << std::endl;
    
    AddSimulator_DAE(
                     1.0e-4,     // Relative Tolerance
                     0,          // Time Start
                     1.e6,         // Time Stop
                     0.04,          // InitialStepsize
                     muEquations // Equations
                     );
    
     AddNewTimeSeriesToProto(
     0,          // Part_ID
     
     0,          // Time_Start
     
     1.e6,         // EndTime
     
     0,          // LowerLimit_Value
     
     0,          // UpperLimit_Value
     
     0,          // ChangesExceeding_Measure
     
     0,          // ChangesExceeding Limit_1
     
     0,          // ChangesExceeding Limit_2
     
     0,          // ReportingTime_Interval
     
     "",         // Record_Amounts_When_Crossing_Times
     
     "",         // Record_Times_When_Crossing_values
     
     0,          // File_Type
     
     "");// File_Name
     
     
     AddNewTimeSeriesToProto(
     1,          // Part_ID
     
     0,          // Time_Start
     
     1.e6,         // EndTime
     
     0,          // LowerLimit_Value
     
     0,          // UpperLimit_Value
     
     0,          // ChangesExceeding_Measure
     
     0,          // ChangesExceeding Limit_1
     
     0,          // ChangesExceeding Limit_2
     
     0,          // ReportingTime_Interval
     
     "",         // Record_Amounts_When_Crossing_Times
     
     "",         // Record_Times_When_Crossing_values
     
     0,          // File_Type
     
     "");// File_Name
    
    
     AddNewTimeSeriesToProto(
     2,          // Part_ID
     
     0,          // Time_Start
     
     1.e6,         // EndTime
     
     0,          // LowerLimit_Value
     
     0,          // UpperLimit_Value
     
     0,          // ChangesExceeding_Measure
     
     0,          // ChangesExceeding Limit_1
     
     0,          // ChangesExceeding Limit_2
     
     0,          // ReportingTime_Interval
     
     "",         // Record_Amounts_When_Crossing_Times
     
     "",         // Record_Times_When_Crossing_values
     
     0,          // File_Type
     
     "");// File_Name
    
    Worker_DAE.Initialize(InterData);
    Worker_DAE.Start();
    
}


BOOST_AUTO_TEST_SUITE_END()

*/