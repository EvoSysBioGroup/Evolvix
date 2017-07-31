///
///  @file  InternalRep::Interface_Output::Interface_Output.hpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 2013-06-17  Authors and contributors as listed in the corresponding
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
///
///  @todo      Provide an implementation for all these functions
///  @bug       Not working yet
///
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///  
///  @brief   The Interface_Output between the Internal Representation and ModelAnalyzers.
///  
///  @details The complete set of functions that queries the Internal Representation to construct what ModelAnalyzers need to do.
///           No object orientation for now.
///           
///           
///           
///  @sa      InternalRep
///  
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef Interface_Tests_Interface_Output_hpp
#define Interface_Tests_Interface_Output_hpp

#include <string>
#include <vector>
#include <fstream>

#include "Evolvix_Headers/Internal_Rep.hpp"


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



namespace Evolvix {
    namespace Internal_Rep {
////////////////////////////////////////////////////////////////////////////////
///
///  @brief     Get an upper limit for XXX_ID
///
///  @details   <#ToDo_detailed_description#>
///
///  @param     Task_ID uniquely defines the Task in the Workunit that
///             defines the context for all other queries to the Interface_Output.
///
///  @return    Item_ID that is basically a Amounter giving an upper
///             limit for how many XXX items exist in this collection;
///             return is -1 if the collection is empty.
///
///  @sa        Get_EIR__XXX__ID_Maximal
///  @sa        Get_EIR__XXX__Exists
///  @sa        Get_EIR__XXX__YYY
///
//   Item_ID         Get_EIR__XXX__ID_Maximal ( Task_ID );
        class Interface_Output {
        public:
            Interface_Output();
            Interface_Output(Protobuf::Quest* const);
            virtual ~Interface_Output();
            
            virtual void Set_Internal_Rep(Protobuf::Quest* const);
                
            ///////// Maybe the following commentaries should only be put in the implementation file...???
            
            ////////////////////////////////////////////////////////////////////////////////
            /// Get all WorkUnit_Task that need to be done
            /// compare scheduled analyzers to calling analyzer to see if the task can be performed.
            ///
            virtual void                Set_EIR__Task__Task_ID( const Evolvix::Task_ID );
            virtual Evolvix::Item_ID    Get_EIR__Task__ID_Maximal () const;
            virtual bool                Get_EIR__Task__Exists ( const Evolvix::Task_ID ) const;
            ////////////////////////////////////////////////////////////////////////////////

                
                
            ////////////////////////////////////////////////////////////////////////////////
            /// DAE_IDAS_Dense and SSA_SDM Required Inputs
            virtual void           Set_EIR__Simulation__Simulation_ID(const Evolvix::Simulation_ID New_Simulation);
            virtual Evolvix::Item_ID Get_EIR__Simulation__ID_Maximal () const;
            virtual int            Get_EIR__Simulation__Type(const Evolvix::Simulation_ID) const;
            virtual double         Get_EIR__Time__Simulation_Start () const;  // throws an exception if access out of bounds.
            virtual double         Get_EIR__Time__Simulation_Stop () const; // throws an exception if access out of bounds.
            
            
            
            /// Get a list of all Parts for the Model_ID associated with this Task_ID
            ///
            virtual std::string    Get_EIR__Part__User_Index(Evolvix::Part_ID) const;
            virtual std::string    Get_EIR__Part__User_Name(Evolvix::Part_ID) const;
            virtual Evolvix::Item_ID Get_EIR__Part__ID_Maximal ( ) const;
            virtual bool           Get_EIR__Part__Exists( Evolvix::Part_ID ) const;
            virtual std::string    Get_EIR__Part__Memo_ID ( Evolvix::Part_ID ) const;  // throws an exception if access out of bounds.
            
