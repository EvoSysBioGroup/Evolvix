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

///  @todo      Provide an implementation for all these functions
///  @bug       Not working yet

////////////////////////////////////////////////////////////////////////////////

///  @brief     Interface between ModelAnalyzers and InternalRepresentation in ProtoBuff

///  @details   Interface as defined by functions used by ModelAnalyzers to extract
///             Task, Query and Model data from the Protocol Buffers Internal Representation
///             in order to construct the model in the ModelAnalyzer specific representation
///             that is best used for the specific analysis task by the given analyzer.
///
///             Design principles for the Interface:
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
///             Recurring patterns in constructing the Interface:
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
///                >     Item_ID    Get__CollectionName__ID_Maximal ( Task_ID )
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
///                While each item exists in principle, it might not be active for a particular
///                given task. Whether an item is active or not is determined by the Interface
///                based on information stored in the ProtocolBuff file about a given Task.
///                How this is done and whether the resulting model is correct is not the
///                worry of the analyzer.
///                What is the worry of the analyzer, is to make sure that only existing
///                items are actually being incorporated into the model. Thus before
///                extracting any data from an item, each ModelAnalyzer needs to test,
///                whether that the Item in the Collection with that Item_ID actually exists.
///                This is done by calling the following function:
///                >
///                >    bool    Get__CollectionName__Exists (Item_ID, Task_ID)
///                >
///                If this returns "true" or "1", then data extraction can go ahead using
///                functions like for example (if requiring a Memo_ID)
///                >
///                >    Memo_ID     Get__CollectionName__Memo_ID ()
///                >
///
///
///
///
///
///
///
///
///
///
///


///             Strategic decision: Implement this as functions only for now to avoid the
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
///
///
////////////////////////////////////////////////////////////////////////////////





Interface for Querying the Internal Representation of Evolvix
==============================================================


V1 --- 2013-06-14  Laurence Loewe


This text here defines the interface for accessing simulation relevant data stored in the InternalRep
that is implemented by methods that belong to the various wrapper classes, where

each Category has its own wrapper class

Some interface queries may access more than one wrapper class in order to collect all
information needed. These can be implemented by special classes that can be Category independent.



Position of the interface classes in the Workflow (as of June 2013)
===================================================================

State:          Clock.EvolvixQuest.txt
Activity:       - Transformer.Global.Parser -->
State:          Clock.EvolvixQuest.InternalRep_Parsed.pb  (or later .evolvix)
Activity:       .... many more actions by Transformers ....
....
State:          Clock.EvolvixQuest.InternalRep_Next2Full.pb  // just one step away from full
Activity:       - Transformer.Global.Make_ItemsUnique_MemoID_IntegrityCheck -->
State:          Clock.EvolvixQuest.InternalRep_Full.pb  // this is the Quest_Full

------------ above:  InternalRep_... denotes this is a step before Quest_Full
------------ simply copy the Quest_Full above to each Quest_Analyzer file needed ----------
------------ below:  InternalRep.SSA.pb ( the dot denotes this is a step after Quest_Full )


Activity:       ----- nothing now, just copy as there is nothing to expand -----
State:          Clock.EvolvixQuest.InternalRep.ExpandActions.pb  // this Quest expanded all actions etc into an explicit network


Activity:       -  Prepare_Scheduling.SSA.Transformer -->    // the last step before scheduling for SSA
State:          Clock.EvolvixQuest.InternalRep.SSA.pb  // the Quest in a form that works for SSA Simulators
// this is a stepping stone on the way to getting it into DAE

Activity:       -  Prepare_Scheduling.DAE.Transformer -->    // the last step before scheduling for DAE IDAS_dense
State:          Clock.EvolvixQuest.InternalRep.DAE.pb  // the Quest in a form that works for DAE Simulators


Activity:       -  Prepare_Scheduling.SSA_SDM.Transformer -->    // the last step before scheduling for SSA_SDM
State:          Clock.EvolvixQuest.InternalRep.SSA_SDM.All.pb        // the Quest fully prepared for SSA_SDM scheduling

Activity:       -  Scheduling.SSA_SDM.Transformer -->            // produce _Core + _WorkUnits for SSA_SDM
State:          Clock.EvolvixQuest.InternalRep.SSA_SDM.Core.pb   // the Quest Core ready to run this parameter combination
State:          Clock.EvolvixQuest.InternalRep.SSA_SDM.WorkUnit.pb   // the Quest Core ready to run this parameter combination


Activity:       -  Prepare_Scheduling.IDAS_dense.Transformer -->    // the last step before scheduling for IDAS_dense
State:          Clock.EvolvixQuest.InternalRep.IDAS_dense.All.pb        // the Quest fully prepared for IDAS_dense scheduling

Activity:       -  Scheduling.IDAS_dense.Transformer -->            // produce _Core + _WorkUnits for IDAS_dense
State:          Clock.EvolvixQuest.InternalRep.IDAS_dense.Core.pb   // the Quest Core ready to run this parameter combination
State:          Clock.EvolvixQuest.InternalRep.IDAS_dense.WorkUnit.pb   // the Quest Core ready to run this parameter combination


_Core       = Everything about a Task to perform it once or repeat it many times without changing parameters.
_WorkUnit   = Building on _Core, what do I need to change to run the next task that is similar to the previous one.

The structure of the _WorkUnit ProtoBuf file:

