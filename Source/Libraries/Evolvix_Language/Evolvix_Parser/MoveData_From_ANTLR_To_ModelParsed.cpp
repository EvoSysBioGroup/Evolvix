//
//  move_parsed_data_to_cpp.cpp
//  Simulator007
//
//  Created by Laurence Loewe on 4/21/11.
//  Copyright 2011 __MyCompanyName__. All rights reserved.
//

#include "MoveData_From_ANTLR_To_ModelParsed.h"
#include "Evolvix_Parsed_Model.h"


// ultimately this needs to be in a better location, but I need to get started. 
//           was       extern eModel_parsed_in_BOOST    eModel_parsed_in_BOOST_singleton__go ;  
// cleaner solution:
// 1) Whoever calls antlr needs to create a model object
// 2) Pass a pointer to that model to antlr ??? how??? (or have antlr init code call a function that retunrs this pointer, but that would be global....?)
// 3) Then pass on that pointer each time one of the functions below is called...
Evolvix_Model_Parsed Evolvix_Model_Parsed_global;


// TODO: add our name spaces properly...
using namespace std;


 

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///
/// The following funcitons move data parsed in ANTLR to the corresponding MultiIndex structures in Boost
///




////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///
/// Move Law
///
/// Function calls needed:
///  - Move__Law__Data_From_ANTLR_To_Boost ()  
///
int  Move__Law__Data_From_ANTLR_To_Boost (  // returns Errors
    char *     Evolvix_Law_UserIndex___cstring_mod_ptr_rpar             , //  Evolvix_Law_UserIndex___cstring_mod_ptr ,  
    char *     Evolvix_Law_UserName___cstring_mod_ptr_rpar              , //  Evolvix_Law_UserName___cstring_mod_ptr ,  
    char *     Evolvix_LawType_UserIndex___cstring_mod_ptr_rpar         , //  Evolvix_LawType_UserIndex___cstring_mod_ptr ,  
    char *     Evolvix_LawType_UserName___cstring_mod_ptr_rpar          , //  Evolvix_LawType_UserName___cstring_mod_ptr ,  
    char *     Evolvix_Law_InputParametersList___cstring_mod_ptr_rpar   , //  $law_input_parameters_list.text->chars,   // Evolvix_Law_InputParametersList___cstring_mod_ptr ,  
    char *     Evolvix_Law_OutputType__cstring_mod_ptr_rpar             , //  $law_output_type.text->chars,   // Evolvix_Law_OutputType__cstring_mod_ptr ,  
    char *     Evolvix_Law_MathFormula___cstring_mod_ptr_rpar             //  $law_math_formula.text->chars,   // Evolvix_Law_MathFormula___cstring_mod_ptr 
)
{

//////////// adapt the following code...that looped over the old index structures.../////////

  // 1) Get new Internal_ID by incrementing the last ID (= highest ID) in the container by 1
    
    // build tag_index
    const ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type &
            Internal_ID_part_definition__tag_index  = 
            eModel_parsed_in_BOOST_singleton__go.part_definition.get<Internal_ID_part_definition__tag>(); 
    
    ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type::iterator 
            Iterator_start_at_begin_lo = 
            Internal_ID_part_definition__tag_index.begin(); 
    
    ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type::iterator 
            Iterator_start_at_end_lo = 
            Internal_ID_part_definition__tag_index.end(); 
    
    
    
    
    long count_instance_lolng  = -111111111 ;  // dummy value to help recognize errors
    
    if (Iterator_start_at_begin_lo == Iterator_start_at_end_lo ) { 
        // the container is empty and accessing the ID of the element 
        // before the last one would access a pointer into nowhere
        
        count_instance_lolng = 1; 
        
    } else {
        
        --Iterator_start_at_end_lo; // get the last entry before the "end" marker. 
        // DANGEROUS LEADS TO BAD EXCESS if container is empty
        
        count_instance_lolng = Iterator_start_at_end_lo->Internal_ID_part_definition__polng + 1  ; 
        
        
    };
    
    
    
    // 2) Attempting an insert with a new Internal_actionID and check if it worked.
    
    
    // How to check if the insert of a unique element worked or not (element will not be added if it was non-unique in any index)
    // see: http://boost.2283326.n4.nabble.com/multi-index-best-way-to-do-insert-or-replace-td2557347.html
    // and: http://stackoverflow.com/questions/3129409/multi-index-insert-failure-return-boost
    // pointing to http://www.boost.org/doc/libs/1_36_0/libs/multi_index/doc/reference/seq_indices.html#modifiers
    pair< ee_model_part_definition_MultIndex::iterator, bool> Insert_was_successful_loboo =
    eModel_parsed_in_BOOST_singleton__go.part_definition.insert( 
              ee_model_part_definition(
                        count_instance_lolng   , // long Internal_ID_part_definition__volng , 
                        Model_partID_number__rpcha   , //   const std::string &Model_partID_number__vostr , 
                        Model_partID_short_string__rpcha   , //   const std::string &Model_partID_short_string__vostr , 
                        Model_part_SpeakingName_string__rpcha   , //   const std::string &Model_part_SpeakingName_string__vostr , 
                        Model_part_Latex_string__rpcha   , //   const std::string &Model_part_Latex_string__vostr , 
                        Model_locations_list_where_this_part_can_be_string__rpcha   , //   const std::string &Model_locations_list_where_this_part_can_be_string__vostr , 
                        Model_modelIDs_list_defining_this_part_string__rpcha     //   const std::string &Model_modelIDs_list_defining_this_part_string__vostr  
               ) 
    ) ; // end of insert 
    
    
    if( Insert_was_successful_loboo.second == false ) { 
        
        cout    << "*** Warning: part_definition internal: " << count_instance_lolng  << " ID#: "
                    << Model_partID_number__rpcha << " ID$: " << Model_partID_short_string__rpcha      << " exists already.\n" ;
        return 1;
    } else {
        // cout    << "insert worked"   << Insert_was_successful_loboo.second      << "\n" ;
        return 0;
    }
    





}; // end of Move__Law__Data_From_ANTLR_To_Boost







