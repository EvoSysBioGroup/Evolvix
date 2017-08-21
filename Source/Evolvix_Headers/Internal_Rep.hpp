/// 
///  @file  Internal_Interface.hpp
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

#ifndef Internal_Rep_hpp
#define Internal_Rep_hpp

#include "Internal_Rep/Quest_Messages/Evolvix_Protobuf_Full.pb.h"

#include "Internal_Rep/Interface_Input.hpp"
#include "Internal_Rep/Interface_Output.hpp"
#include "Internal_Rep/Interface_Transformer.hpp"

#include <Evolvix_Headers/Logger.hpp>
////////////////////////////////////////////////////////////////////////////////
//
//  Logging in Evolvix Cpp Code requires 
//
//          #include <Evolvix_Headers/Logger.hpp>
//
//  as include file on top of any header file of Evolvix code using the 
//  EvolvixBoostLogger (written by Kurt Ehlert 2015 using Boost). This file defines
//  the macros we use. For sending a message to the Logger (stout + File),
//  add this to your code, choosing an appropriate SeverityMacro:
//              
//      ELOG( SEVERITY ) << "Log Call_from_FunctionNameID: Logged_Message_Recording_Useful_Info";   // Severity:= one of SEVERITY_ALL, STATE_ALL, STATE_MID, STATE_KEY, DEBUG_ALL, DEBUG_MID, DEBUG_KEY, MILESTONE_ALL, MILESTONE_MID, MILESTONE_KEY, WARNING_ALL, WARNING_MID, WARNING_KEY, ERROR_EASY, ERROR_BY_USER, ERROR_BY_CODER, ERROR_JAMMEDJOB, ERROR_IN_SCIENCE, ERROR_CATASTROPHE
//
//  The macro does not evaluate the insertion operators unless
//  the message will actually be recorded, so you do not have to
//  worry about unrecorded messages slowing down the code.
//  (List of SeverityMacros was expanded by Lion 2017-07-27)
//
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// the following code starts a test nucleous for the new Interface... 
// should eventually move to a new file...

namespace EIR_2013_Proto		= Evolvix::Internal_Rep::Protobuf ;
namespace EIR_2013				= Evolvix::Internal_Rep ;

// namespace EIR_2014	= Evolvix::Evolvix_Internal_Representation  ;  // Eventually replace with EIR!



#include "Evolvix_Headers/Evolvix.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"

#include <boost/lexical_cast.hpp>
#include <boost/unordered_map.hpp>
#include <algorithm>
#include <string>


namespace Evolvix {

namespace Evolvix_Internal_Representation {

typedef   int64 Symbol_ID; 


////////////////////////////////////////////////////////////////////////////////
///  @brief   Interface for a Simulation Task
///  @details The Parser, Compiler, Workers, Simulators, Coordinators etc can use 
///           it to add, query, modify etc anything around a Simulation. 
////////////////////////////////////////////////////////////////////////////////
class SimulationTask {

    private:
			EIR_2013_Proto::Quest*  QuestRun_ptr;  // not const to allow setting this later, as e.g. needed for testing...
         
			std::string			    Computing_Time_Maxmum_Expression_in_Sec          ;    //  
			double					Computing_Time_Maxmum_in_Sec					 ;    //  
			double					Simulation_Time_Duration_Maxmum          ;    //  
		
			double					Simulation_Time_Start                    ;    //
		
			double					Simulation_Time_Stop                     ;    //  
		
			int64					Number_Of_Single_Run_Repeats_Planned     ;
			int64					Number_Of_Single_Run_Repeats_Scheduled     ;
			int64					Number_Of_Single_Run_Repeats_Results_Received    ;
			
			std::string				Method_of_Simulation                           ;    // 2014 addition
			std::string				Simulation_Type_Stochastic_Deterministic       ;    // 2014 addition
			std::string				Simulation_Type_Precise_Approximation          ;    // 2014 addition
			
