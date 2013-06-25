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
////////////////////////////////////////////////////////////////////////////////
///
///  @brief     Interface between ModelAnalyzers and the InternalRepresentation in ProtoBuff
///
///  @details   Interface as defined by functions used by ModelAnalyzers to extract
///             Task, Query and Model data from the Protocol Buffers Internal Representation
///             in order to construct the model in the ModelAnalyzer specific representation
///             that is best used for the specific analysis task by the given analyzer.
///
///
///
///             Design principles for the Interface
///             -----------------------------------
///
///             1. Avoid returning structs to keep the interface flexible:
///                Define a new function for each elementary data type that needs to be returned.
///                This simplifies any extensions that might come later.
///
///             2. Keep the interface stateless:
///                The code calling the interface is responsible for storing the position
///                in the internal representation when looping over collections.
///                This simplifies any parallelization that might come later.
///
///
///
///             Recurring patterns in constructing the Interface
///             ------------------------------------------------
///
///             Besides providing access to single elementary values (e.g. Time_Initial for
///             a Simulation) the interface provides access to many collections of items
///             that need to each be inspected separately. For this purpose we need some
///             functionality that loops over the collection. To achieve this we make the
///             following assumptions:
///
///             1. The smallest valid Item_ID of each collection is 0.
///                We follow C and C++ arrays and start at 0 to simplify coding.
///
///             2. The largest Item_ID of each collection is given by
///                >
///                >     Item_ID    Get_EIR__CollectionName__ID_Maximal ( Task_ID )
///                >
///                The interface guarantees that there is no valid Item_ID larger than
///                __ID_Maximal(). Other special cases:
///                - If __ID_Maximal() == 0, then exactly one element exists.
///                - If __ID_Maximal() <= -1, then exactly no element exists.
///
///             3. It is easy to iterate from 0 ... __ID_Maximal().
///                A simple ++ increment of an Item_ID variable is all it takes to walk over
///                the collection (just pass that variable on to the access functions as
///                described below). Walking in steps of +1 is guaranteed get to the final ID.
///
///             4. There is no guarantee that each element of a collection exists.
///                While each item exists in principle, it might not be active for any particular
///                given task. Whether an item is active or not is determined by the Interface
///                based on information stored about a given Task in the Internal Representation.
///                How this is done and whether the resulting model is correct is not the
///                worry of the analyzer.
///                What is the worry of the analyzer, is to make sure that only existing
///                items are actually being incorporated into the model. Thus before
///                extracting any data from an item, each ModelAnalyzer needs to test,
///                whether that Item in the Collection with that Item_ID actually exists.
///                This is done by calling the following function:
///                >
///                >    bool    Get_EIR__CollectionName__Exists ( Item_ID, Task_ID )
///                >
///                If this returns "true" or "1", then data extraction can go ahead using
///                functions like for example (if requiring a Memo_ID):
///                >
///                >    Memo_ID     Get_EIR__CollectionName__Memo_ID ( Item_ID, Task_ID )
///                >
///                If the analyzer forgets to check if a particular piece of data exists,
///                then the access method will throw an error.
///                
///             5. Guaranteed bounds on valid Item_IDs will be implemented later (if ever).
///                It is currently not clear if we will ever need collections of items
///                that do not start at zero. If we do, we plan to implement the following
///                interface:
///                >
///                >     Item_ID    Get_EIR__CollectionName__ID_First ( Task_ID )
///                >     Item_ID    Get_EIR__CollectionName__ID_Last  ( Task_ID )
///                >
///                Where the _ID_First is the first Item_ID guaranteed to be valid and
///                _ID_Last is the last Item_ID guaranteed to be valid. Hence an Analyzer
///                can safely ignore all Item_IDs outside of the range defined by this
///                pair of _ID_First and _ID_Last. 
///                Since the use of a limited _ID_First to _ID_Last range does NOT guarantee
///                that all Item_IDs inbetween exist, the Analyzer will still need to check 
///                the existence of data for each Item_ID that is used to retrieve data.
///                
///             6. Walking across multiply nested structures.
///                Suppose there was a LevelA Collection, where each element in A has
///                an associated LevelB Collection and each element in B has an associated
///                Level C collection. As a real example think of walking across all Parts
///                involved in each of all the Actions. This will be implemented as follows:
///                >
///                >    Item_ID     Get_EIR__Action__ID_Maximal         ( Task_ID )
///                >    Item_ID     Get_EIR__Action__Part__ID_Maximal   ( Task_ID, Action_ID )
///                >
///                Or in the general case:
///                >
///                >    Item_ID     Get_EIR__LevelA__ID_Maximal                 ( Task_ID )
///                >    Item_ID     Get_EIR__LevelA__LevelB__ID_Maximal         ( Task_ID, LevelA_ID )
///                >    Item_ID     Get_EIR__LevelA__LevelB__LevelC__ID_Maximal ( Task_ID, LevelA_ID, LevelB_ID )
///                >
///                Which will define the following existence functions:
///                >
///                >    bool        Get_EIR__LevelA__Exists                     ( Task_ID, LevelA_ID  )
///                >    bool        Get_EIR__LevelA__LevelB__Exists             ( Task_ID, LevelA_ID, LevelB_ID )
///                >    bool        Get_EIR__LevelA__LevelB__LevelC__Exists     ( Task_ID, LevelA_ID, LevelB_ID, LevelC_ID )
///                >
///                And will use the following  functions for accessing DataFieldX:
///                >
///                >    Item_ID     Get_EIR__LevelA__DataFieldX                 ( Task_ID, LevelA_ID )
///                >    Item_ID     Get_EIR__LevelA__LevelB__DataFieldX         ( Task_ID, LevelA_ID, LevelB_ID)
///                >    Item_ID     Get_EIR__LevelA__LevelB__LevelC__DataFieldX ( Task_ID, LevelA_ID, LevelB_ID, LevelC_ID )
///                >
///                This structure can be nested as deeply as necessary and is thus entirely general.
///              
///             7. Always pass on the Task_ID.
///                To allow the Interface and the Internal Representation to unambiguously identify
///                every item, a series of IDs needs to be passed on that specify the precise location
///                of the data in the Evolvix Quest submitted by the user. How to do this exactly
///                is beyond the scope of this document, but the following simple principles may 
///                help understand this. 
///                     
///                     Each SingleRunTask has 1 uniqe Model, 1 Parameter Combination and a set of queries. 
///                
///                The Task_ID specifies a unique SingleRunTask and hence specifies a 
///                unique Model and a unique Parameter Combination. The internal representation will
///                keep track of these tasks in a Workunit definition and can hence identify 
///                which model applies to a SingleRunTask specified via Task_ID. 
///                Since simple models have only a single list of Parts, a Task_ID can be used 
///                to fully specify a list of Parts and other model related lists.
///                
///                Thus, Analyzers need to get the Task_ID they are working on and that
///                in combination with the information extracted out of the Interface function calls
///                should be enough to access all data relevant for this task in the Internal Representation.
///             
///             8. Common Prefix for all Interface functions.
///                To make search and replace for Interface functions easy, all Interface functions shall
///                have the following prefix:
///             
///                     Get_EIR__.....
///             
///                where EIR stands for "Evolvix_InternalRepresentation".
///             
///             
///             Interface structure overview 
///             ---------------------------- 
///             
///             An overview of the Interface functions needed to provide access to the 
///             DataField YYY of an item with Item_ID in a Collection of Category XXX:
///                >
///                >    Item_ID         Get_EIR__XXX__ID_Maximal ( Task_ID )
///                >    bool            Get_EIR__XXX__Exists ( Item_ID, Task_ID )
///                >    Type_of_YYY     Get_EIR__XXX__YYY ( Item_ID, Task_ID )  // throws an exception if access out of bounds.
///                >
///                >    Item_ID         Get_EIR__XXX__ID_First ( Task_ID )
///                >    Item_ID         Get_EIR__XXX__ID_Last  ( Task_ID )
///                >
///             Here XXX is either a Category or some other quantity of interest for 
///             ModelAnalyzers. YYY is a DataField of XXX or denotes a specific
///             quantity of interest that the ModelAnalyzer needs to know about XXX. 
///             
///             We will not repeat here how this scheme expands to retieving nested  
///             lists (see point 6 above). The rest of this interface file spells out 
///             all XXX and YYY etc combinations that are needed for the 
///             currently supported set of Analyzers.
///             
///             
///
///             Tasks for Analyzers and Users of this Interface
///             -----------------------------------------------
///             
///             The following tasks will have to be done by any code using this Interface:
///             1. Get the Task_ID to enable this Interface to find the correct context.
///             2. For any given collection: Get the __ID_Maximal ( Task_ID ) to avoid acess beyond that.
///             3. For any given access to any item: Check if the item exists using the __Exists (Item_ID, Task_ID) function.
///             4. Catch any errors that the Interface may throw in case there are any existence or other problems. 
///             5. Future: once the _ID_First () functions are implemented, start all loops there to avoid vain existence tests.
///             
///             
///             
///             Sample Code for getting a list of Memo_IDs for all Parts 
///             --------------------------------------------------------
///             
///             Here XXX == Part and YYY == Memo_ID. To loop over all Parts in the Model 
///             associated with a particular given Task_ID: 
///                >
///                >
///                >    // preparations
///                >    Item_ID     External_Index_Part_ID = 0;
///                >    Item_ID     Internal_Index_Part_ID = 0;
///                >    vector <string> Part_Memo_ID_Colection; 
///                >
///                >    // walk over all Parts stored in the Internal Representation for the given Task_ID
///                >    for (   External_Index_Part_ID = 0;      External_Index_Part_ID++;
///                >            External_Index_Part_ID  <  Get_EIR__Part__ID_Maximal ( Task_ID )   ) 
///                >    {
///                >        if (  Get_EIR__Part__Exists ( External_Index_Part_ID, Task_ID ) == true ) { // The item exists. 
///                >                
///                >            Part_Memo_ID_Colection [ Internal_Index_Part_ID ] = Get_EIR__Part__Memo_ID ( External_Index_Part_ID, Task_ID );
///                >            // extract additional data here if that is necessary...
///                >            Internal_Index_Part_ID ++;  // keep track of how many parts were extracted
///                >    
///                >        }   // Nothing to do if the item did not exist. 
///                >    }   // look at the next (external) item, as defined by the Internal Representation.    
///                >    // now Part_Memo_ID_Colection contains a list of Memo_IDs for all existing Parts.
///                >
///             
///             This code in the Worker will get the first valid task for the current Analyzer:
///                >
///                >    // preparations
///                >    MyCurrent_ModelAnalyzer_ID == Evolvix::InternalRep::
///                >            ProtoBuff:: GoTo_Enum_Uniquely_Identifying_Your_ModelAnalyzer ; 
///                >
///                >    // walk over all Tasks stored in the Internal Representation for the given Quest
///                >    for (   Item_ID  External_Index_Task_ID = 0;      External_Index_Task_ID++;
///                >            External_Index_Task_ID  <  Get_EIR__Task__ID_Maximal ()   ) 
///                >    {
///                >        if (  Get_EIR__Task__Exists ( Task_ID ) == true ) { // The item exists. 
///                >        if (  Get_EIR__Task__ModelAnalyzer_ID ( Task_ID ) == MyCurrent_ModelAnalyzer_ID ) { // Task for this Analyzer. 
///                >                
///                >            MyCurrent_ModelAnalyzer.Initialize ( Task_ID ); // Construct everything from the Task_ID
///                >            MyCurrent_ModelAnalyzer.Start ( );              // Do what ever needs to be done to run the analysis.
///                >    
///                >        }   // Nothing to do if the task was not for MyCurrent_ModelAnalyzer
///                >        }   // Nothing to do if the task did not exist. 
///                >    }   // look at the next task, as defined by the Internal Representation.    
///                >    // by now all tasks for MyCurrent_ModelAnalyzer in the quest will have been computed.
///                >
///                >
///             
///             
///             Strategic decision
///             ------------------ 
///                
///             Implement this as functions only for now to avoid the
///             engineering overhead that comes with defining this as an object oriented
///             interface. Use descriptive and unique names to allow this interface to grow
///             as needed. Probably at some point in the future this may get refactored into
///             an object oriented design, at which point each of these functions will be
///             replaced by some specific new Class.MethodCall. Probably at that point,
///             >
///             >     Each Category will get its own wrapper class
///             >
///             But since there are various functions that access information from more
///             than one Category, additional classes may be needed and more design work
///             will need to be done. Right now we do not yet know enough about
///             how to structure this interface to have a good stab at designing it.
///             Thus we go for the simplest non-object-oriented variant for now.
///             Even if that means that there will be a large number of functions in 
///             the Evolvix::InternalRep::Interface namespace.
///             
///
////////////////////////////////////////////////////////////////////////////////






 

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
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
    
    typedef size_t Item_ID;
    typedef Item_ID Task_ID;
    typedef Item_ID Part_ID;
    typedef Item_ID Action_ID;
    typedef Item_ID Model_Analyzer_ID;
    typedef std::string Memo_ID;
    typedef std::string muParser_string;


    class Interface {
    public:
        Mock_up* MA;
        Interface();
        virtual ~Interface();

        Task_ID Current_Task;
        void Link(Mock_up &Mock_rpar);
        
    ///////// Maybe the following commentaries should only be put in the implementation file...???
    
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
    
    
    /////// TODO clean up the code below by turning Item_IDs into specifically designed Part_IDs, Action_IDs etc.. for increased readability...
    /////// TODO clean up all function signatures (( parameters mix up all sorts of inconsistencies...)) 
    
    
    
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


