//
//  move_parsed_data_to_cpp.cpp
//  Simulator007
//
//  Created by Laurence Loewe on 4/21/11.
//  Copyright 2011 __MyCompanyName__. All rights reserved.
//

#include "produce_ODE_model_from_model_in_BOOST.h"

#include "model_parsed_in_BOOST.h"
extern eModel_parsed_in_BOOST eModel_parsed_in_BOOST_singleton__go ;  


#include <iostream>

using namespace std;





int Produce_ODE_model_from_model_in_BOOST_g_funct_int	( ) {
    
    // walk over all parts and compile the necessary equations...
    
    
    
    // first test walk over all the actions
    
    cout << "---------- List of all the actions in the BOOST model: " << endl;
    
    // give a list of all elements ordered according to an index    
    const ee_model_action_MultIndex::index<Internal_actionID__tag>::type &ordered_index_action = eModel_parsed_in_BOOST_singleton__go.action.get<Internal_actionID__tag>(); 
    ee_model_action_MultIndex::index<Internal_actionID__tag>::type::iterator lower_action = ordered_index_action.begin(); 
    ee_model_action_MultIndex::index<Internal_actionID__tag>::type::iterator upper_action = ordered_index_action.end(); 
    for (; lower_action != upper_action; ++lower_action) {
        std::cout << lower_action->Internal_actionID__polng << 
        ". #ID= "<<lower_action->Model_actionID_number__postr << 
        " $ID= " << lower_action->Model_actionID_string__postr << 
        " law= " << lower_action->Model_law_forwardID_string__postr << 
        " eq= " << lower_action->Model_law_forward_equation_customized_string__postr << 
        " param= " << lower_action->Model_law_forward_function_parameterslist_string__postr << std::endl <<
        "      backlaw= " << lower_action->Model_law_backwardID_string__postr << 
        " backeq= " << lower_action->Model_law_backward_equation_customized_string__postr << 
        " backparam= " << lower_action->Model_law_backward_function_parameterslist_string__postr << 
        " loc= " << lower_action->Model_action_Context_LocationIDs_list_string__postr << 
        " model= " << lower_action->Model_action_Context_ModelIDs_list_string__postr << 
        std::endl; 
    }
    
    
    // first test walk over all the part_definitions
    
    cout << "---------- List of all the part_definitions in the BOOST model: " << endl;
    
    // give a list of all elements ordered according to an index    
    const ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type &ordered_index_part_definition = eModel_parsed_in_BOOST_singleton__go.part_definition.get<Internal_ID_part_definition__tag>(); 
    ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type::iterator lower_part_definition = ordered_index_part_definition.begin(); 
    ee_model_part_definition_MultIndex::index<Internal_ID_part_definition__tag>::type::iterator upper_part_definition = ordered_index_part_definition.end(); 
    for (; lower_part_definition != upper_part_definition; ++lower_part_definition) {
        std::cout << lower_part_definition->Internal_ID_part_definition__polng << 
        ". ID= "<<lower_part_definition->Model_partID_number__postr << 
        " ID= " << lower_part_definition->Model_partID_short_string__postr << 
        " speakID= " << lower_part_definition->Model_part_SpeakingName_string__postr << 
        " Latex= " << lower_part_definition->Model_part_Latex_string__postr << 
        " loclist= " << lower_part_definition->Model_locations_list_where_this_part_can_be_string__postr <<  
        " modellist= " << lower_part_definition->Model_modelIDs_list_defining_this_part_string__postr << 
        std::endl; 
    }
    
    
    // first test walk over all the part_instance_locals
    
    cout << "---------- List of all the part_instance_locals in the BOOST model: " << endl;
    
    // give a list of all elements ordered according to an index    
    const ee_model_part_instance_local_MultIndex::index<Internal_ID_part_instance_local__tag>::type &ordered_index_part_instance_local = eModel_parsed_in_BOOST_singleton__go.part_instance_local.get<Internal_ID_part_instance_local__tag>(); 
    ee_model_part_instance_local_MultIndex::index<Internal_ID_part_instance_local__tag>::type::iterator lower_part_instance_local = ordered_index_part_instance_local.begin(); 
    ee_model_part_instance_local_MultIndex::index<Internal_ID_part_instance_local__tag>::type::iterator upper_part_instance_local = ordered_index_part_instance_local.end(); 
    for (; lower_part_instance_local != upper_part_instance_local; ++lower_part_instance_local) {
        std::cout << lower_part_instance_local->Internal_ID_part_instance_local__polng << 
        ". ID= "<<lower_part_instance_local->Internal_ID_part_definition__polng << 
        " ID= " << lower_part_instance_local->Internal_ID_location_definition__polng << 
        " count= " << lower_part_instance_local->Model_part_initial_count__podbl << 
        " initcond= " << lower_part_instance_local->Model_part_initial_condition__postr << 
        " ODE= " << lower_part_instance_local->Compiled_ODE_for_this_part_string__postr << std::endl <<
        " ODEtex= " << lower_part_instance_local->Compiled_ODE_for_this_part_Latex__postr << 
        std::endl; 
    }
    
    
    
    // first test walk over all the arcs
    
    cout << "---------- List of all the arcs in the BOOST model: " << endl;
    
    // give a list of all elements ordered according to an index    
    const ee_model_arc_MultIndex::index<Internal_arcID__tag>::type &ordered_arc  = eModel_parsed_in_BOOST_singleton__go.arc.get<Internal_arcID__tag>(); 
    ee_model_arc_MultIndex::index<Internal_arcID__tag>::type::iterator lower_arc = ordered_arc.begin(); 
    ee_model_arc_MultIndex::index<Internal_arcID__tag>::type::iterator upper_arc = ordered_arc.end(); 
    for (; lower_arc != upper_arc; ++lower_arc) {
        std::cout << lower_arc->Internal_arcID__polng << 
        ". arc: partID= "<<lower_arc->Internal_partID__polng << 
        " actionID= " << lower_arc->Internal_actionID__polng << 
        " partID= " << lower_arc->Model_partID_number__postr << 
        " actionID= " << lower_arc->Model_actionID_number__postr << 
        std::endl; 
    }
    
    
    
    
    //    // give a list of all elements ordered according to an index    
    //    const ee_model_action_MultIndex::index<Internal_actionID__tag>::type &ordered_index = eModel_parsed_in_BOOST_singleton__go.action.get<Internal_actionID__tag>(); 
    //    ee_model_action_MultIndex::index<Internal_actionID__tag>::type::iterator lower = ordered_index.lower_bound(20); 
    //    ee_model_action_MultIndex::index<Internal_actionID__tag>::type::iterator upper = ordered_index.upper_bound(40); 
    //    for (; lower != upper; ++lower) {
    //        std::cout << lower->Internal_actionID__polng <<lower->Model_actionID_number__postr <<lower->Model_actionID_string__postr << std::endl; 
    //    }
   
    
    return 0; // assume everything went OK == 0 errors. else higher numbers... 
    
    
    
} // end of  function. 