			Symbol_ID				Simulation_ID	; 


public: 

 			
			SimulationTask	( EIR_2013_Proto::Quest* const QuestRun_ptr_vpar)  
		    {	
				// The following code is from:        Simulation_ID Add_Simulation();

				
				EIR_2013_Proto::Item_ID_Core *Item_ProtoBuf = new EIR_2013_Proto::Item_ID_Core;
				QuestRun_ptr_vpar->add_simulation();
				
				Simulation_ID  = QuestRun_ptr_vpar->simulation_size()-1;
				
				std::string MemoID = "Simulation_" + boost::lexical_cast<std::string>(Simulation_ID) ;
				
				Item_ProtoBuf->set_current_id(Simulation_ID);
				Item_ProtoBuf->set_memo_id(MemoID);
				
				QuestRun_ptr_vpar->
					mutable_simulation((int)Simulation_ID)->
					mutable_general()->
					mutable_is()->
					mutable_identity()->
					set_allocated_item_id( Item_ProtoBuf ) ;
				
				QuestRun_ptr = QuestRun_ptr_vpar ;
				Simulation_Time_Duration_Maxmum    = 0      ;    //  
				Simulation_Time_Start              = 0      ;    //
				Simulation_Time_Stop               = 0      ;    //  
				Number_Of_Single_Run_Repeats_Planned  = 0   ;
				Number_Of_Single_Run_Repeats_Scheduled  = 0   ;  //TODO: Should be called "Stochastic single run repeats..."
				Number_Of_Single_Run_Repeats_Results_Received  = 0  ;
				Method_of_Simulation                       =""    ;    // 2014 addition
				Simulation_Type_Stochastic_Deterministic   =""    ;    // 2014 addition
				Simulation_Type_Precise_Approximation      =""    ;    // 2014 addition
				Computing_Time_Maxmum_Expression_in_Sec		= "" ;
				Computing_Time_Maxmum_in_Sec		= 0 ;
				
				// cannot return Simulation_ID;   Constructor MUST return pointer to new....

			}
			
            virtual ~SimulationTask () {};

			Symbol_ID Get_Simulation_ID  (	  ) {
				return this->Simulation_ID; 
			} 

			void Put_Link_to_QuestRun (	EIR_2013_Proto::Quest*  const QuestRun_ptr_vpar  ) {
				QuestRun_ptr  = QuestRun_ptr_vpar;
			} 

			void Put_Simulation_Type_Stochastic_Deterministic	( 
					// int Sim_ID_vpar , 
					std::string Simulation_Type_Stochastic_Deterministic_vpar 
			) {
				Simulation_Type_Stochastic_Deterministic = Simulation_Type_Stochastic_Deterministic_vpar;
			
				QuestRun_ptr->
					mutable_simulation(  Simulation_ID )->  // (int) Sim_ID_vpar)->
					mutable_specific()->
					mutable_does()->
					set_simulation_type_stochastic_deterministic (  Simulation_Type_Stochastic_Deterministic_vpar );
			}

			void Put_Method_of_Simulation	( 
				//	int Sim_ID_vpar , 
					std::string Method_of_Simulation_vpar 
			) {
				Method_of_Simulation = Method_of_Simulation_vpar;
			
				QuestRun_ptr->
					mutable_simulation( Simulation_ID )->  // (int) Sim_ID_vpar)->
					mutable_specific()->
					mutable_does()->
					set_method_of_simulation(  Method_of_Simulation_vpar );
			}