repeat WorkUnit_Task;

WorkUnit_Task {
    Item_ID             Task_Scheduled_ID;        ///< ID for this unique combination
    Item_ID             Model_ID;
    Item_ID             Model_ParameterCombination_ID;
    Item_ID             Query_ID;
    Item_ID             Query_ParameterCombination_ID;
    Item_ID             Analyzer_Scheduled_ID;    ///< Queried by specific Worker to check if this can be done
    Item_ID             Analyzer_Scheduled_ParameterCombination_ID;  ///< systematic changes in analyzer parameters
    
    repeated Variable_ParameterChange    {MemoID, Value}  ///< simple double parameters...  do other types later
    MemoIDs are QuestUnique  (M...Q...T...)
    
    bytestream ??       RandomNumberSeed; ///< set Mersenne twister to something unique in seedlength...
    double              CPU_Time_Prediction
    // double           RAM... etc predictions.
    
    
}




Interface classes
=================

The interface classes access the last ProtoBuf InternalRep at its last stage
in order to populate the Analyzers with the data needed for running the analyses.


Iterator functions
------------------

Often below we will need to extract a list. This is done with the following functions for list XXX:
- Get_XXX_First_Item_ID()  ///< returns an Item_ID = int pointing to the first element
- Get_XXX_Last_Item_ID()  ///< returns an Item_ID = int pointing to the last element
- Get_XXX_Element( Item_ID )  ///< returns the element belonging to this Item_ID = int

So to get a complete list all you do is something like:

for (       Item_ID index = Get_XXX_First_Item_ID();  index++;
     index <= Get_XXX_Last_Item_ID()
     ) {
    Get_XXX_Element( index )  ; ///< access happens here...
    
}




Functions
---------


Get_


/// Get all WorkUnit_Task that need to be done
/// compare scheduled analyzers to calling analyzer to see if the task can be performed.

- Get_Task_First_Item_ID()  ///< returns an Item_ID = int pointing to the first element
- Get_Task_Last_Item_ID()  ///< returns an Item_ID = int pointing to the last element
- Get_Task_Element( Item_ID )  ///< returns the element belonging to this Item_ID = int


//  get a list of all parts for this Model_ID (as retrieved from Task_ID )
returning struct:
Item_ID for this Part
Memo_ID for this Part
Initial Count for this Part

- Get_Part_First_Item_ID( Model_ID )
- Get_Part_Last_Item_ID(Model_ID )
- Get_Part_Element( Item_ID,  Model_ID )



/// get timeseries
returns a struct with all details needed to know about this timecourse...

- Get_TimecourseCountToObserve_First_Item_ID( Task_ID )
- Get_TimecourseCountToObserve_Last_Item_ID( Task_ID )
- Get_TimecourseCountToObserve_Element( Item_ID.  Task_ID )


/// get start stop times
- Get_Time_Simulation_Start(  Task_ID )
- Get_Time_Simulation_Stop(  Task_ID )


/// (later) get Event times + event actions
returns:    event time + what parameters need to be changed at that time....
- Get_ExternalEvent_First_Item_ID( Task_ID )
- Get_ExternalEvent_Last_Item_ID( Task_ID )
- Get_ExternalEvent_Element( Item_ID  Task_ID )


/// (later) get parameter changes between runs
returns:    Parameters_ID, MemorID, Initial value for this
- Get_Parameter_First_Item_ID( Task_ID )
- Get_Parameter_Last_Item_ID( Task_ID )
- Get_Parameter_Element( Item_ID  Task_ID )



// equations use MemoIDs for Parts and Parameters

- Get_DAE_Equation_First_Item_ID( Task_ID )
- Get_DAE_Equation_Last_Item_ID( Task_ID )
- Get_DAE_Equation_Element( Item_ID.  Task_ID )



// return all solver parameters...
- Get_DAE_IDASdense_Task_Analyzer_Parameters( Task_ID )     /// initial step size, config tolerances, etc....
- Get_SSA_SDM_Task_Analyzer_Parameters( Task_ID )              /// lazy update accuracy...






// returns, ID, memoID, dependent parts list.... + net change by action along with the parts
- Get_Actions_First_Item_ID( Task_ID )
- Get_Actions_Last_Item_ID( Task_ID )
- Get_Actions_Element( Item_ID.  Task_ID )


// get all parts affected by an action ID
return; part info + net change caused by this action.
- Get_Part_Affected_by_Action_First_Item_ID( ActionID, Task_ID )
- Get_Part_Affected_by_Action_Last_Item_ID( ActionID, Task_ID )
- Get_Part_Affected_by_Action_Element( Item_ID, ActionID, Task_ID )






- Get_SSA_PropensityFunction_First_Item_ID( Task_ID )
- Get_SSA_PropensityFunction_Last_Item_ID( Task_ID )
- Get_SSA_PropensityFunction_Element( Item_ID  Task_ID )







Namespace + Classes
------------------



namespace Evolvix::InternalRep::Interface {
    
    
    class
    
    
    
    - Get_XXX_First_Item_ID()  ///< returns an Item_ID = int pointing to the first element
    - Get_XXX_Last_Item_ID()  ///< returns an Item_ID = int pointing to the last element
    - Get_XXX_Element( Item_ID )  ///< returns the element belonging to this Item_ID = int
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
} // end Evolvix::InternalRep::Interface
