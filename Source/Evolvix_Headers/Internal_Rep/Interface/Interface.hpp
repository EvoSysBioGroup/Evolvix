///
///  @file  Evolvix::InternalRep::Interface::Interface.hpp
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
///  @brief   The interface between the Internal Representation and ModelAnalyzers.
///  
///  @details The complete set of functions that queries the Internal Representation to construct what ModelAnalyzers need to do.
///           No object orientation for now.
///           
///           
///           
///  @sa      InternalRep
///  
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef INTERFACE_H
#define	INTERFACE_H
#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface/Mock_up.hpp"
#include "Evolvix_Headers/Types.hpp"


////////////////////////////////////////////////////////////////////////////////
///
///  @brief     Get an upper limit for XXX_ID
///
///  @details   <#ToDo_detailed_description#>
///
///  @param     Task_ID uniquely defines the Task in the Workunit that
///             defines the context for all other queries to the Interface.
///
///  @return    Item_ID that is basically a counter giving an upper
///             limit for how many XXX items exist in this collection;
///             return is -1 if the collection is empty.
///
///  @sa        Get_EIR__XXX__ID_Maximal
///  @sa        Get_EIR__XXX__Exists
///  @sa        Get_EIR__XXX__YYY
///
//   Item_ID         Get_EIR__XXX__ID_Maximal ( Task_ID );
class Interface {
public:
    Mock_up* MA;
    Interface();
    virtual ~Interface();

        Task_ID Current_Task;
        void Link(Mock_up &Mock_rpar);
        
    ///////// Maybe the following commentaries should only be put in the implementation file...???
    
    ////////////////////////////////////////////////////////////////////////////////
    /// Get all WorkUnit_Task that need to be done
    /// compare scheduled analyzers to calling analyzer to see if the task can be performed.
    ///
    void                Set_EIR__Task__Task_ID( const Task_ID );
    Item_ID             Get_EIR__Task__ID_Maximal () const;
    bool                Get_EIR__Task__Exists ( const Task_ID ) const;
    Model_Analyzer_ID   Get_EIR__Task__Model_Analyzer_ID () const;  // throws an exception if access out of bounds.
    ////////////////////////////////////////////////////////////////////////////////

        
        
    ////////////////////////////////////////////////////////////////////////////////
    /// DAE_IDAS_Dense and SSA_SDM Required Inputs
    double              Get_EIR__Time__Simulation_Start () const;  // throws an exception if access out of bounds.
    double              Get_EIR__Time__Simulation_Stop () const; // throws an exception if access out of bounds.
    /// Get a list of all Parts for the Model_ID associated with this Task_ID
    ///
    std::string         Get_EIR__Part__User_Index( const Item_ID ) const;
    Item_ID             Get_EIR__Part__ID_Maximal ( ) const;
    bool                Get_EIR__Part__Exists ( const Item_ID ) const;
    Memo_ID             Get_EIR__Part__Memo_ID ( const Item_ID ) const;  // throws an exception if access out of bounds.
    double              Get_EIR__Part__Count_Initial ( const Item_ID ) const;  // throws an exception if access out of bounds.
=======
    const double              Get_EIR__Time__Simulation_Start () const;  // throws an exception if access out of bounds.
    const double              Get_EIR__Time__Simulation_Stop () const; // throws an exception if access out of bounds.
    /// Get a list of all Parts for the Model_ID associated with this Task_ID
    ///
    const std::string         Get_EIR__Part__User_Index(Item_ID) const;
    const Item_ID             Get_EIR__Part__ID_Maximal ( ) const;
    const bool                Get_EIR__Part__Exists ( Item_ID ) const;
    const std::string         Get_EIR__Part__Memo_ID ( Item_ID ) const;  // throws an exception if access out of bounds.
    const double              Get_EIR__Part__Count_Initial ( Item_ID ) const;  // throws an exception if access out of bounds.
>>>>>>> edd6d5a48f646452dc284117d8b082967f3495e2
    ////////////////..........Iratxo, you will have a lot to say about what to name these variables in detail......
    ////////////////..........Kurt, you will have a lot to say about what to name these variables in detail......
    ////////////////////////////////////////////////////////////////////////////////

        
        
