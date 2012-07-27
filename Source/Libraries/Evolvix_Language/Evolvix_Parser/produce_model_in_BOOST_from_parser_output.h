//
//  link_ANTLR_to_cpp.h
//  Simulator007
//
//  Created by Laurence Loewe on 4/21/11.
//  Copyright 2011 __MyCompanyName__. All rights reserved.
//

#ifndef DEFINED_produce_model_in_BOOST_from_parser_output_LIGRTSCIEWLSPGLRI940349

#ifdef __cplusplus
extern "C" {
#endif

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
);

    
    
    
    // the following defines parts (unless they exist already) and builds links to the corresponding actions.
   int  StoreInternally_Arc_PartInActionDefinedOnTheFly__int  (
                                                              
        char * Model_PartName_CurrentlyUsed__rpcha,  // c++ code will work out which of the many synonymous identifiers this is
             
                                              
        char * Model_actionID_number_rpcha,  // define the current action (for buildling arcs)
        char * Model_actionID_string_rpcha,  // define the current action (for buildling arcs)
                                              
       
    
        char * Model_stoichiometry_number_rpcha,// stoichiometry (for buildling arcs)
        char * Model_function_string_rpcha ,     // functional identifier in equations of law and parameters associated with this part (for buildling arcs)
        int  Model_ArcType_voint  ,     // type of this arc (for buildling arcs)
                //    enum ArcType_enu  {
                //        Part_is_consumed_ArcType_eni = -1,
                //        Part_is_modulating_ArcType_eni = 0,
                //        Part_is_produced_ArcType_eni = 1,
                //    }   ;

                                                               
        char * Model_location_where_this_part_can_be__string__rpcha,    // hand the current location over for attching to end of list.
        char * Model_modelID_defining_this_part__string__rpcha          // hand over the current model for attching to end of list.

    
    );
    
    
    
    
                                // not sure if the following is meaningful, as the ANTLR parser C needs too much querying of C++ datastructures
                                int StoreInternally_part_instance_local__int (
                                    long   Internal_ID_part_definition__volng,         // call extra function to get this BOOST internal ID
                                    long   Internal_ID_location_definition__volng,     // call extra function to get this BOOST internal ID    
                                    long   Model_part_initial_count__podbl, 
                                    char * Model_part_initial_condition__rpcha, 
                                    char * Compiled_ODE_for_this_part_string__rpcha, 
                                    char * Compiled_ODE_for_this_part_Latex__rpcha 
                            );
    
    
    
    
    
    // The following is probably OK as part definitions are quite self-contained.
    int StoreInternally_part_definition__int (
        char * Model_partID_number__rpcha, 
        char * Model_partID_short_string__rpcha, 
        char * Model_part_SpeakingName_string__rpcha, 
        char * Model_part_Latex_string__rpcha, 
        char * Model_location_where_this_part_can_be__string__rpcha,    // hand the current location over for attching to end of list.
        char * Model_modelID_defining_this_part__string__rpcha          // hand over the current model for attching to end of list.
);


    
    
    
    
 int StoreInternally_Parameter_int (char * ActionID_rpcha, char * LawID_rpcha);



#ifdef  __cplusplus
}       // all functions defined in here are "extern "C""
#endif 




#endif // DEFINED_produce_model_in_BOOST_from_parser_output_LIGRTSCIEWLSPGLRI940349