/// 
///  @file  Interfacer_Input.hpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/29/13  Authors and contributors as listed in the corresponding 
///                code repository of this file and associated organizations if applicable.
///                All rights reserved.
////////////////////////////////////////////////////////////////////////////////
///  Redistribution and use in source and binary forms, with or without modification, 
///  are permitted provided that the following conditions are met:
///   - Redistributions of source code must retain the above copyright notice, 
///     this list of conditions and the following disclaimer.
///   - Redistributions in binary form must reproduce the above copyright notice, 
///     this list of conditions and the following disclaimer in the documentation 
///     and/or other materials provided with the distribution.
///   - Neither the names of authors nor the names of their organizations nor 
///     the names of other contributors to the project may be used to endorse or promote 
///     products derived from this software without specific prior written permission.
///  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
///  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED 
///  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. 
///  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, 
///  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, 
///  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, 
///  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF 
///  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE 
///  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED 
///  OF THE POSSIBILITY OF SUCH DAMAGE.
////////////////////////////////////////////////////////////////////////////////
///  @todo      none
///  @bug       none
////////////////////////////////////////////////////////////////////////////////
///  @brief     none
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#ifndef Interface_Tests_Interface_Input_hpp
#define Interface_Tests_Interface_Input_hpp

#include "Evolvix_Headers/Evolvix.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"

#include <Evolvix_Headers/Logger.hpp>
//////////////////////////////////////////////////
//
//  How to do Logging in Evolvix Workers
//
//  Add this on top of any header of Evolvix code using the Logger:
//      #include <Evolvix_Headers/Logger.hpp>
//  Use Logger as:             
//      ELOG( SEVERITY ) << "Log Call_from_FunctionNameID: Logged_Message_Recording_Useful_Info";   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE//
///             The macro does not evaluate the insertion operators unless
///             the message will actually be recorded, so you do not have to
///             worry about unrecorded messages slowing down the code.


#include <boost/lexical_cast.hpp>
#include <boost/unordered_map.hpp>
#include <algorithm>
#include <string>

namespace Evolvix {

namespace Internal_Rep {
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Interface between the Parser and Internal_Rep.
    ///  @details The Parser can use it to add Parts, Actions, rates, etc. to the Internal_Rep.
    ////////////////////////////////////////////////////////////////////////////////
    class Interface_Input {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor.
        ///
        Interface_Input();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Nondefault constructor.
        ///  @param     Quest* which points to a protocol buffer representation of a Quest
        ///
        Interface_Input(Protobuf::Quest* const Internal_Rep_ptr_vpar);
        
        
     
        void Set_Internal_Rep( Protobuf::Quest* const Internal_Rep_ptr_vpar);
        
        
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   If the Part does not already exist in the Internal_Rep, then the Part is created.
        ///  @param     std::string which is the Part's UserName.
        ///  @return    Part_ID of the Part corresponding to the User Name parameter.
        ///
        Part_ID Get_BESTnames_Part_ID(   // Get_BESTnames_Part_ID
                               const Evolvix::Item_ID Namespace_ID_vpar,
                   const std::string& Part_Name_rpar,
                   const std::string& Part_NameUsed_MemoID_rpar,
                       const std::string& Part_Name_Brief_rpar,
                       const std::string& Part_Name_Explicit_rpar,
                       const std::string& Part_Name_Summarizing_rpar,
                       const std::string& Part_Name_Technical_rpar,
                               const std::string& Part_UserIndex_vpar,
                               const std::string& SubCat_Name_rpar,
                               Evolvix::Item_ID SubCat_ID_vpar);
                               
        Part_ID Get_Part_ID(
                               const Evolvix::Item_ID Namespace_ID_vpar,
                               const std::string& Part_Name_rpar,
                               const std::string& Part_UserIndex_vpar,
                               const std::string& SubCat_Name_rpar,
                               Evolvix::Item_ID SubCat_ID_vpar) 
                               
                               
                               /* {
                               
            // Re-direct to real new function:          Get_BESTnames_Part_ID          
             Get_BESTnames_Part_ID(
                                    Namespace_ID_vpar,
                                    Part_Name_rpar,
                                    Part_Name_rpar,  //        Part_NameUsed_MemoID_rpar,
                                    Part_Name_rpar,  //        Part_Name_Brief_rpar,
                                    Part_Name_rpar,  //        Part_Name_Explicit_rpar,
                                    "",     //      Part_Name_Summarizing_rpar,
                                    "",     //      Part_Name_Technical_rpar,
                                    Part_UserIndex_vpar,
                                    SubCat_Name_rpar,
                                    SubCat_ID_vpar) ;
                               
                               
                               
                               }  */
        ;
        
