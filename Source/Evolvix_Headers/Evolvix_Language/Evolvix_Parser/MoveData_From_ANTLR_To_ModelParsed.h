//
//  link_ANTLR_to_cpp.h
//  Simulator007
//
//  Created by Laurence Loewe on 4/21/11.
//  Copyright 2011 __MyCompanyName__. All rights reserved.
//

#ifndef DEFINED_produce_model_in_BOOST_from_parser_output_LIGRTSCIEWLSPGLRI940349
#define DEFINED_produce_model_in_BOOST_from_parser_output_LIGRTSCIEWLSPGLRI940349

#ifdef __cplusplus
extern "C" {
#endif


// TODO move this to an include file
// defs that need to be made somehwere 

///  - Error_ID == 0 for no errors, else gives status as a coded negative integer that can be tranlated easily into a registered error message.
typedef long Error_ID; /// the result returned is an error code... TODO: find a more permanent error handling for whatever goes wrong while parsing...

typedef long Action_ID; /// return type to store result from MultiIndex searches
typedef long Part_ID; /// return type to store result from MultiIndex searches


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
/// Return value
///  - Error_ID == 0 for no errors, else gives status as a coded negative integer that can be tranlated easily into a registered error message.
///
Error_ID  Move__Law__Data_From_ANTLR_To_Boost (  
    char *     Evolvix_Law_UserIndex___cstring_mod_ptr_rpar             , //  Evolvix_Law_UserIndex___cstring_mod_ptr ,  
    char *     Evolvix_Law_UserName___cstring_mod_ptr_rpar              , //  Evolvix_Law_UserName___cstring_mod_ptr ,  
    char *     Evolvix_LawType_UserIndex___cstring_mod_ptr_rpar         , //  Evolvix_LawType_UserIndex___cstring_mod_ptr ,  
    char *     Evolvix_LawType_UserName___cstring_mod_ptr_rpar          , //  Evolvix_LawType_UserName___cstring_mod_ptr ,  
    char *     Evolvix_Law_InputParametersList___cstring_mod_ptr_rpar   , //  $law_input_parameters_list.text->chars,   // Evolvix_Law_InputParametersList___cstring_mod_ptr ,  
    char *     Evolvix_Law_OutputType__cstring_mod_ptr_rpar             , //  $law_output_type.text->chars,   // Evolvix_Law_OutputType__cstring_mod_ptr ,  
    char *     Evolvix_Law_MathFormula___cstring_mod_ptr_rpar             //  $law_math_formula.text->chars,   // Evolvix_Law_MathFormula___cstring_mod_ptr 
);







////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///
/// Move Part
///
/// Function calls needed:
///  - Move__Part_Explicit__Data_From_ANTLR_To_Boost ()  
/// Return value
///  - Error_ID == 0 for no errors, else gives status as a coded negative integer that can be tranlated easily into a registered error message.
///
Error_ID   Move__Part_Explicit__Data_From_ANTLR_To_Boost ( 
    char *   Evolvix_Part_UserIndex___cstring_mod_ptr_rpar                       , //  Evolvix_Part_UserIndex___cstring_mod_ptr ,  
    char *   Evolvix_Part_UserName___cstring_mod_ptr_rpar                        , //  Evolvix_Part_UserName___cstring_mod_ptr ,  
    char *   Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr_rpar, //  Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr  ,  
    char *   Evolvix_Part_Name_Short___cstring_mod_ptr_rpar                      , //  Evolvix_Part_Name_Short___cstring_mod_ptr  ,  
    char *   Evolvix_Part_Name_Short_LaTeX___cstring_mod_ptr_rpar                , //  Evolvix_Part_Name_Short_LaTeX___cstring_mod_ptr  ,  
    char *   Evolvix_Part_Name_Speaking___cstring_mod_ptr_rpar                   , //  Evolvix_Part_Name_Speaking___cstring_mod_ptr  ,  
    char *   Evolvix_Part_Name_Speaking_LaTeX___cstring_mod_ptr_rpar             , //  Evolvix_Part_Name_Speaking_LaTeX___cstring_mod_ptr  ,  
    char *   Evolvix_Part_Name_Graph_LaTeX___cstring_mod_ptr_rpar                , //  Evolvix_Part_Name_Graph_LaTeX___cstring_mod_ptr  ,  
    char *   Evolvix_Part_Count_Global_Current___cstring_mod_ptr_rpar              //  Evolvix_Part_Count_Global_Current___cstring_mod_ptr  
);









////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///
/// Move Action
///
/// Many function calls needed, as implicit parts and parameter definitions need to be moved too. Thus there is no
///  - Move__Action__Data_From_ANTLR_To_Boost
/// since there is no point in the ANTLR code where all data is conveniently accessible. Instead the following calls do the work:
///  1. Move__Action_Register_Basics_Forward__Data_From_ANTLR_To_Boost ()  
///  2. Move__Action_Forward__Register_Part_Name_Implicit_AsSpecifedInAction_And_Link__Data_From_ANTLR_To_Boost ()  
///  3. Move__Action_Forward__InputParametersList_AsSpecifedInAction_SingleEntry__Data_From_ANTLR_To_Boost ()  
///  4. Move__Action_Register_Final_Forward__Data_From_ANTLR_To_Boost ()  
/// 
/// 
/// 


////////// 
/// Move__Action_Register_Basics_Forward__Data_From_ANTLR_To_Boost
///  - Position in call sequence when parsing actions: (1)
///  - Must return correct Action_ID for the action that is being parsed, as ANTLR will need that info to register the rest of the action correctly
///    Action_ID is stored in ANTLR as   int Evolvix_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod is used to store the result of this function
/// Return value
///  - Action_ID returns the globally unique positive Action_ID integer as defined by the MultiIndex structures to help create links to Parts faster.
///    If the number is negative, it gives an Error status as a coded signed integer that can be tranlated easily into a registered error message.
///
Action_ID Move__Action_Register_Basics_Forward__Data_From_ANTLR_To_Boost (  
    char *    Evolvix_Action_Forward_UserIndex___cstring_mod_ptr_rpar     , //  Evolvix_Action_Forward_UserIndex___cstring_mod_ptr ,  
    char *    Evolvix_Action_Forward_UserName___cstring_mod_ptr_rpar        //  Evolvix_Action_Forward_UserName___cstring_mod_ptr    
);


////////// 
/// Move__Action_Forward__Register_Part_Name_Implicit_AsSpecifedInAction_And_Link__Data_From_ANTLR_To_Boost
///  - Position in call sequence when parsing actions: (2)
///  - Needed to register an implicit part definition and add it to the right place in Boost.
///    This requires storing the link between action and part.
/// 	- (1) register new part, (2) new link stores new Part_ID and current Action_ID   
/// Return value
///  - Part_ID returns the globally unique positive Part_ID integer as defined by the MultiIndex structures to help create links to parameters etc faster.
///    If the number is negative, it gives an Error status as a coded signed integer that can be tranlated easily into a registered error message.
///
Part_ID Move__Action_Forward__Register_Part_Name_Implicit_AsSpecifedInAction_And_Link__Data_From_ANTLR_To_Boost (  
    Action_ID  Evolvix_Current_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod_rpar       , //  Evolvix_Current_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod, 
    char *     Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr_rpar             , //  Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr     ,
    char *     Evolvix_Link_Action_To_Part_Stoichiometry_Number___cstring_mod_ptr_rpar          , //  Evolvix_Link_Action_To_Part_Stoichiometry_Number___cstring_mod_ptr    ,
    int        Evolvix_Link_Action_To_Part_Stoichiometry_Sign___int_mod_rpar                      //  Evolvix_Link_Action_To_Part_Stoichiometry_Sign___int_mod
);


////////// 
/// Move__Action_Forward__InputParametersList_AsSpecifedInAction_SingleEntry__Data_From_ANTLR_To_Boost
///  - Position in call sequence when parsing actions: (3)
///  - Needed to combine a pair of <parameter>={counter} identifiers and adds them to the right place in Boost.
/// Return value
///  - Error_ID == 0 for no errors, else gives status as a coded negative integer that can be tranlated easily into a registered error message.
///
Error_ID  Move__Action_Forward__InputParametersList_AsSpecifedInAction_SingleEntry__Data_From_ANTLR_To_Boost (   
    Action_ID Evolvix_Current_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod_rpar      , //  Evolvix_Current_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod, 
    Part_ID   Evolvix_Current_Part_ID_ReturnedFrom_MultiIndexContainter___int_mod_rpar        , //  Evolvix_Current_Part_ID_ReturnedFrom_MultiIndexContainter___int_mod, 
    char *    Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr_rpar            , //  Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr , 
    char *    Evolvix_Part_Equation_Name_Generic___cstring_mod_ptr_rpar                         //  $action_partcounter_to_parameter_assignment.text->chars
); 




////////// 
/// Move__Action_Register_Final_Forward__Data_From_ANTLR_To_Boost
///  - Position in call sequence when parsing actions: (4) = at the end
///  - Needed to move law and parts lists overviews and add them to the right place in Boost.
/// Return value
///  - Error_ID == 0 for no errors, else gives status as a coded negative integer that can be tranlated easily into a registered error message.
///
Error_ID   Move__Action_Register_Final_Forward__Data_From_ANTLR_To_Boost (   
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
);

























// olde 2011 code

//
// int StoreInternally_Action_int (
//        char * Model_actionID_number_rpcha, 
//        char * Model_actionID_string_rpcha, 
//        char * Model_law_forwardID_string_rpcha, 
//        char * Model_law_forward_equation_customized_string_rpcha, 
//        char * Model_law_forward_function_parameterslist_string_rpcha, 
//        char * Model_law_backwardID_string_rpcha, 
//        char * Model_law_backward_equation_customized_string_rpcha, 
//        char * Model_law_backward_function_parameterslist_string_rpcha, 
//        char * Model_action_Context_LocationIDs_list_string_rpcha, 
//        char * Model_action_Context_ModelIDs_list_string_rpcha 
//);
//
//    
//    
//    
//    // the following defines parts (unless they exist already) and builds links to the corresponding actions.
//   int  StoreInternally_Arc_PartInActionDefinedOnTheFly__int  (
//                                                              
//        char * Model_PartName_CurrentlyUsed__rpcha,  // c++ code will work out which of the many synonymous identifiers this is
//             
//                                              
//        char * Model_actionID_number_rpcha,  // define the current action (for buildling arcs)
//        char * Model_actionID_string_rpcha,  // define the current action (for buildling arcs)
//                                              
//       
//    
//        char * Model_stoichiometry_number_rpcha,// stoichiometry (for buildling arcs)
//        char * Model_function_string_rpcha ,     // functional identifier in equations of law and parameters associated with this part (for buildling arcs)
//        int  Model_ArcType_voint  ,     // type of this arc (for buildling arcs)
//                //    enum ArcType_enu  {
//                //        Part_is_consumed_ArcType_eni = -1,
//                //        Part_is_modulating_ArcType_eni = 0,
//                //        Part_is_produced_ArcType_eni = 1,
//                //    }   ;
//
//                                                               
//        char * Model_location_where_this_part_can_be__string__rpcha,    // hand the current location over for attching to end of list.
//        char * Model_modelID_defining_this_part__string__rpcha          // hand over the current model for attching to end of list.
//
//    
//    );
//    
//    
//    
//    
//                                // not sure if the following is meaningful, as the ANTLR parser C needs too much querying of C++ datastructures
//                                int StoreInternally_part_instance_local__int (
//                                    long   Internal_ID_part_definition__volng,         // call extra function to get this BOOST internal ID
//                                    long   Internal_ID_location_definition__volng,     // call extra function to get this BOOST internal ID    
//                                    long   Model_part_initial_count__podbl, 
//                                    char * Model_part_initial_condition__rpcha, 
//                                    char * Compiled_ODE_for_this_part_string__rpcha, 
//                                    char * Compiled_ODE_for_this_part_Latex__rpcha 
//                            );
//    
//    
//    
//    
//    
//    // The following is probably OK as part definitions are quite self-contained.
//    int StoreInternally_part_definition__int (
//        char * Model_partID_number__rpcha, 
//        char * Model_partID_short_string__rpcha, 
//        char * Model_part_SpeakingName_string__rpcha, 
//        char * Model_part_Latex_string__rpcha, 
//        char * Model_location_where_this_part_can_be__string__rpcha,    // hand the current location over for attching to end of list.
//        char * Model_modelID_defining_this_part__string__rpcha          // hand over the current model for attching to end of list.
//);
//
//
//    
//    
//    
//    
// int StoreInternally_Parameter_int (char * ActionID_rpcha, char * LawID_rpcha);



#ifdef  __cplusplus
}       // all functions defined in here are "extern "C""
#endif 




#endif // DEFINED_produce_model_in_BOOST_from_parser_output_LIGRTSCIEWLSPGLRI940349