////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///
/// Move Part
///
/// Function calls needed:
///  - Move__Part_Explicit__Data_From_ANTLR_To_Boost ()  
///
int  Move__Part_Explicit__Data_From_ANTLR_To_Boost (  // returns Errors
    char *   Evolvix_Part_UserIndex___cstring_mod_ptr_rpar                       , //  Evolvix_Part_UserIndex___cstring_mod_ptr ,  
    char *   Evolvix_Part_UserName___cstring_mod_ptr_rpar                        , //  Evolvix_Part_UserName___cstring_mod_ptr ,  
    char *   Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr_rpar, //  Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr  ,  
    char *   Evolvix_Part_Name_Short___cstring_mod_ptr_rpar                      , //  Evolvix_Part_Name_Short___cstring_mod_ptr  ,  
    char *   Evolvix_Part_Name_Short_LaTeX___cstring_mod_ptr_rpar                , //  Evolvix_Part_Name_Short_LaTeX___cstring_mod_ptr  ,  
    char *   Evolvix_Part_Name_Speaking___cstring_mod_ptr_rpar                   , //  Evolvix_Part_Name_Speaking___cstring_mod_ptr  ,  
    char *   Evolvix_Part_Name_Speaking_LaTeX___cstring_mod_ptr_rpar             , //  Evolvix_Part_Name_Speaking_LaTeX___cstring_mod_ptr  ,  
    char *   Evolvix_Part_Name_Graph_LaTeX___cstring_mod_ptr_rpar                , //  Evolvix_Part_Name_Graph_LaTeX___cstring_mod_ptr  ,  
    char *   Evolvix_Part_Count_Global_Current___cstring_mod_ptr_rpar              //  Evolvix_Part_Count_Global_Current___cstring_mod_ptr  
)
{

}; // end of Move__Part_Explicit__Data_From_ANTLR_To_Boost









////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///
/// Move Action
///
/// Many function calls needed, as implicit parts and parameter definitions need to be moved too. Thus there is no
///  - Move__Action__Data_From_ANTLR_To_Boost
/// since there is no point in the ANTLR code where all data is conveniently accessible. Instead the following calls do the work:
///  - Move__Action_Register_Basics_Forward__Data_From_ANTLR_To_Boost ()  
///  - Move__Action_Forward__InputParametersList_AsSpecifedInAction_SingleEntry__Data_From_ANTLR_To_Boost ()  
///  - Move__Action_Forward__Register_Part_Name_Implicit_AsSpecifedInAction_And_Link__Data_From_ANTLR_To_Boost ()  
///  - Move__Action_Register_Final_Forward__Data_From_ANTLR_To_Boost ()  
/// 
/// 
/// 


////////// 
/// Move__Action_Register_Basics_Forward__Data_From_ANTLR_To_Boost
///  - Call sequence when parsing actions: (1)
///  - Must return correct Action_ID for the action that is being parsed, as ANTLR will need that info to register the rest of the action correctly
///    Action_ID is stored in ANTLR as   int Evolvix_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod is used to store the result of this function
///
int Move__Action_Register_Basics_Forward__Data_From_ANTLR_To_Boost ( //  must return correct next ActionID
    char *    Evolvix_Action_Forward_UserIndex___cstring_mod_ptr_rpar     , //  Evolvix_Action_Forward_UserIndex___cstring_mod_ptr ,  
    char *    Evolvix_Action_Forward_UserName___cstring_mod_ptr_rpar        //  Evolvix_Action_Forward_UserName___cstring_mod_ptr    
)
{
















}; // end of Move__Action_Register_Basics_Forward__Data_From_ANTLR_To_Boost


////////// 
/// Move__Action_Forward__InputParametersList_AsSpecifedInAction_SingleEntry__Data_From_ANTLR_To_Boost
///  - Call sequence when parsing actions: (2)
///  - Needed to combine a pair of <parameter>={counter} identifiers and adds them to the right place in Boost.
///
int  Move__Action_Forward__InputParametersList_AsSpecifedInAction_SingleEntry__Data_From_ANTLR_To_Boost (  // returns Errors
    char *    Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr_rpar   , //  Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr , 
    char *    Evolvix_Part_Equation_Name_Generic___cstring_mod_ptr_rpar                //  $action_partcounter_to_parameter_assignment.text->chars
)
{

}; // end of Move__Action_Forward__InputParametersList_AsSpecifedInAction_SingleEntry__Data_From_ANTLR_To_Boost