            //returns true if successful, false otherwise
            virtual bool          Set_EIR__Part__Amount_Initial (std::string Part_Name_vpar, double);
            virtual double         Get_EIR__Part__Amount_Initial ( Evolvix::Part_ID ) const;  // throws an exception if access out of bounds.
            virtual std::vector<Evolvix::Action_ID> Get_EIR__Part__Actions_Causing_Change(Evolvix::Part_ID) const;
            ////////////////////////////////////////////////////////////////////////////////

                
                
            ////////////////////////////////////////////////////////////////////////////////
            /// DAE_IDAS_Dense Required Inputs
            // The ModelAnalyzer specific parameters are only returned if this is a Task for the right model analyzer. 
            // You need to check this, else an exception is thrown.
            virtual bool          Get_EIR__Simulation__DAE_IDAS_Dense__Exists () const;  // i.e. the Task is indeed for this Analyzer
            const Evolvix::Item_ID Get_EIR__Simulation__DAE_IDAS_Dense__ID_Maximal () const;  // i.e. the Task is indeed for this Analyzer
            virtual double        Get_EIR__Simulation__DAE_IDAS_Dense__InitialStepsize () const;
            virtual double        Get_EIR__Simulation__DAE_IDAS_Dense__RelativeTolerance () const;
            virtual double        Get_EIR__Simulation__DAE_IDAS_Dense__AbsoluteTolerance (Evolvix::Item_ID) const;
            virtual Evolvix::Item_ID Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__ID_Maximal () const;
            virtual bool          Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__Exists (Evolvix::Item_ID) const;
            virtual std::string   Get_EIR__Simulation__DAE_IDAS_Dense__DAE_Equation__MuParserString (Evolvix::Item_ID) const;  // throws an exception if access out of bounds.

            ////////////////////////////////////////////////////////////////////////////////     
            
                
            ////////////////////////////////////////////////////////////////////////////////
            /// Get a list of all Timeseries for this Task_ID
            ///
            