			void Put_Simulation_Single_Run_Repeats_Planned	( 
					// int Sim_ID_vpar , 
					std::string Number_Of_Single_Run_Repeats_Planned_vpar 
			) {
			
				Number_Of_Single_Run_Repeats_Planned = 
					boost::lexical_cast<int64>(	Number_Of_Single_Run_Repeats_Planned_vpar	);

			
				QuestRun_ptr->
					mutable_simulation(  Simulation_ID )->  // (int) Sim_ID_vpar)->
					mutable_specific()->
					mutable_does()->
					set_number_of_runs(  Number_Of_Single_Run_Repeats_Planned );
			
			}
    
    
    
    
/*
                        void Put_Simulation_Single_Run_Repeat_CPU_Time_Limit__LiveRuns_Interactive	( 
                            // 	int Sim_ID_vpar , 
                                std::string Computing_Time_Maxmum_Expression_in_Sec_vpar 
                        ) {
            
                            Computing_Time_Maxmum_in_Sec = 
                                boost::lexical_cast<double>(	Computing_Time_Maxmum_Expression_in_Sec_vpar	);
            
                            QuestRun_ptr->
                                mutable_simulation(  Simulation_ID )->  // (int) Sim_ID_vpar)->(int) Sim_ID_vpar)->
                                mutable_specific()->
                                mutable_does()->
                                set_limit_cpu_time_max_txtasparsed_in_sec_liveruns_interactive(  Computing_Time_Maxmum_Expression_in_Sec_vpar );
                            QuestRun_ptr->
                                mutable_simulation(  Simulation_ID )->  // (int) Sim_ID_vpar)->(int) Sim_ID_vpar)->
                                mutable_specific()->
                                mutable_does()->
                                set_limit_cpu_time_max_convertedforuse_in_sec_liveruns_interactive(  Computing_Time_Maxmum_in_Sec );
 
                        }

                        void Put_Simulation_Single_Run_Repeat_CPU_Time_Limit__BatchRuns_MyComputer	( 
                            // 	int Sim_ID_vpar , 
                                std::string Computing_Time_Maxmum_Expression_in_Sec_vpar 
                        ) {
            
                            Computing_Time_Maxmum_in_Sec = 
                                boost::lexical_cast<double>(	Computing_Time_Maxmum_Expression_in_Sec_vpar	);
            
                            QuestRun_ptr->
                                mutable_simulation(  Simulation_ID )->  // (int) Sim_ID_vpar)->(int) Sim_ID_vpar)->
                                mutable_specific()->
                                mutable_does()->
                                set_limit_cpu_time_max_txtasparsed_in_sec_batchruns_mycomputer(  Computing_Time_Maxmum_Expression_in_Sec_vpar );
                            QuestRun_ptr->
                                mutable_simulation(  Simulation_ID )->  // (int) Sim_ID_vpar)->(int) Sim_ID_vpar)->
                                mutable_specific()->
                                mutable_does()->
                                set_limit_cpu_time_max_convertedforuse_in_sec_batchruns_mycomputer(  Computing_Time_Maxmum_in_Sec );
 
                        }
    
                        void Put_Simulation_Single_Run_Repeat_CPU_Time_Limit__BatchRuns_CloudServer	( 
                            // 	int Sim_ID_vpar , 
                                std::string Computing_Time_Maxmum_Expression_in_Sec_vpar 
                        ) {
            
                            Computing_Time_Maxmum_in_Sec = 
                                boost::lexical_cast<double>(	Computing_Time_Maxmum_Expression_in_Sec_vpar	);
            
                            QuestRun_ptr->
                                mutable_simulation(  Simulation_ID )->  // (int) Sim_ID_vpar)->(int) Sim_ID_vpar)->
                                mutable_specific()->
                                mutable_does()->
                                set_limit_cpu_time_max_txtasparsed_in_sec_batchruns_cloudserver(  Computing_Time_Maxmum_Expression_in_Sec_vpar );
                            QuestRun_ptr->
                                mutable_simulation(  Simulation_ID )->  // (int) Sim_ID_vpar)->(int) Sim_ID_vpar)->
                                mutable_specific()->
                                mutable_does()->
                                set_limit_cpu_time_max_convertedforuse_in_sec_batchruns_cloudserver(  Computing_Time_Maxmum_in_Sec );
 
                        }
    
*/

