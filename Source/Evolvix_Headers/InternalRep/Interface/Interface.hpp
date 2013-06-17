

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
Activity:       - Parser -->
State:          Clock.EvolvixQuest.InternalRep_Parsed.pb  (or later .evolvix)
Activity:       .... many more actions by Transformers ....
....
State:          Clock.EvolvixQuest.InternalRep_Next2Full.pb  // just one step away from full
Activity:       - Make_ItemsUnique_MemoID_IntegrityCheck -->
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