    ////////////////////////////////////////////////////////////////////////////////
    /// DAE_IDAS_Dense Required Inputs
    // The ModelAnalyzer specific parameters are only returned if this is a Task for the right model analyzer. 
    // You need to check this, else an exception is thrown.
    bool                Get_EIR__DAE_IDAS_Dense_Task__Exists () const;  // i.e. the Task is indeed for this Analyzer
    double              Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__InitialStepsize () const;  // throws an exception if access out of bounds.
    double              Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__RelativeTolerance () const;
    std::vector<double> Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__AbsoluteTolerance () const;
    Item_ID             Get_EIR__DAE_Equation__ID_Maximal () const;
    bool                Get_EIR__DAE_Equation__Exists ( const Item_ID ) const;
    muParser_string     Get_EIR__DAE_Equation__MuParserString ( const Item_ID ) const;  // throws an exception if access out of bounds.
=======
    const bool                Get_EIR__DAE_IDAS_Dense_Task__Exists () const;  // i.e. the Task is indeed for this Analyzer
    const double              Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__InitialStepsize () const;  // throws an exception if access out of bounds.
    const double              Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__RelativeTolerance () const;
    const std::vector<double> Get_EIR__DAE_IDAS_Dense_Task__Analyzer_Parameter__AbsoluteTolerance () const;
    const Item_ID             Get_EIR__DAE_Equation__ID_Maximal () const;
    const bool                Get_EIR__DAE_Equation__Exists ( Item_ID ) const;
    const std::string         Get_EIR__DAE_Equation__MuParserString ( Item_ID ) const;  // throws an exception if access out of bounds.
>>>>>>> edd6d5a48f646452dc284117d8b082967f3495e2
    ////////////////////////////////////////////////////////////////////////////////     
        
        
        
    ////////////////////////////////////////////////////////////////////////////////
    /// Get a list of all Timeseries for this Task_ID
    ///
    Item_ID         Get_EIR__TimeSeriesCountManager__ID_Maximal ( ) const;
    Part_ID         Get_EIR__TimeSeriesCountManager__Part_ID( const Item_ID) const;
    std::string     Get_EIR__TimeSeriesCountManager__Part_Memo_ID( const Item_ID) const;
    bool            Get_EIR__TimeSeriesCountManager__Exists ( const Item_ID ) const;
    double          Get_EIR__TimeSeriesCountManager__StartTime ( const Item_ID ) const;  // throws an exception if access out of bounds.
    double          Get_EIR__TimeSeriesCountManager__StopTime ( const Item_ID ) const; // throws an exception if access out of bounds.
    size_t          Get_EIR__TimeSeriesCountManager__TS_type ( const Item_ID ) const;     // throws an exception if access out of bounds.
    double          Get_EIR__TimeSeriesCountManager__ReportingTime_Interval ( const Item_ID ) const;     // throws an exception if access out of bounds.
    std::string     Get_EIR__TimeSeriesCountManager__Record_Counts_When_Crossing_Times ( const Item_ID ) const;
    std::string     Get_EIR__TimeSeriesCountManager__Record_Times_When_Crossing_Counts ( const Item_ID ) const;
    double          Get_EIR__TimeSeriesCountManager__LowerLimit_Value ( const Item_ID ) const;
    double          Get_EIR__TimeSeriesCountManager__UpperLimit_Value ( const Item_ID ) const;
    size_t          Get_EIR__TimeSeriesCountManager__ChangesExceeding_Measure ( const Item_ID ) const;
    double          Get_EIR__TimeSeriesCountManager__ChangesExceeding_Limit_1 ( const Item_ID ) const;
    double          Get_EIR__TimeSeriesCountManager__ChangesExceeding_Limit_2 ( const Item_ID ) const;
=======
    const Item_ID         Get_EIR__TimeSeriesCountManager__ID_Maximal( ) const;
    const Part_ID         Get_EIR__TimeSeriesCountManager__Part_ID(Item_ID) const;
    const std::string     Get_EIR__TimeSeriesCountManager__Part_Memo_ID(Item_ID) const;
    const bool            Get_EIR__TimeSeriesCountManager__Exists ( Item_ID ) const;
    const double          Get_EIR__TimeSeriesCountManager__StartTime ( Item_ID ) const;  // throws an exception if access out of bounds.
    const double          Get_EIR__TimeSeriesCountManager__StopTime ( Item_ID ) const; // throws an exception if access out of bounds.
    const size_t          Get_EIR__TimeSeriesCountManager__TS_type ( Item_ID ) const;     // throws an exception if access out of bounds.
    const double          Get_EIR__TimeSeriesCountManager__ReportingTime_Interval ( Item_ID ) const;     // throws an exception if access out of bounds.
    const std::string     Get_EIR__TimeSeriesCountManager__Record_Counts_When_Crossing_Times ( Item_ID ) const;
    const std::string     Get_EIR__TimeSeriesCountManager__Record_Times_When_Crossing_Counts ( Item_ID ) const;
    const double          Get_EIR__TimeSeriesCountManager__LowerLimit_Value ( Item_ID ) const;
    const double          Get_EIR__TimeSeriesCountManager__UpperLimit_Value ( Item_ID ) const;
    const size_t          Get_EIR__TimeSeriesCountManager__ChangesExceeding_Measure ( Item_ID ) const;
    const double          Get_EIR__TimeSeriesCountManager__ChangesExceeding_Limit_1 ( Item_ID ) const;
    const double          Get_EIR__TimeSeriesCountManager__ChangesExceeding_Limit_2 ( Item_ID ) const;
>>>>>>> edd6d5a48f646452dc284117d8b082967f3495e2
    ////////////////////////////////////////////////////////////////////////////////