        // TODO: This does not yet work properly
        Part_ID Get_Part_ID_From_String_in_Current_Namespace(  const std::string& Part_Name_rpar );

        
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   Always creates a new action in the Internal_Rep.
        ///  @param     std::string which is the Action's UserName.
        ///  @return    Action_ID of the Action corresponding to the UserName parameter.
        ///
        Action_ID Get_Action_ID(const Evolvix::Item_ID,
                                const std::string&,
                                const std::string&,
                                const std::string&,
                                const Evolvix::Item_ID);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   Always creates a new Simulation in the Internal_Rep.
        ///  @param     std::string which is the Simulation Name.
        ///  @return    Simulation_ID of the Simulation corresponding to the Simulation Name.
        ///
        Simulation_ID Add_Simulation();   //  Old 2015 code
        
        Simulation_ID Add_New_Current_Deterministic_Simulation();
        Simulation_ID Add_New_Current_Stochastic_Simulation();         //     Randomistic 
        
        
        
        bool            Simulation_Exists();  //  => can get Sim_ID
        Simulation_ID   Get_Sim_ID_of_Current_Simulation();  //  Sim_ID
        std::string     Get_MemoID_of_Current_Simulation();  //  MemoID
         
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   Always creates a new TimeSeries in the Internal_Rep.
        ///  @param     std::string which is the TimeSeries Name.
        ///  @return    TimeSeries_ID of the TimeSeries corresponding to the TimeSeries Name .
        ///
        TimeSeries_ID Add_TimeSeries();
        TimeSeries_ID Add_TimeSeries(const std::string& TS_Name_rpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Links a part and an action.
        ///  @param     Action_ID
        ///  @param     Part_ID
        ///
        void Add_Part_Transformation(const Evolvix::Item_ID NamespaceID,
                                     const Evolvix::Action_ID ID,
                                     const std::string& Part_Name,
                                     const std::string& Sign,
                                     const std::string& Amount,
                                     const std::string& Amount_For_Propensity,

                                   const std::string& Interaction_rpar,
                                   
                                   // For dynamically filtering messages as in parser: Debug_Parser_Verbosity >= static_cast<long>(DebugParser__DetailData_Initialization_enum ) 
                                   const long	    Debug_Parser_Verbosity__Current_code_number_vpar , 
                                   const long     DebugParser__DetailData_Initialization_enum_code_number_vpar
                                                   
                                     
                                     
                                     );
                                     
                                     
                                     
                                     
                                     
                                     
                                     
                                     
                                     
                                     
                                     
                                     
                                     
                                     
                                     
        
        void Add_Rate(const std::string& Rate,
                      const Evolvix::Action_ID ID,
                      const Evolvix::Item_ID NamespaceID,
                      const std::string& UserName,
                      const std::string& UserIndex,
                      const std::string& SubCatName,
                      const Evolvix::Item_ID SubCatID);
                      
                      
                      
                      
                      
                      
                      
        

        void Set_EIR__TimeSeries_Details(
                            const Evolvix::TimeSeries_ID& TS_ID,        // TimeSeries_ID
                            const std::string& Observed_Part_Identifier,// Part_Indentifier (Part_ID, Memo_ID, Part_Name)
                            const std::string& RecordFlux,              // RecordFlux   [ DEFAULT = false ]
                            const std::string& PhaseDiagram,            // PhaseDiagram [ DEFAULT = false ]
                            const std::string& StartTime,               // StartTime [ DEFAULT Simulation Start Time ]
                            const std::string& StopTime,                // StopTime [ DEFAULT Simulation Stop Time ]
                            const std::string& LowerLimit,              // LowerLimit_Value [ DEFAULT = 0.1234 ]
                            const std::string& UpperLimit,              // UpperLimit_Value [ DEFAULT = 0.1234 ]
                            const std::string& AccuracyMethod_ID,       // Accuracy [DEFAULT = 0] Relative, Absolute, ErrorOfMagnitude
                            const std::string& AcurracyTolerance,       // AcurracyTolerance [ DEFAULT = 0 ]
                            const std::string& AcurracyTolerance_2,     // AcurracyTolerance_2 [ DEFAULT = 0 ]
                            const std::string& ReportingTime_Interval,  // ReportingTime_Interval [ DEFAULT = 0 ]
                            const std::string& Crossing_Times,          // Crossing_Times [ DEFAULT empty ]
                            const std::string& Crossing_Amounts,        // Crossing_Amounts [ DEFAULT empty ]
                            const std::string& Filename );              // File_Name  [ DEFAULT empty ]
        
        void Set_EIR__Simulation__DAE_IDAS_Details(
             const Evolvix::Simulation_ID&   Sim_ID,
             const std::string&     Relative_Tolerance,
             const std::string&     InitialStepsize);
        
        
        
        void Set_EIR__Simulation__SSA_SDM_Details(  
                            const Simulation_ID, 
                            const Evolvix::int64
                            );
        
        
        
        void Set_EIR__Simulation__Time(
             const Evolvix::Simulation_ID&   Sim_ID,
             const std::string&     Time_Start,
             const std::string&     Time_Stop
             
             
             
             );
        
        void Set_EIR__Part__Amount_Initial(
             const Evolvix::Part_ID PT_ID,
             const std::string& Init_Value,
             const std::string& EvolvixCalc_InitialAmount
             
             );
             
             
      
        
        void Put_EIR_Limitation_CPUtime_SingleRunRepeat_Enforceable  (
        
                const std::string& Compute_Environment_vrpar ,
                const std::string& Limit_CPUtime_statement_vrpar ,
                const std::string& Compute_TaskType_ToWhich_Limit_Applies_vrpar
                
                // Reviewed syntax to level of OOv1  2017-08-10 Lion + Jocy OK with the following:
                //    "Limit watch      CPUtime  to  max " ( TimeInSeconds            		    :["sec/sim"]   )?
                //    "Limit batch      CPUtime  to  max " ( TimeInSeconds                      :["sec/sim"]   )?
                //    "Limit cloud      CPUtime  to  max " ( TimeInSeconds                      :["sec/sim"]   )?
                
                );
                
                
             
        
        bool            to_bool         (const std::string& str){ return boost::lexical_cast<bool>(str);}
        double          to_double       (const std::string& str){ return boost::lexical_cast<double>(str);}
        long double     to_longdouble   (const std::string& str){ return boost::lexical_cast<long double>(str);}
        float           to_float        (const std::string& str){ return boost::lexical_cast<float>(str);}
        
        int32           to_int32        (const std::string& str){ return boost::lexical_cast<int32>(str);}
        int64           to_int64        (const std::string& str){ return boost::lexical_cast<int64>(str);}
        uint32          to_uint32       (const std::string& str){ return boost::lexical_cast<uint32>(str);}
        uint64          to_uint64       (const std::string& str){ return boost::lexical_cast<uint32>(str);}
        
        Evolvix::Part_ID         to_Part_ID      (const std::string& str){ return boost::lexical_cast<Part_ID>(str);}
        Evolvix::TimeSeries_ID   to_TimeSeries_ID(const std::string& str){ return boost::lexical_cast<TimeSeries_ID>(str);}
        Evolvix::Action_ID       to_Action_ID    (const std::string& str){ return boost::lexical_cast<Action_ID>(str);}
        Evolvix::Simulation_ID   to_Simulation_ID(const std::string& str){ return boost::lexical_cast<Simulation_ID>(str);}
        
        std::string     double_to_string(const double val){ return boost::lexical_cast<std::string>(val);}
        std::string     int_to_string   (const int64 val){ return boost::lexical_cast<std::string>(val);}
        
        bool            is_ID(const std::string& str);

        
        // TODO: Provide proper debug access to the Protobuf structures (i.e. redesign the following)
        const Protobuf::Quest* Quest_Internal_Rep_ReadOnly4Debug_ptr () {
            return Internal_Rep_ptr; 
        }
        
        
        
        
        // TODO functions:
        // - add Limit in parser
        // - add deterministic / stochastic functions...
        // - add to allow multi-runs...
        
        
                // optional Compute_Resource_Manager_Type  Compute_Resource_Manager  = 10;    //
                // repeated Simulation_Category            Simulation         = 11;   //   Leave as used in the Old code for safety
                // optional Simulation_Category            Simulation_Deterministic_Approximations         = 21;   //   E.g. different tolerances etc
                // repeated Simulation_Category            Simulation_Stochastic_RepeatsCollection         = 22;   //   Different stoch runs


        
        

    
    private:
        Protobuf::Quest*  Internal_Rep_ptr;  // not const to allow setting this later, as e.g. needed for testing...

        Protobuf::Compute_Resource_Manager_Type*  Compute_Resource_Manager_Current_ptr;  // not const to allow setting this later, as e.g. needed for testing...
        
       // const ::Evolvix::Internal_Rep::Protobuf::Compute_Resource_Manager_Type
       
        
                        Protobuf::Simulation_Category*  Simulation_Old2015_UnifiedProtoMsg_Current_ptr;  // NULL initially - for interactive exploring....  
                        Protobuf::Simulation_Category*  Simulation_Deterministic_Approximation_Current_ptr;  // NULL initially - for interactive exploring....  
                        Protobuf::Simulation_Category*  Simulation_Stochastic_Repeat_Current_ptr;           // NULL initially - for interactive exploring....  


        
        boost::unordered_map<std::string, Evolvix::Part_ID> Part_Name_To_ID_Map;
        
        Evolvix::Action_ID      Next_Action_ID;
        Evolvix::Part_ID        Next_Part_ID;
        
        void tokenize_string(const std::string&, Evolvix::Internal_Rep::Protobuf::Field_TimeSeries_Amount_Details*, int);
        
        
        
        
    };

}}




#endif