////////// 
/// Move__Action_Forward__Register_Part_Name_Implicit_AsSpecifedInAction_And_Link__Data_From_ANTLR_To_Boost
///  - Call sequence when parsing actions: (2)
///  - Needed to register an implicit part definition and add it to the right place in Boost.
///    This requires storing the link between action and part.
/// 	- (1) register new part, (2) new link stores new Part_ID and current Action_ID   
///
int  Move__Action_Forward__Register_Part_Name_Implicit_AsSpecifedInAction_And_Link__Data_From_ANTLR_To_Boost (  // returns Errors
    char *     Evolvix_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod_rpar      , //  Evolvix_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod, 
    char *     Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr_rpar    , //  Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr     ,
    char *     Evolvix_Link_Action_To_Part_Stoichiometry_Number___cstring_mod_ptr_rpar , //  Evolvix_Link_Action_To_Part_Stoichiometry_Number___cstring_mod_ptr    ,
    char *     Evolvix_Link_Action_To_Part_Stoichiometry_Sign___int_mod_rpar             //  Evolvix_Link_Action_To_Part_Stoichiometry_Sign___int_mod
)
{

}; // end of Move__Action_Forward__Register_Part_Name_Implicit_AsSpecifedInAction_And_Link__Data_From_ANTLR_To_Boost



////////// 
/// Move__Action_Register_Final_Forward__Data_From_ANTLR_To_Boost
///  - Call sequence when parsing actions: (4 = at the end)
///  - Needed to move law and parts lists overviews and add them to the right place in Boost.
///  - Returns errors (negative Error_ID, or 0 if there are no errors)
///
int  Move__Action_Register_Final_Forward__Data_From_ANTLR_To_Boost (  // returns Errors
                            // Evolvix_Action_Forward_UserIndex___cstring_mod_ptr ,  
                            // Evolvix_Action_Forward_UserName___cstring_mod_ptr ,  
    char *   Evolvix_Action_Forward_Law_Reference_AsSpecifedInAction___cstring_mod_ptr_rpar  , //  Evolvix_Action_Forward_Law_Reference_AsSpecifedInAction___cstring_mod_ptr , 
               //  The following two need to be updated constantly as parameters get discovered. 
               //			Evolvix_Action_Forward_Law_InputParametersList_AsSpecifedInAction___cstring_mod_ptr ,  
               //           Evolvix_Action_Forward_Law_InputParametersList_AsSpecifedInAction_SingleEntry___cstring_mod_ptr
    char *   Evolvix_Action_Forward_Parts_List_Consumed___cstring_mod_ptr_rpar               , //  $action_parts_consumed_list.text->chars ,  // Evolvix_Action_Forward_Parts_List_Consumed___cstring_mod_ptr
    char *   Evolvix_Action_Forward_Parts_List_Modifying___cstring_mod_ptr_rpar              , //  $action_parts_modifying_list.text->chars ,  // Evolvix_Action_Forward_Parts_List_Modifying___cstring_mod_ptr
    char *   Evolvix_Action_Forward_Parts_List_Produced___cstring_mod_ptr_rpar                 //  $action_parts_produced_list.text->chars    // Evolvix_Action_Forward_Parts_List_Produced___cstring_mod_ptr
                            //   //  above is Forward, bdlow is the Revers reaction. ------------------------------------------  
                            // 	   Evolvix_Action_Reverse_UserIndex___cstring_mod_ptr ,  
                            // 	   Evolvix_Action_Reverse_UserName___cstring_mod_ptr ,  
                            // 	   Evolvix_Action_Reverse_Law_Reference_AsSpecifedInAction___cstring_mod_ptr , 
                            // 		   //  The following two need to be updated constantly as parameters get discovered. 
                            // 		   //			Evolvix_Action_Reverse_Law_InputParametersList_AsSpecifedInAction___cstring_mod_ptr ,  
                            // 		   //           Evolvix_Action_Reverse_Law_InputParametersList_AsSpecifedInAction_SingleEntry___cstring_mod_ptr
                            // 	   $action_list_of_parts_produced.text->chars ,  // Evolvix_Action_Reverse_Parts_List_Consumed___cstring_mod_ptr
                            // 	   $action_list_of_parts_modifying.text->chars ,  // Evolvix_Action_Reverse_Parts_List_Modifying___cstring_mod_ptr
                            // 	   $action_list_of_parts_consumed.text->chars    // Evolvix_Action_Reverse_Parts_List_Produced___cstring_mod_ptr
)
{

}; // end of Move__Action_Register_Final_Forward__Data_From_ANTLR_To_Boost















////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