    /*
        
    ////////////////////////////////////////////////////////////////////////////////
    /// SSA_SDM Required Inputs
    bool            Get_EIR__SSA_SDM_Task__Exists ( Task_ID );  // i.e. the Task is indeed for this Analyzer
    double          Get_EIR__SSA_SDM_Task__Analyzer_Parameter__LazyUpdateThreshold ( Item_ID );  // throws an exception if access out of bounds.
    ////////////////..........Kurt, you will have a lot to say about what to name these variables in detail......
        
    /// Get a list of all Actions
    ///
    Action_ID       Get_EIR__Action_ID(Item_ID);
    Item_ID         Get_EIR__Action__ID_Maximal ( );
    bool            Get_EIR__Action__Exists ( Item_ID );
    Memo_ID         Get_EIR__Action__Memo_ID ( Item_ID );  // throws an exception if access out of bounds.
    muParser_string Get_EIR__Action__PropensityFunction_MuParserString ( Item_ID ); // throws an exception if access out of bounds.
    ////////////////..........Kurt, you will have a lot to say about what additional variables you need for each action ......

    /// list of all parts that affect an action
    Item_ID         Get_EIR__Action__AffectedBy_Part__ID_Maximal   ( Action_ID );
    bool            Get_EIR__Action__AffectedBy_Part__Exists       ( Action_ID );
    Memo_ID         Get_EIR__Action__AffectedBy_Part__Memo_ID      ( Action_ID, Part_ID  );  // throws an exception if access out of bounds.
    Item_ID         Get_EIR__Action__AffectedBy_Part__ID           ( Action_ID, Part_ID  ) ; // throws an exception if access out of bounds.

    /// list of all parts that are affected by an action
    Item_ID         Get_EIR__Action__Affects_Part__ID_Maximal   ( Action_ID );
    bool            Get_EIR__Action__Affects_Part__Exists       ( Action_ID );
    Memo_ID         Get_EIR__Action__Affects_Part__Memo_ID      ( Action_ID, Part_ID );  // throws an exception if access out of bounds.
    Item_ID         Get_EIR__Action__Affects_Part__ID           ( Action_ID, Part_ID ); // throws an exception if access out of bounds.
    double          Get_EIR__Action__Affects_Part__NetChange_in_PartCount_AfterAction  ( Action_ID, Part_ID  );  // throws an exception if access out of bounds.
    */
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

private:
    
};

// end namespace - Evolvix::InternalRep::Interface



















