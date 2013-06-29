
#include "boost/test/unit_test.hpp"

#include "Evolvix_Headers/Model_Analyzer/DAE_IDAS_Dense/DAE_IDAS_Dense.hpp"
#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp"
#include "Evolvix_Headers/Worker.hpp"
#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amounts_Manager.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Interface.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Mock_Internal_Rep.hpp"
#include "Evolvix_ProtoBuf_Special.pb.h"
#include <vector>
#include <string>
#include <fstream>

using namespace Evolvix::Internal_Rep::Protobuf;

struct DAE_Fixture {
    Evolvix::Internal_Rep::Interface InterData;
    Evolvix::Worker Worker_DAE;
    Mock_Internal_Rep EIR;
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
        Item_Sections *ItemSec_ProtoBuf = new Item_Sections ;
        Item_Is_Section_Fields *ItemIs_ProtoBuf = new Item_Is_Section_Fields ;
        Field_Identity_of_Item *ItemField_ProtoBuf = new Field_Identity_of_Item ;
        Item_ID_Core *Item_ProtoBuf = new Item_ID_Core;
        String_Source *String_ProtoBuf = new String_Source;
        
        Part_Sections *PartSec_ProtoBuf = new Part_Sections ;
        Part_Does_Section_Fields *PartDoes_ProtoBuf = new Part_Does_Section_Fields ;
        Field_Part_Population *Part_ProtoBuf = new Field_Part_Population;
        
        PartCat_ProtoBuf =  Quest_ProtoBuf.add_part();
        Item_ProtoBuf->set_memo_id(Memo_Name);
        Item_ProtoBuf->set_current_id(Quest_ProtoBuf.part_size()-1);
        ItemField_ProtoBuf->set_allocated_item_id(Item_ProtoBuf);
        
        String_ProtoBuf->set_value_current(UserIndex_Name);
        ItemField_ProtoBuf->set_allocated_userindex(String_ProtoBuf);
        
        
        ItemIs_ProtoBuf->set_allocated_identity(ItemField_ProtoBuf);
        ItemSec_ProtoBuf->set_allocated_is(ItemIs_ProtoBuf);
        PartCat_ProtoBuf->set_allocated_general(ItemSec_ProtoBuf);