                                /* 

                                 Do functions for the Bytes tooo.   .... 
        
                                    optional		string			limit_persistentstorage_max_txtasparsed_in_bytes_liveruns_interactive			   = 17 [ default = "1e6"  ];    // 2017 addition     
                                    optional		string			limit_persistentstorage_max_txtasparsed_in_bytes_batchruns_mycomputer			   = 18 [ default = "10e6"  ];    // 2017 addition     
                                    optional		string			limit_persistentstorage_max_txtasparsed_in_bytes_batchruns_cloudserver			   = 19 [ default =  "10e6"  ];    // 2017 addition     
    
        
                                    optional		double			limit_persistentstorage_max_convertedforuse_in_bytes_liveruns_interactive			   = 20 [ default = 1e6 ];    // 2017 addition     
                                    optional		double			limit_persistentstorage_max_convertedforuse_in_bytes_batchruns_mycomputer			   = 21 [ default = 10e6 ];    // 2017 addition     
                                    optional		double			limit_persistentstorage_max_convertedforuse_in_bytes_batchruns_cloudserver			   = 22 [ default = 10e6  ];    // 2017 addition     
    
                                    optional        int64                  debugverbosity_current                  = 50  [ default = 1000];   // 2017 addition

    
 
                                    optional		string			Limit_PersistentStorage_Max_TxtAsParsed_in_Bytes_LiveRuns_Interactive			   = 17 [ default = "1e6"  ];    // 2017 addition     
                                    optional		string			Limit_PersistentStorage_Max_TxtAsParsed_in_Bytes_BatchRuns_MyComputer			   = 18 [ default = "10e6"  ];    // 2017 addition     
                                    optional		string			Limit_PersistentStorage_Max_TxtAsParsed_in_Bytes_BatchRuns_CloudServer			   = 19 [ default =  "10e6"  ];    // 2017 addition     
    
        
                                    optional		double			Limit_PersistentStorage_Max_ConvertedForUse_in_Bytes_LiveRuns_Interactive			   = 20 [ default = 1e6 ];    // 2017 addition     
                                    optional		double			Limit_PersistentStorage_Max_ConvertedForUse_in_Bytes_BatchRuns_MyComputer			   = 21 [ default = 10e6 ];    // 2017 addition     
                                    optional		double			Limit_PersistentStorage_Max_ConvertedForUse_in_Bytes_BatchRuns_CloudServer			   = 22 [ default = 10e6  ];    // 2017 addition     
    







                                Catch up TODO EIR update:


                                message  TimeSeries_Does_Section_Fields {  
                                    optional Field_TimeSeries_Amount_Details         Amount_Details         = 1;    //  
                                    optional   int64        TimeSeries_ObservationRecordings2disk_MaxCount   = 7 [ default = 1000000 ];  // 1e6 should be good for now... Calculate from Simulation HD storage limits...
                                    optional   int64        TimeSeries_ObservationRecordings2disk_UsedCount   = 8 [ default = 0 ];  //  Calculate from counting every time a new result is written out...
    
    
    
                                }

 
                                message Simulation_Is_Section_Fields {  
                                    // redesign these later
                                    optional string                                     Simulation_Type                 = 1;    //
                                    optional string                                     Simulation_Definition_Error     = 2;    //  
    
                                    // Fields to stay
                                    optional Field_Simulation_Details_SSA_SDM           Details_SSA_SDM                 = 3;    //  
                                    optional Field_Simulation_Details_DAE_IDAS_dense    Details_DAE_IDAS_dense          = 4;    //  
                                }
                                message Simulation_Does_Section_Fields {  
                                    optional Number_Source          Time_Duration_Maxmum_Source     = 1;    //
                                    optional double                 Time_Duration_Maxmum            = 2;    //  
    
                                    optional Number_Source          Time_Start_Source               = 3;    //  
                                    optional double                 Time_Start                      = 4;    //
    
                                    optional Number_Source          Time_Stop_Source                = 5;    //  
                                    optional double                 Time_Stop                       = 6;    //  
    
                                    optional int64                  Number_Of_Runs                  = 7;
                                    optional string                 Method_of_Simulation                            = 8;    // 2014 addition
                                    optional string                 Simulation_Type_Stochastic_Deterministic        = 9;    // 2014 addition    ???
                                    optional string                 Simulation_Type_Precise_Approximation          = 10;    // 2014 addition    ????? 
    
     


                                */ 

};  // end def class Simulation  











}; // close namespace Evolvix  
}; // close namespace Evolvix_Internal_Representation  





#endif