//================================================================================
//================================================================================
//================================================================================
//================================================================================
//================================================================================
//
//            There is stuff about the latest workflow design below.
//
//================================================================================
//================================================================================
//================================================================================
//================================================================================
//================================================================================
//
//
//
//
//
//
//
//Position of the Interface classes in the Workflow (as of June 2013)
//================================================================================
//
//State:          Clock.EvolvixQuest.txt
//Activity:       - Parser -->
//State:          Clock.EvolvixQuest.InternalRep_Parsed.pb  (or later .evolvix)
//Activity:       .... many more actions by Transformers ....
//....
//- Transformer.Global.NameReflectingWhatTheTransformerDoes -->
//...
//State:          Clock.EvolvixQuest.InternalRep_Next2Full.pb  // just one step away from full
//Activity:       - Transformer.Global.Make_ItemsUnique_MemoID_IntegrityCheck -->
//State:          Clock.EvolvixQuest.InternalRep_Full.pb  // this is the Quest_Full
//
//------------ above:  InternalRep_... denotes this is a step before Quest_Full
//------------ simply copy the Quest_Full above to each Quest_Analyzer file needed ----------
//------------ below:  InternalRep.SSA.pb ( the dot denotes this is a step after Quest_Full )
//
//
//
//Transformer.Global.Expand.ReversibleActions  // Any Expand transformer comes after the Quest_Full state has been reached. 
//Transformer.Global.Expand.Rules              // if we want to make rule based models explicit...
//
//
//
//Activity:       ----- nothing now, just copy as there is nothing to expand -----
//State:          Clock.EvolvixQuest.InternalRep.AllActionsExpanded.pb  // this Quest expanded all actions etc into an explicit network
//
//
//Activity:       -  Transformer.SSA.InstantiatePropensityEquations -->    // the last step for SSA in general
//State:          Clock.EvolvixQuest.InternalRep.SSA.PropensitiesComputed.pb  // the Quest in a form that works for SSA Simulators
//// this is a stepping stone on the way to getting it into DAE
//
//Activity:       -  Transformer.DAE.CompileRateAndAlgebraicEquations  -->    // the last step for DAE in general
//State:          Clock.EvolvixQuest.InternalRep.DAE.EquationsCompiled.pb  // the Quest in a form that works for DAE Simulators
//
//
//Activity:       -  Transformer.SSA.SDM.GenerateSingleRuns -->           // producing all tasks for SSA_SDM
//State:          Clock.EvolvixQuest.InternalRep.SSA_SDM.All.pb           // the Quest fully prepared for SSA_SDM scheduling
//
//
//Activity:       -  Transformer.DAE.IDAS_dense.GenerateSingleRuns -->    // producing all tasks for DAE_IDAS_dense
//State:          Clock.EvolvixQuest.InternalRep.DAE_IDAS_dense.All.pb        // the Quest fully prepared for IDAS_dense scheduling
//
//
//
//// Packaging Workunits could be done by a common transformer that expects only certain standards that are not model specific.
//
//State:          Clock.EvolvixQuest.InternalRep.SSA_SDM.All.pb           // the Quest fully prepared for SSA_SDM scheduling
//Activity:       -  Transformer.Workunit_Packer  -->                     // produce _Core + _WorkUnits for SSA_SDM, DAE_IDAS_dense and all other types of Analyzers. 
//State:          Clock.EvolvixQuest.InternalRep.SSA_SDM.Core.pb          // the Quest Core ready to run this parameter combination
//State:          Clock.EvolvixQuest.InternalRep.SSA_SDM.Workunit.pb      // the Quest Core ready to run this parameter combination
//
//// and the same Transformer does this for DAE_IDAS_dense
//State:          Clock.EvolvixQuest.InternalRep.DAE_IDAS_dense.All.pb           // the Quest fully prepared for SSA_SDM scheduling
//Activity:       -  Transformer.Workunit_Packer  -->                     // produce _Core + _WorkUnits for SSA_SDM, DAE_IDAS_dense and all other types of Analyzers. 
//State:          Clock.EvolvixQuest.InternalRep.DAE_IDAS_dense.Core.pb          // the Quest Core ready to run this parameter combination
//State:          Clock.EvolvixQuest.InternalRep.DAE_IDAS_dense.Workunit.pb      // the Quest Core ready to run this parameter combination
//
//_Core       = Everything about a Task to perform it once or repeat it many times without changing parameters.
//_WorkUnit   = Building on _Core, what do I need to change to run the next task that is similar to the previous one.
//
//
//================================================================================
//
//
//
//The structure of the WorkUnit_SingleRunTask structures in ProtoBuf file:
//
//repeat WorkUnit_SingleRunTask;
//
//WorkUnit_SingleRunTask {
//    Item_ID             Task_Scheduled_ID;        ///< ID for this unique combination
//    Item_ID             Model_ID;                 ///< Point to the one single Model that is being computed
//    Item_ID             Model_ParameterCombination_ID; ///< Parameter combination ID that makes this run unique.
//    Item_ID             Query_ID;                 ///< Point to the top query that includes all sub queries for this Task
//    Item_ID             Query_ParameterCombination_ID; ///< Modifications of the query specific to this Task.
//    Item_ID             Analyzer_Scheduled_ID;    ///< Queried by specific Worker to check if this can be done
//    Item_ID             Analyzer_Scheduled_ParameterCombination_ID;  ///< systematic changes in analyzer parameters
//    
//    repeated Variable_ParameterChange    {MemoID, Value}  ///< simple double parameters...  do other types later
//    MemoIDs are QuestUnique  (M...Q...T...)
//    
//    // find a way to change ANY parameter in Quest that could affect this Task (or its Model or Queries)
//    
//    bytestream ??       RandomNumberSeed; ///< set Mersenne twister to something unique in seedlength...
//    double              CPU_Time_Prediction
//    // double           RAM... etc predictions.  == standartizsed Global computing variabels...
//    
//    
//}
//
//
//================================================================================
//
//


#endif	/* INTERFACE_H */