/*

//// code blow is from 2011-04



int StoreInternally_Action_int (
                                char * Model_actionID_number_rpcha, 
                                char * Model_actionID_string_rpcha, 
                                char * Model_law_forwardID_string_rpcha, 
                                char * Model_law_forward_equation_customized_string_rpcha, 
                                char * Model_law_forward_function_parameterslist_string_rpcha, 
                                char * Model_law_backwardID_string_rpcha, 
                                char * Model_law_backward_equation_customized_string_rpcha, 
                                char * Model_law_backward_function_parameterslist_string_rpcha, 
                                char * Model_action_Context_LocationIDs_list_string_rpcha, 
                                char * Model_action_Context_ModelIDs_list_string_rpcha 
                                )

{
    // 1) Get new Internal_actionID by incrementing the last ID (= highest ID) in the container by 1
    
    // build tag_index
    const ee_model_action_MultIndex::index<Internal_actionID__tag>::type &
            Model_actionID_number_Internal_actionID__tag_index  = 
            eModel_parsed_in_BOOST_singleton__go.action.get<Internal_actionID__tag>(); 
    
    ee_model_action_MultIndex::index<Internal_actionID__tag>::type::iterator 
        Iterator_start_at_begin_lo = 
        Model_actionID_number_Internal_actionID__tag_index.begin(); 
    
    ee_model_action_MultIndex::index<Internal_actionID__tag>::type::iterator 
        Iterator_start_at_end_lo = 
        Model_actionID_number_Internal_actionID__tag_index.end(); 
    

    
    
    long count_instance_lolng  = -111111111 ;  // dummy value to help recognize errors
    
    if (Iterator_start_at_begin_lo == Iterator_start_at_end_lo ) { 
        // the container is empty and accessing the ID of the element 
        // before the last one would access a pointer into nowhere
        
        count_instance_lolng = 1; 
         
    } else {
        
        --Iterator_start_at_end_lo; // get the last entry before the "end" marker. 
                                    // DANGEROUS LEADS TO BAD EXCESS if container is empty
        
        count_instance_lolng = Iterator_start_at_end_lo->Internal_actionID__polng + 1  ; 
        
        
        //        cout   << "Model_actionID_number_Internal_actionID__tag_index.begin()->Internal_actionID__polng === " << Model_actionID_number_Internal_actionID__tag_index.begin()->Internal_actionID__polng << endl;
        //        cout   << "Model_actionID_number_Internal_actionID__tag_index.end()->Internal_actionID__polng === " << Model_actionID_number_Internal_actionID__tag_index.end()->Internal_actionID__polng << endl;        
        //        cout   << "Iterator_start_at_end_lo->Internal_actionID__polng === " << Iterator_start_at_end_lo->Internal_actionID__polng << endl;
        //        cout   << "Iterator_start_at_begin_lo->Internal_actionID__polng === " << Iterator_start_at_begin_lo->Internal_actionID__polng << endl;

    };
    


    // 2) Attempting an insert with a new Internal_actionID and check if it worked.
    
    
    // How to check if the insert of a unique element worked or not (element will not be added if it was non-unique in any index)
    // see: http://boost.2283326.n4.nabble.com/multi-index-best-way-to-do-insert-or-replace-td2557347.html
    // and: http://stackoverflow.com/questions/3129409/multi-index-insert-failure-return-boost
    // pointing to http://www.boost.org/doc/libs/1_36_0/libs/multi_index/doc/reference/seq_indices.html#modifiers
    pair< ee_model_action_MultIndex::iterator, bool> Insert_was_successful_loboo =
        eModel_parsed_in_BOOST_singleton__go.action.insert( 
            ee_model_action ( 
                              count_instance_lolng , 

                              Model_actionID_number_rpcha, 
                              Model_actionID_string_rpcha, 
                              Model_law_forwardID_string_rpcha, 
                              Model_law_forward_equation_customized_string_rpcha, 
                              Model_law_forward_function_parameterslist_string_rpcha, 
                              Model_law_backwardID_string_rpcha, 
                              Model_law_backward_equation_customized_string_rpcha, 
                              Model_law_backward_function_parameterslist_string_rpcha, 
                              Model_action_Context_LocationIDs_list_string_rpcha, 
                              Model_action_Context_ModelIDs_list_string_rpcha 
                             )  
    ) ; // end of insert 
    
    if( Insert_was_successful_loboo.second == false ) { 
        // Do the following to replace
        // eModel_parsed_in_BOOST_singleton__go.action.erase(  Insert_was_successful_loboo.first      ); 
        // eModel_parsed_in_BOOST_singleton__go.action.insert( ee_model_action ( 333,"This is the ","replacement test" )   ); 
        
        cout    << "*** Warning: action internal: " << count_instance_lolng  << " number: " << Model_actionID_number_rpcha << " string: " << Model_actionID_string_rpcha      << " exists already.\n" ;
        return 1;
    } else {
        // cout    << "insert worked"   << Insert_was_successful_loboo.second      << "\n" ;
        return 0;
    }


    
    
    

}; // end of  StoreInternally_Action_int






// the following defines parts (unless they exist already) and builds arcs to the corresponding actions.
int  StoreInternally_Arc_PartInActionDefinedOnTheFly__int  (
                                                            
        char * Model_PartName_CurrentlyUsed__rpcha,  // c++ code will work out which of the many synonymous identifiers this is
             
                                              
        char * Model_actionID_number_rpcha,  // define the current action (for buildling arcs)
        char * Model_actionID_string_rpcha,  // define the current action (for buildling arcs)
                                              
       
    
        char * Model_stoichiometry_number_rpcha,// stoichiometry (for buildling arcs)
        char * Model_function_string_rpcha,     // functional identifier in equations of law and parameters associated with this part (for buildling arcs)
        int  Model_ArcType_voint  ,     // type of this arc (for buildling arcs)
                //    enum ArcType_enu  {
                //        Part_is_consumed_ArcType_eni = -1,
                //        Part_is_modulating_ArcType_eni = 0,
                //        Part_is_produced_ArcType_eni = 1,
                //    }   ;
                                                               
        
        // TODO use the following...
        char * Model_location_where_this_part_can_be__string__rpcha,    // hand the current location over for attching to end of list.
        char * Model_modelID_defining_this_part__string__rpcha          // hand over the current model for attching to end of list.

                                                            
                                                            
)

{
    
    
    
    ////////////////
    // Overview of this function
    //
    // 1.   Get part_definition sorted   
    // 1.a. Check if this is a new  ee_model_part_definition (and find existing Internal_ID if not)
    // 1.b. If not existing get new Internal_ID and add all info to ee_model_part_definition_MultIndex and check if it worked
    //
    // 2.   Get part_instance_local sorted
    // 2.a. Search all part_definitions and locations combinations to see if this part_instance_local exists already
    // 2.b. If this part_instance_local is new, get new free Internal_ID for ee_model_part_instance_local_MultIndex 
    // 2.c. If this part_instance_local is new, add all info to ee_model_part_instance_local_MultIndex and check if it worked 
    //     
    // 3.   Look up Internal_ID for Action based on current Action ID strings 
    // 
    // 4.   Get new free Internal_ID for Arcs
    // 5.   Add all info to Arcs and check if it worked
    //     
    //     
    // TODO:        Check how the initial count and conditions are defined (later or previously!) 
    //              Make sure you don't overwrite some init count value that might exist already!
    ////////////////
   
    
                
     
    // TODO next == get this function to work!!!!!! LL 

    
    // 1.   Get part_definition sorted   
    // 1.a. Check if this is a new  ee_model_part_definition (and find existing Internal_ID if not)
    
            // build tag_index
        const ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type &
            Internal_ID_part_definition__tag_index  = 
            eModel_parsed_in_BOOST_singleton__go.part_definition.get<Internal_ID_part_definition__tag>(); 

        ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type::iterator 
            Iterator_start_at_begin_lo = 
            Internal_ID_part_definition__tag_index.begin(); 
        
        ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type::iterator 
            Iterator_start_at_end_lo = 
            Internal_ID_part_definition__tag_index.end(); 

        long count_part_definition_lolng  = -111111111 ;  // dummy value to help recognize errors

        
        string FindThisPartName_lostr = Model_PartName_CurrentlyUsed__rpcha ;
        ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type::iterator 
                Iterator_find_lo = 
                Internal_ID_part_definition__tag_index.find(FindThisPartName_lostr);   
    

    
    
    
    
    // 1.b. If not existing get new Internal_ID and add all info to ee_model_part_definition_MultIndex and check if it worked
    //
    
    
    
    
    
    
    
    
    
    // 2.   Get part_instance_local sorted
    
        // build tag_index
        const ee_model_part_instance_local_MultIndex::index<Internal_ID_part_instance_local__tag>::type &
            Internal_ID_part_instance_local__tag_index  = 
            eModel_parsed_in_BOOST_singleton__go.part_instance_local.get<Internal_ID_part_instance_local__tag>(); 

        ee_model_part_instance_local_MultIndex::index<Internal_ID_part_instance_local__tag>::type::iterator 
            Iterator_part_instance_local_start_at_begin_lo = 
            Internal_ID_part_instance_local__tag_index.begin(); 
        
        ee_model_part_instance_local_MultIndex::index<Internal_ID_part_instance_local__tag>::type::iterator 
            Iterator_part_instance_local_start_at_end_lo = 
            Internal_ID_part_instance_local__tag_index.end(); 

    long count_part_instance_local_lolng  = -111111111 ;  // dummy value to help recognize errors

    
    // 2.a. Search all part_definitions and locations combinations to see if this part_instance_local exists already
    
    
    ee_model_part_instance_local_MultIndex::index<Internal_ID_part_instance_local__tag>::type::iterator 
            Iterator_part_instance_local_find_lo = 
            Internal_ID_part_instance_local__tag_index.find(FindThisPartName_lostr);   
    
    
    if (Iterator_part_instance_local_find_lo != Iterator_part_instance_local_start_at_end_lo ) {
        count_part_instance_local_lolng = Iterator_part_instance_local_find_lo->Internal_ID_part_instance_local__polng   ; 
    }
    
    
    // TODO 
    // If instance exists already => find the internal ID of the existing instance....
    
    // count_part_instance_local_lolng == is available....
    
    
    
    
    // 2.b. If this part_instance_local is new, get new free Internal_ID for ee_model_part_instance_local_MultIndex 
   
    
    
    //    Get new free Internal_ID for ee_model_part_instance_local_MultIndex
    //    Get new Internal_ID by incrementing the last ID (= highest ID) in the container by 1
    
        
        
        
        
        if (Iterator_start_at_begin_lo == Iterator_start_at_end_lo ) { 
            // the container is empty and accessing the ID of the element 
            // before the last one would access a pointer into nowhere
            
            count_part_instance_local_lolng = 1; 
            
        } else {
            
            --Iterator_start_at_end_lo; // get the last entry before the "end" marker. 
            // DANGEROUS LEADS TO BAD EXCESS if container is empty
            
            count_part_instance_local_lolng = Iterator_start_at_end_lo->Internal_ID_part_instance_local__polng + 1  ; 
            
            
        };
        
    
    
    
    
    
    // 2.c. If this part_instance_local is new, add all info to ee_model_part_instance_local_MultIndex and check if it worked 

    // 3) Add all info to ee_model_part_instance_local_MultIndex and check if it worked
    
            long Internal_ID_part_definition__lolng  = 0 ;      //  TODO get this from part definition
            long Internal_ID_location_definition__lolng = 0 ;   //  TODO get this from location definition 

    
    
                    // TODO check for correct init of the following:
                        // int Model_part_initial_count__loint = 0 ; 
                        //    char * Model_part_initial_condition__pacha = ""; 
                        //    char * Compiled_ODE_for_this_part_string__rpcha = ""; 
                        //    char * Compiled_ODE_for_this_part_Latex__rpcha = ""; 
    
            // How to check if the insert of a unique element worked or not (element will not be added if it was non-unique in any index)
            // see: http://boost.2283326.n4.nabble.com/multi-index-best-way-to-do-insert-or-replace-td2557347.html
            // and: http://stackoverflow.com/questions/3129409/multi-index-insert-failure-return-boost
            // pointing to http://www.boost.org/doc/libs/1_36_0/libs/multi_index/doc/reference/seq_indices.html#modifiers
            pair< ee_model_part_instance_local_MultIndex::iterator, bool> Insert_was_successful_loboo =
            eModel_parsed_in_BOOST_singleton__go.part_instance_local.insert( 
                    ee_model_part_instance_local(
                             count_part_instance_local_lolng , //  long Internal_ID_part_instance_local__volng , 
                             Internal_ID_part_definition__lolng , //  long Internal_ID_part_definition__volng , 
                             Internal_ID_location_definition__lolng , //  long Internal_ID_location_definition__volng , 

                            0   , //  double Model_part_initial_count__vodbl , 
                             ""  , //  const std::string Model_part_initial_condition__vostr , 
                             ""  , //  const std::string   Compiled_ODE_for_this_part_string__vostr , 
                             ""      //  const std::string Compiled_ODE_for_this_part_Latex__vostr  
                             ) 
                    ) ; // end of insert 
    
    
    
            if( Insert_was_successful_loboo.second == false ) { 
                
                cout    << "*** Warning: part_instance_local internal: " << count_part_instance_local_lolng  << " part_def: " << Internal_ID_part_definition__lolng << " loc_def: " << Internal_ID_location_definition__lolng      << " exists already.\n" ;
                return 1;
            } else {
                // cout    << "insert worked"   << Insert_was_successful_loboo.second      << "\n" ;
                // return 0;
            }
    
    
    
    
    
    
    
    //     
    // 3.   Look up Internal_ID for Action based on current Action ID strings 
    // 
  
     
        // TODO

    
        long count_actionID_lolng  = -111111111 ;  // dummy value to help recognize errors

        
                //char * Model_actionID_number_rpcha,  // define the current action (for buildling arcs)
                //char * Model_actionID_string_rpcha,  // define the current action (for buildling arcs)
        
    
                
    
    // 4.   Get new free Internal_ID for Arcs
     
    
    
        
        // build tag_index
        const ee_model_arc_MultIndex::index<Internal_arcID__tag>::type &
            Internal_arcID__tag_index  = 
            eModel_parsed_in_BOOST_singleton__go.arc.get<Internal_arcID__tag>(); 
        
        ee_model_arc_MultIndex::index<Internal_arcID__tag>::type::iterator 
            Iterator_arcID_start_at_begin_lo = 
            Internal_arcID__tag_index.begin(); 
        
        ee_model_arc_MultIndex::index<Internal_arcID__tag>::type::iterator 
            Iterator_arcID_start_at_end_lo = 
            Internal_arcID__tag_index.end(); 
        
        
        long count_arcID_instance_lolng  = -111111111 ;  // dummy value to help recognize errors
        
        if (Iterator_arcID_start_at_begin_lo == Iterator_arcID_start_at_end_lo ) { 
            // the container is empty and accessing the ID of the element 
            // before the last one would access a pointer into nowhere
            
            count_arcID_instance_lolng = 1; 
            
        } else {
            
            --Iterator_arcID_start_at_end_lo; // get the last entry before the "end" marker. 
            // DANGEROUS LEADS TO BAD EXCESS if container is empty
            
            count_arcID_instance_lolng = Iterator_arcID_start_at_end_lo->Internal_arcID__polng + 1  ; 
            
            
        };
        
    
    
    
    
    
    //   TODO continue here...

    

    
    // convert stoichiometry from string to long integer... 
    
                long count_stoichiometry_lolng  = -111111111 ;  // dummy value until extraction from   Model_stoichiometry_number_rpcha    works...

                // convert to number 
                // char * Model_stoichiometry_number_rpcha,// stoichiometry (for buildling arcs)
                
                // split function name from rest of parameter definitions... Do that here or in ANTLR??
                // char * Model_function_string_rpcha,     // functional identifier in equations of law and parameters associated with this part (for buildling arcs)
    
    
    // 5.   Add all info to Arcs and check if it worked
     
    
        // 3) Add all info to ee_model_part_instance_local_MultIndex and check if it worked
    
    
    
                    // TODO check for correct init of the following:
                        // int Model_part_initial_count__loint = 0 ; 
                        //    char * Model_part_initial_condition__pacha = ""; 
                        //    char * Compiled_ODE_for_this_part_string__rpcha = ""; 
                        //    char * Compiled_ODE_for_this_part_Latex__rpcha = ""; 
    
            // How to check if the insert of a unique element worked or not (element will not be added if it was non-unique in any index)
            // see: http://boost.2283326.n4.nabble.com/multi-index-best-way-to-do-insert-or-replace-td2557347.html
            // and: http://stackoverflow.com/questions/3129409/multi-index-insert-failure-return-boost
            // pointing to http://www.boost.org/doc/libs/1_36_0/libs/multi_index/doc/reference/seq_indices.html#modifiers
            pair< ee_model_arc_MultIndex::iterator, bool> Insert_arc_was_successful_loboo =
            eModel_parsed_in_BOOST_singleton__go.arc.insert( 
                    ee_model_arc(
                                 
                    count_arcID_instance_lolng ,        // long Internal_arcID__volng , 
                    count_part_instance_local_lolng ,   // long Internal_partID__volng , 
                    count_actionID_lolng ,              // long Internal_actionID__volng , 
                  
                    "unclear-if-partID-needed",         // const std::string &Model_partID_number__rostr , 
                    "unclear-if-actID-needed",          // const std::string &Model_actionID_number__rostr , 
                 
                    Model_ArcType_voint,                // ee_model_arc_type_enu  Model_arc_TypeID__voenu ,    
                    "unclear if arcType ID string needed",        // std::string         Model_arc_TypeID_string__rostr,  
                 
                    count_stoichiometry_lolng ,         // long                Model_part_stoichiometry_number__volng,
                    Model_function_string_rpcha , // std::string         Model_part_functional_identity_in_this_action_string__rostr,
                    Model_function_string_rpcha   // std::string         Model_part_function_parameterslist_in_this_action_string__rostr 
                                 
                                 )
                                                            
            ) ; // end of insert 
    
    
    
            if( Insert_arc_was_successful_loboo.second == false ) { 
                
                cout    << "*** Warning: arc internal: " << count_arcID_instance_lolng  << " part_def: " << Internal_ID_part_definition__lolng << " loc_def: " << Internal_ID_location_definition__lolng      << " exists already.\n" ;
                return 1;
            } else {
                 cout    << " arc insert worked "   << Insert_was_successful_loboo.second      << "\n" ;
               // return 0;
            }
    
    

    
    
    
    //     
    // TODO:        Check how the initial count and conditions are defined (later or previously!) 
    //              Make sure you don't overwrite some init count value that might exist already!

    return 0;

    
    
};









// not sure if the following is meaningful, as the ANTLR parser C needs too much querying of C++ datastructures
int StoreInternally_part_instance_local__int (
                                              long   Internal_ID_part_definition__volng,         // call extra function to get this BOOST internal ID
                                              long   Internal_ID_location_definition__volng,     // call extra function to get this BOOST internal ID    
                                              long   Model_part_initial_count__podbl, 
                                              char * Model_part_initial_condition__rpcha, 
                                              char * Compiled_ODE_for_this_part_string__rpcha, 
                                              char * Compiled_ODE_for_this_part_Latex__rpcha 
                                              ) 

{
    
    // 1) Get new Internal_ID by incrementing the last ID (= highest ID) in the container by 1
    
    // build tag_index
    const ee_model_part_instance_local_MultIndex::index<Internal_ID_part_instance_local__tag>::type &
    Internal_ID_part_instance_local__tag_index  = 
    eModel_parsed_in_BOOST_singleton__go.part_instance_local.get<Internal_ID_part_instance_local__tag>(); 
    
    ee_model_part_instance_local_MultIndex::index<Internal_ID_part_instance_local__tag>::type::iterator 
    Iterator_start_at_begin_lo = 
    Internal_ID_part_instance_local__tag_index.begin(); 
    
    ee_model_part_instance_local_MultIndex::index<Internal_ID_part_instance_local__tag>::type::iterator 
    Iterator_start_at_end_lo = 
    Internal_ID_part_instance_local__tag_index.end(); 
    
    
    
    
    long count_instance_lolng  = -111111111 ;  // dummy value to help recognize errors
    
    if (Iterator_start_at_begin_lo == Iterator_start_at_end_lo ) { 
        // the container is empty and accessing the ID of the element 
        // before the last one would access a pointer into nowhere
        
        count_instance_lolng = 1; 
        
    } else {
        
        --Iterator_start_at_end_lo; // get the last entry before the "end" marker. 
        // DANGEROUS LEADS TO BAD EXCESS if container is empty
        
        count_instance_lolng = Iterator_start_at_end_lo->Internal_ID_part_instance_local__polng + 1  ; 
        
                
    };
    
    
    
    // 2) Attempting an insert with a new Internal_actionID and check if it worked.
    
    
    // How to check if the insert of a unique element worked or not (element will not be added if it was non-unique in any index)
    // see: http://boost.2283326.n4.nabble.com/multi-index-best-way-to-do-insert-or-replace-td2557347.html
    // and: http://stackoverflow.com/questions/3129409/multi-index-insert-failure-return-boost
    // pointing to http://www.boost.org/doc/libs/1_36_0/libs/multi_index/doc/reference/seq_indices.html#modifiers
    pair< ee_model_part_instance_local_MultIndex::iterator, bool> Insert_was_successful_loboo =
    eModel_parsed_in_BOOST_singleton__go.part_instance_local.insert( 
            ee_model_part_instance_local(
                    count_instance_lolng , //  long Internal_ID_part_instance_local__volng , 
                    Internal_ID_part_definition__volng , //  long Internal_ID_part_definition__volng , 
                    Internal_ID_location_definition__volng , //  long Internal_ID_location_definition__volng , 
                    Model_part_initial_count__podbl        , //  double Model_part_initial_count__vodbl , 
                    Model_part_initial_condition__rpcha  , //  const std::string Model_part_initial_condition__vostr , 
                    Compiled_ODE_for_this_part_string__rpcha  , //  const std::string   Compiled_ODE_for_this_part_string__vostr , 
                    Compiled_ODE_for_this_part_Latex__rpcha      //  const std::string Compiled_ODE_for_this_part_Latex__vostr  
                                                                                                     ) 
             ) ; // end of insert 
    

    
    if( Insert_was_successful_loboo.second == false ) { 
        
        cout    << "*** Warning: part_instance_local internal: " << count_instance_lolng  << " part_def: " << Internal_ID_part_definition__volng << " loc_def: " << Internal_ID_location_definition__volng      << " exists already.\n" ;
        return 1;
    } else {
        // cout    << "insert worked"   << Insert_was_successful_loboo.second      << "\n" ;
        return 0;
    }
    
    

    
    

}; // end of  StoreInternally_part_instance_local__int





int StoreInternally_part_definition__int (
                                          char * Model_partID_number__rpcha, 
                                          char * Model_partID_short_string__rpcha, 
                                          char * Model_part_SpeakingName_string__rpcha, 
                                          char * Model_part_Latex_string__rpcha, 
                                          char * Model_locations_list_where_this_part_can_be_string__rpcha, 
                                          char * Model_modelIDs_list_defining_this_part_string__rpcha
                                          ) 

{
    
    // 1) Get new Internal_ID by incrementing the last ID (= highest ID) in the container by 1
    
    // build tag_index
    const ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type &
            Internal_ID_part_definition__tag_index  = 
            eModel_parsed_in_BOOST_singleton__go.part_definition.get<Internal_ID_part_definition__tag>(); 
    
    ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type::iterator 
            Iterator_start_at_begin_lo = 
            Internal_ID_part_definition__tag_index.begin(); 
    
    ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type::iterator 
            Iterator_start_at_end_lo = 
            Internal_ID_part_definition__tag_index.end(); 
    
    
    
    
    long count_instance_lolng  = -111111111 ;  // dummy value to help recognize errors
    
    if (Iterator_start_at_begin_lo == Iterator_start_at_end_lo ) { 
        // the container is empty and accessing the ID of the element 
        // before the last one would access a pointer into nowhere
        
        count_instance_lolng = 1; 
        
    } else {
        
        --Iterator_start_at_end_lo; // get the last entry before the "end" marker. 
        // DANGEROUS LEADS TO BAD EXCESS if container is empty
        
        count_instance_lolng = Iterator_start_at_end_lo->Internal_ID_part_definition__polng + 1  ; 
        
        
    };
    
    
    
    // 2) Attempting an insert with a new Internal_actionID and check if it worked.
    
    
    // How to check if the insert of a unique element worked or not (element will not be added if it was non-unique in any index)
    // see: http://boost.2283326.n4.nabble.com/multi-index-best-way-to-do-insert-or-replace-td2557347.html
    // and: http://stackoverflow.com/questions/3129409/multi-index-insert-failure-return-boost
    // pointing to http://www.boost.org/doc/libs/1_36_0/libs/multi_index/doc/reference/seq_indices.html#modifiers
    pair< ee_model_part_definition_MultIndex::iterator, bool> Insert_was_successful_loboo =
    eModel_parsed_in_BOOST_singleton__go.part_definition.insert( 
              ee_model_part_definition(
                        count_instance_lolng   , // long Internal_ID_part_definition__volng , 
                        Model_partID_number__rpcha   , //   const std::string &Model_partID_number__vostr , 
                        Model_partID_short_string__rpcha   , //   const std::string &Model_partID_short_string__vostr , 
                        Model_part_SpeakingName_string__rpcha   , //   const std::string &Model_part_SpeakingName_string__vostr , 
                        Model_part_Latex_string__rpcha   , //   const std::string &Model_part_Latex_string__vostr , 
                        Model_locations_list_where_this_part_can_be_string__rpcha   , //   const std::string &Model_locations_list_where_this_part_can_be_string__vostr , 
                        Model_modelIDs_list_defining_this_part_string__rpcha     //   const std::string &Model_modelIDs_list_defining_this_part_string__vostr  
               ) 
    ) ; // end of insert 
    
    
    if( Insert_was_successful_loboo.second == false ) { 
        
        cout    << "*** Warning: part_definition internal: " << count_instance_lolng  << " ID#: "
                    << Model_partID_number__rpcha << " ID$: " << Model_partID_short_string__rpcha      << " exists already.\n" ;
        return 1;
    } else {
        // cout    << "insert worked"   << Insert_was_successful_loboo.second      << "\n" ;
        return 0;
    }
    
    
    

    
}; // end of  StoreInternally_part_definition__int


*/