        Part_ProtoBuf->set_amount_initial_population(Init_Value);
        PartDoes_ProtoBuf->set_allocated_population(Part_ProtoBuf);
        PartSec_ProtoBuf->set_allocated_does(PartDoes_ProtoBuf);
        PartCat_ProtoBuf->set_allocated_specific(PartSec_ProtoBuf);

    }
    
    bool to_bool(std::string const& s) {
        return s != "0";
    }
    
    void AddNewTimeSeriesToProto(
                                  Evolvix::Part_ID Observed_Part,   // Part_ID
                                 
                                  bool TS_Type,                     // TS_type False :No_AmountLimits True:Amount_Limits [ DEFAULT = 0 ];
                                  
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

        Item_Sections *ItemSec_ProtoBuf = new Item_Sections ;
        Item_Is_Section_Fields *ItemIs_ProtoBuf = new Item_Is_Section_Fields ;
        Field_Identity_of_Item *ItemField_ProtoBuf = new Field_Identity_of_Item ;
        Item_ID_Core *Item_ProtoBuf = new Item_ID_Core;
        
        TimeSeries_Sections *TSSec_ProtoBuf = new TimeSeries_Sections ;
        TimeSeries_Does_Section_Fields *TSDoes_ProtoBuf = new TimeSeries_Does_Section_Fields ;
        Field_TimeSeries_Amount_Details *TS_ProtoBuf = new Field_TimeSeries_Amount_Details;
        
        TSCat_ProtoBuf =  Quest_ProtoBuf.add_timeseries();
        Item_ProtoBuf->set_current_id(Quest_ProtoBuf.timeseries_size()-1);
        ItemField_ProtoBuf->set_allocated_item_id(Item_ProtoBuf);
        ItemIs_ProtoBuf->set_allocated_identity(ItemField_ProtoBuf);
        ItemSec_ProtoBuf->set_allocated_is(ItemIs_ProtoBuf);
        TSCat_ProtoBuf->set_allocated_general(ItemSec_ProtoBuf);
        
        TS_ProtoBuf->mutable_observed_part()->mutable_item_id()->set_current_id(Observed_Part);
        TS_ProtoBuf->set_timeseries_type(TS_Type);
        TS_ProtoBuf->set_starttime(StartTime);
        TS_ProtoBuf->set_stoptime(StopTime);
        TS_ProtoBuf->set_lowerlimit(LowerLimit);
        TS_ProtoBuf->set_upperlimit(UpperLimit);
        TS_ProtoBuf->set_reportingtime_interval(ReportingTime_Interval);
        TS_ProtoBuf->set_record_value_when_crossing_times(Crossing_Times);
        TS_ProtoBuf->set_record_time_when_crossing_amounts(Crossing_Amounts);
        TS_ProtoBuf->set_file_name(Filename);

        TSDoes_ProtoBuf->set_allocated_amount_details(TS_ProtoBuf);
        TSSec_ProtoBuf->set_allocated_does(TSDoes_ProtoBuf);
        TSCat_ProtoBuf->set_allocated_specific(TSSec_ProtoBuf);
        
    }
    
    void AddSimulator_DAE(
                         double Relative_Tolerance,
                         double Time_Start,
                         double Time_Stop,
                         double InitialStepsize,
                         std::vector<std::string> muEquations
                         )
    {
        Simulation_Sections *SimSec_ProtoBuf =  new Simulation_Sections ;
        Simulation_Is_Section_Fields *SimIs_ProtoBuf = new Simulation_Is_Section_Fields ;
        Simulation_Does_Section_Fields *SimDoes_ProtoBuf = new Simulation_Does_Section_Fields;
        Field_Simulation_Details_DAE_IDAS_dense *DAE_IDAS_ProtoBuf = new Field_Simulation_Details_DAE_IDAS_dense;
        
        SimCat_ProtoBuf =  Quest_ProtoBuf.add_simulation();
        
        SimDoes_ProtoBuf->set_time_start(Time_Start);
        SimDoes_ProtoBuf->set_time_stop(Time_Stop);
        
        DAE_IDAS_ProtoBuf->set_initialstepsize(InitialStepsize);
        DAE_IDAS_ProtoBuf->set_relativetolerance(Relative_Tolerance);
        
        for (int i = 0; i < muEquations.size(); i++){
            DAE_IDAS_ProtoBuf->add_dae_equation_muparserstring(muEquations[i].c_str());
        }
        
        SimIs_ProtoBuf->set_allocated_details_dae_idas_dense(DAE_IDAS_ProtoBuf);
        SimSec_ProtoBuf->set_allocated_is(SimIs_ProtoBuf);
        SimSec_ProtoBuf->set_allocated_does(SimDoes_ProtoBuf);
        SimCat_ProtoBuf->set_allocated_specific(SimSec_ProtoBuf);
        
    }

};

BOOST_FIXTURE_TEST_SUITE(DAE_IDAS_Dense_Test_Suite, DAE_Fixture)

BOOST_AUTO_TEST_CASE(Predator_Prey_Model) {
    std::string Filename = "ProtoTest";
    std::fstream output(Filename.c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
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
                          
                          0,          // TS_type 0:No_AmountLimits 1:Amount_Limits
                          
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
                            
                            0,          // TS_type 0:No_AmountLimits 1:Amount_Limits
                            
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
    
    
    
    if(!Quest_ProtoBuf.SerializeToOstream(&output)){
        std::cout << "not returning anything lel";
    }
    std::cout << Quest_ProtoBuf.DebugString();
    
    output.close();
    
    EIR.Task_input(0,
                    1,
                    true,
                    1);
    
    InterData.Link(EIR, Filename.c_str());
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