            virtual std::string             Get_EIR__TimeSeriesAmountsManager__User_Name(Evolvix::TimeSeries_ID) const;
            virtual Evolvix::TimeSeries_ID  Get_EIR__TimeSeriesAmountsManager__ID_Maximal( ) const;
            virtual size_t                  Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID_Maximal(Evolvix::TimeSeries_ID) const;
            virtual Evolvix::Part_ID        Get_EIR__TimeSeriesAmountsManager__Observed_Part_ID(Evolvix::TimeSeries_ID, Evolvix::Part_ID) const;
            virtual std::string             Get_EIR__TimeSeriesAmountsManager__Observed_Part_Memo_ID(Evolvix::TimeSeries_ID, Evolvix::Part_ID)  const;
            virtual bool                    Get_EIR__TimeSeriesAmountsManager__Exists ( Evolvix::TimeSeries_ID ) const;
            virtual double                  Get_EIR__TimeSeriesAmountsManager__Time_Start ( Evolvix::TimeSeries_ID ) const;
            virtual double                  Get_EIR__TimeSeriesAmountsManager__Time_Stop ( Evolvix::TimeSeries_ID ) const;
            virtual std::vector<double>     Get_EIR__TimeSeriesAmountsManager__Record_Amounts_When_Crossing_Times( Evolvix::TimeSeries_ID) const;
            virtual std::vector<double>     Get_EIR__TimeSeriesAmountsManager__Record_Times_When_Crossing_Amounts( Evolvix::TimeSeries_ID) const;
            virtual double                  Get_EIR__TimeSeriesAmountsManager__LowerLimit_Value ( Evolvix::TimeSeries_ID ) const;
            virtual double                  Get_EIR__TimeSeriesAmountsManager__UpperLimit_Value ( Evolvix::TimeSeries_ID ) const;
            virtual size_t                  Get_EIR__TimeSeriesAmountsManager__Accuracy ( Evolvix::TimeSeries_ID ) const;
            virtual double                  Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance ( Evolvix::TimeSeries_ID ) const;
            virtual double                  Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance_2 ( Evolvix::TimeSeries_ID ) const;
            virtual bool                    Get_EIR__TimeSeriesAmountsManager__Flux( Evolvix::TimeSeries_ID ) const;
            virtual bool                    Get_EIR__TimeSeriesAmountsManager__PhaseDiagram( Evolvix::TimeSeries_ID ) const;
            ////////////////////////////////////////////////////////////////////////////////


                
            ////////////////////////////////////////////////////////////////////////////////
            /// SSA_SDM Required Inputs
            virtual bool                      Get_EIR__SSA_SDM_Task__Exists ( Evolvix::Task_ID ) const;
            virtual Evolvix::int64            Get_EIR__SSA_SDM_Number_Of_Runs(Evolvix::Simulation_ID) const;
            virtual double                    Get_EIR__SSA_SDM_Task__Analyzer_Parameter__LazyUpdateThreshold ( Evolvix::Item_ID ) const;   
            virtual Evolvix::Item_ID          Get_EIR__Action__ID_Maximal() const;
            virtual bool                      Get_EIR__Action__Exists ( Evolvix::Item_ID ) const;
            virtual std::string               Get_EIR__Action__PropensityFunction_MuParserString( Evolvix::Item_ID ) const; 
            virtual std::vector<Item_ID>      Get_EIR__Action__AffectedBy_Part__ID( Evolvix::Action_ID) const;
            virtual bool                      Get_EIR__Action__AffectedBy_Part__Exists( Evolvix::Action_ID) const;
            std::string               Get_EIR__Action__AffectedBy_Part__Memo_ID( Evolvix::Action_ID, Evolvix::Part_ID) const;
            virtual std::vector<std::string>  Get_EIR__Part_Memo_IDs() const;
            virtual Evolvix::Item_ID                   Get_EIR__Action__Affects_Part__ID_Maximal(Evolvix::Action_ID) const;
            virtual bool                      Get_EIR__Action__Affects_Part__Exists(Evolvix::Action_ID) const;
            Evolvix::Item_ID                  Get_EIR__Action__Affects_Part__ID( Evolvix::Action_ID, Evolvix::Part_ID ) const;
            virtual double                    Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction( Evolvix::Action_ID, Evolvix::Part_ID ) const;
            virtual std::vector<Evolvix::Part_ID> Get_EIR__Action__Parts_Consumed( Evolvix::Action_ID) const;
            virtual std::vector<Evolvix::Part_ID> Get_EIR__Action__Parts_Produced( Evolvix::Action_ID) const;
            std::string                       Get_EIR__Action_Name(Evolvix::Action_ID) const;
            
            ////////////////////////////////////////////////////////////////////////////////
            
            /////////// add those at some later date....
            //    
            //    /// (later) get Event times + event actions
            //returns:    event time + what parameters need to be changed at that time....
            //    - Get_ExternalEvent_First_Item_ID( Task_ID )
            //    - Get_ExternalEvent_Last_Item_ID( Task_ID )
            //    - Get_ExternalEvent_Element( Item_ID  Task_ID )
            //    
            //    
            //    /// (later) get parameter changes between runs
            //returns:    Parameters_ID, MemorID, Initial value for this
            //    - Get_Parameter_First_Item_ID( Task_ID )
            //    - Get_Parameter_Last_Item_ID( Task_ID )
            //    - Get_Parameter_Element( Item_ID  Task_ID )
            //    
            
            
            
            // TODO: Provide proper debug access to the Protobuf structures (i.e. redesign the following)
            const Protobuf::Quest* Quest_Internal_Rep_ReadOnly4Debug_ptr () {
                return Internal_Rep_ptr; 
            }
            
            Protobuf::Quest* Internal_Rep_ptr;

        private:
            
            Evolvix::Task_ID Current_Task;
            Evolvix::Simulation_ID Current_Simulation;
        };
}}


#endif	/* Interface_Tests_Interface_Output_hpp */


