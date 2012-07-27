//
//  Evolvix_Model_Parsed_type.h
//  
//
//  Created by Laurence Loewe on 2012-07-27.
//  Copyright 2011 __MyCompanyName__. All rights reserved.
//

#ifndef DEFINED_Evolvix_Model_Parsed_type_LIGRTSCIEWLSPGLRI940349

#include <string>

#include <boost/multi_index_container.hpp>
#include <boost/multi_index/random_access_index.hpp>
#include <boost/multi_index/ordered_index.hpp>
#include <boost/multi_index/identity.hpp>
#include <boost/multi_index/member.hpp> 


using namespace ::boost;
using namespace ::boost::multi_index;




///////////////////////////////
//
// This file is defined up side down in the following sequence:
//
// 1. the elementary elements of a model (long and tedious definitions)
// 2. the multi index structures that define the searchable lists (shorter and higher level)
// 3. the highest level model definition that contains all model index structures 
//
//
// The following structs are needed for storing the elementary data in Boost.MultiIndex structures:
//  - Law
//  - Action
//  - Part
//  - ParameterDistribution
//  - Link_Action_To_Part
//  - Link_ParameterDistribution_To_Part
//  - Link_ParameterDistribution_To_Action
//





// TODO expand the following as needed

struct EvolvixModel__Law__type { ////////////////////////////////////////////////////////////
    long        EvolvixModel__Law_ID ;              // internal index ID
    std::string EvolvixModel__Law_UserIndex ;       // defined by model, format like version numbers (e.g. "1.2.3.1")
    std::string EvolvixModel__Law_UserName  ;       // defined by model, format like identifiers 
    
    long        EvolvixModel__LawType_ID ;              // internal index ID
    std::string EvolvixModel__LawType_UserIndex ;       // defined by parser, format like version numbers (e.g. "1.2.3.1")
    std::string EvolvixModel__LawType_UserName  ;       // defined by parser, format like identifiers 
    
    std::string EvolvixModel__LawOutput_UserName  ;             // defined by model, format like identifiers 
    std::string EvolvixModel__LawInput_Collection_UserName  ;   // defined by model, format like identifiers 
    std::string EvolvixModel__LawEquation_UserName  ;           // defined by parser, format like identifiers 
    
        
    // Define the following
    // Law abbreviation (e.g. MA, MM)
    // Law full name (MassAction, MichaelisMenten)
    // List of input parameters (function-words in string?)
    // Equation RateLaw
    // Return value def = Rate
    // Literature references describing the background  
    
    
    EvolvixModel__Law__type(
                 long     EvolvixModel__Law_ID , 
                 const    std::string &EvolvixModel__Law_UserIndex ,
                 const    std::string &EvolvixModel__Law_UserName ,

                 long     EvolvixModel__LawType_ID , 
                 const    std::string &EvolvixModel__LawType_UserIndex ,
                 const    std::string &EvolvixModel__LawType_UserName ,

                 const    std::string &EvolvixModel__LawOutput_UserName ,
                 const    std::string &EvolvixModel__LawInput_Collection_UserName 
                 const    std::string &EvolvixModel__LawEquation_UserName 
                ) 
    :   
    EvolvixModel__Law_ID                                ( EvolvixModel__Law_ID ),
    EvolvixModel__Law_UserIndex                            ( EvolvixModel__Law_UserIndex ) ,
    EvolvixModel__Law_UserName                            ( EvolvixModel__Law_UserName ) ,

    EvolvixModel__LawType_ID                                ( EvolvixModel__LawType_ID ),
    EvolvixModel__LawType_UserIndex                            ( EvolvixModel__Law_UserIndex ) ,
    EvolvixModel__LawType_UserName                            ( EvolvixModel__LawType_UserName ) ,

    EvolvixModel__LawOutput_UserName                            ( EvolvixModel__LawOutput_UserName ) ,
    EvolvixModel__LawInput_Collection_UserName                  ( EvolvixModel__LawInput_Collection_UserName ) ,
    EvolvixModel__LawEquation_UserName                           ( EvolvixModel__LawEquation_UserName ) 
    {
    }

}; ///////////////////////////////////////////////////////////////////////////// 










struct ee_model_action { ///////////////////////////////////////////////////////
    long        Internal_actionID__polng;    // index   use for stoichiometry matrix?
    std::string Model_actionID_number__postr;   // index   // ??? combine these with or without whitespace ???
    std::string Model_actionID_string__postr;   // index
    
    // equations
    std::string Model_law_forwardID_string__postr;
        //Compiled_law_forward_rate_equation_customized_string                  /// TODO  replace
        //Compiled_law_forward_propensity_equation_customized_string            /// TODO  replace
        std::string Model_law_forward_equation_customized_string__postr;     /// TODO  replace
    std::string Model_law_forward_function_parameterslist_string__postr; // parse this to get individual parameters
    
    
    std::string Model_law_backwardID_string__postr;
        //Compiled_law_forward_rate_equation_customized_string                  /// TODO  replace
        //Compiled_law_forward_propensity_equation_customized_string            /// TODO  replace
        std::string Model_law_backward_equation_customized_string__postr;     /// TODO  replace
    std::string Model_law_backward_function_parameterslist_string__postr;// parse this to get individual parameters





    
    // context
            std::string Model_action_Context_LocationIDs_list_string__postr;   // where is this action possible?                    /// TODO  replace
            std::string Model_action_Context_ModelIDs_list_string__postr;      // which model does this action come from if imported.
        ////// TODO  replace the properties above by the following  
        //    Model_locationsID_list_where_this_action_can_occur_string          //list or "all" to set default    /// TODO  replace
        //    Model_locationsID_list_where_this_action_can_NOT_occur_string  //list or "" to set default            /// TODO  replace
        //    Model_modelIDs_list_defining_this_action_string                                                      /// TODO  replace     
    
    

    
    // Literature references describing the background  
    

    ////////////////////////////////////////////////////////////////////////////
    
    // store function - bind  that computes the propensity needed here based  
    //       on a precompiled function that is selected based on model input
    
    
    //////// Not sure if the following is helpful.
    // store list of connecting arcs?
    // store list of parts (consumed, modulating, produced) involved with this and 
    //       their respective stoichiometry + functional identity?
    // store propensity function (= identical to law equation?)
    // store ODE component function (= identical to law equation?)

    ee_model_action(
                    long Internal_actionID_volng , 
                    const std::string Model_actionID_number__vostr , 
                    const std::string Model_actionID_string__vostr , 
                    const std::string Model_law_forwardID_string__vostr , 
                    const std::string Model_law_forward_equation_customized_string__vostr , 
                    const std::string Model_law_forward_function_parameterslist_string__vostr , 
                    const std::string Model_law_backwardID_string__vostr , 
                    const std::string Model_law_backward_equation_customized_string__vostr , 
                    const std::string Model_law_backward_function_parameterslist_string__vostr , 
                    const std::string Model_action_Context_LocationIDs_list_string__vostr , 
                    const std::string Model_action_Context_ModelIDs_list_string__vostr  
                    ) 
    :   
    Internal_actionID__polng                                ( Internal_actionID_volng ),
    Model_actionID_number__postr                            ( Model_actionID_number__vostr ), 
    Model_actionID_string__postr                            ( Model_actionID_string__vostr ), 
    Model_law_forwardID_string__postr                       ( Model_law_forwardID_string__vostr ), 
    Model_law_forward_equation_customized_string__postr     ( Model_law_forward_equation_customized_string__vostr ), 
    Model_law_forward_function_parameterslist_string__postr ( Model_law_forward_function_parameterslist_string__vostr ), 
    Model_law_backwardID_string__postr                      ( Model_law_backwardID_string__vostr ), 
    Model_law_backward_equation_customized_string__postr    ( Model_law_backward_equation_customized_string__vostr ), 
    Model_law_backward_function_parameterslist_string__postr( Model_law_backward_function_parameterslist_string__vostr ), 
    Model_action_Context_LocationIDs_list_string__postr     ( Model_action_Context_LocationIDs_list_string__vostr ), 
    Model_action_Context_ModelIDs_list_string__postr        ( Model_action_Context_ModelIDs_list_string__vostr )
    {
    }
    
    
                        ee_model_action( // this is for test purposes only
                                        long Internal_actionID_volng , 
                                        const std::string &Model_actionID_number__vostr , 
                                        const std::string &Model_actionID_string__vostr  
                                        ) 
                        :   Internal_actionID__polng        ( Internal_actionID_volng ),
                        Model_actionID_number__postr    ( Model_actionID_number__vostr ), 
                        Model_actionID_string__postr    ( Model_actionID_string__vostr )  
                        {
                        }
                        ee_model_action() // this is for test purposes only
                        :   Internal_actionID__polng        ( -1000000000 ),
                        Model_actionID_number__postr    ( "-1000000000" ), 
                        Model_actionID_string__postr    ( "-1000000000" )  
                        {
                        }

    
}; ///////////////////////////////////////////////////////////////////////////// 

                            struct ee_model_part_synonym { ///////////////////////////////////////////////// 
                                long        Internal_part_synonymID__polng;        // index 
                                std::string Model_partID_number__postr;            // index  unique, location independent, as imported from the model
                                std::string Model_synonym_type_string__postr;      // index  e.g. short, long, IUPAC, synonym1, synonym2, ... arbitrary
                                std::string Model_synonym_name_string__postr;      // index  payload; search for this to find partID_number that links to ee_model_part
                                std::string Model_modelIDs_list_defining_this_synonym_string__postr;   // list all modelIDs where this synonym occurs (import sources) 
                                
                            }; ///////////////////////////////////////////////////////////////////////////// 












 
struct ee_model_part_instance_local { //////////////////////////////////////////  
    // ee_model_part_instance_local is for storing initial etc counts and for further use in actual modelling
    
    // TODO rename ---
    // TODO rename long        Internal_partID_instance_local__polng; // index  use for stoichiometry matrix; location dependent
    // TODO rename long        Internal_partID_definition__polng;     // index  entry in ee_model_part_definition, location in-dependent
    // TODO rename long        Internal_locationID_definition__polng; // index  entry in ee_model_location_definition 

    long        Internal_ID_part_instance_local__polng; // index  use for stoichiometry matrix; location dependent
    long        Internal_ID_part_definition__polng;     // index  entry in ee_model_part_definition, location in-dependent
    long        Internal_ID_location_definition__polng; // index  entry in ee_model_location_definition 
    
    
                // TODO: UNCLEAR if this should really be stored here.... (maybe this is better stored in unique historic actions)
                // initial conditions context
                double      Model_part_initial_count__podbl;        // double float for parts counts, 
                std::string Model_part_initial_condition__postr;    // non-count initial conditions (e.g. genotype strings) 

    
                // Should this be stored here or elsewhere?
                // the following is valid only if the network is flat, i.e. no rules involved.
                std::string Compiled_ODE_for_this_part_string__postr;  
                std::string Compiled_ODE_for_this_part_Latex__postr;  
                // store function - bind  that computes the ODE needed here based on a sum 
                //       of precompiled functions that are selected based on model input
    
                //////// Not sure if the following is helpful. Can always be obtained by MultiIndex queries.
                // store list of connecting arcs?
                // store list of actions (consuming, modulated, producing) affected by this part and 
                //       their respective stoichiometry + functional identity?
    
    
    ee_model_part_instance_local(
                             long Internal_ID_part_instance_local__volng , 
                             long Internal_ID_part_definition__volng , 
                             long Internal_ID_location_definition__volng , 
                             double Model_part_initial_count__vodbl , 
                             const std::string Model_part_initial_condition__vostr , 
                             const std::string Compiled_ODE_for_this_part_string__vostr , 
                             const std::string Compiled_ODE_for_this_part_Latex__vostr  
                             ) 
    :   
    Internal_ID_part_instance_local__polng                                ( Internal_ID_part_instance_local__volng ),
    Internal_ID_part_definition__polng                                ( Internal_ID_part_definition__volng ),
    Internal_ID_location_definition__polng                                ( Internal_ID_location_definition__volng ),
    Model_part_initial_count__podbl                                ( Model_part_initial_count__vodbl ),
    Model_part_initial_condition__postr                                ( Model_part_initial_condition__vostr ),
    Compiled_ODE_for_this_part_string__postr                                ( Compiled_ODE_for_this_part_string__vostr ),
    Compiled_ODE_for_this_part_Latex__postr                                ( Compiled_ODE_for_this_part_Latex__vostr )    
    {
    }


}; ///////////////////////////////////////////////////////////////////////////// 

    

struct ee_model_part_definition { ////////////////////////////////////////////// 
    // ee_model_part_definition is for storing location independent key naming info, Latex string etc (the non-changing parts)

    long        Internal_ID_part_definition__polng;    // index  identifies location independent info elsewhere in program 
    // TODO rename long        Internal_partID_definition__polng;     // index  entry in ee_model_part_definition, location in-dependent

    std::string Model_partID_number__postr;            // index  unique, location independent, as imported from the model
    std::string Model_partID_short_string__postr;      // index  unique, location independent, as imported from the model
    std::string Model_part_SpeakingName_string__postr; // index  unique, location independent, as imported from the model
    std::string Model_part_Latex_string__postr;        //        unique, location independent, as imported from the model
    
    std::string Model_locations_list_where_this_part_can_be_string__postr;  // list all  locations, where this part can exist 
    std::string Model_modelIDs_list_defining_this_part_string__postr;   // list all modelIDs where this part occurs (import sources) 
    
    // initial conditions are stored in local instances
    
    // Literature references describing the background  
    
    
    ////////////////////////////////////////////////////////////////////////////
    
    //////// Not sure how to do the following.   Can always be obtained by MultiIndex queries ?? 
    // store list of synonyms - how to do this for synonym lists of different length??
    // store rule to access all elements that can play this part
    // store sequence  (which format?)
    // store structure (of complexes, which format?)
    // store function  (many different substitute identities in 
    //                  different equations; is this worth storing here?)
    
    
    ee_model_part_definition(
                    long Internal_ID_part_definition__volng , 
                    const std::string &Model_partID_number__vostr , 
                    const std::string &Model_partID_short_string__vostr , 
                    const std::string &Model_part_SpeakingName_string__vostr , 
                    const std::string &Model_part_Latex_string__vostr , 
                    const std::string &Model_locations_list_where_this_part_can_be_string__vostr , 
                    const std::string &Model_modelIDs_list_defining_this_part_string__vostr  
                    ) 
    :   
    Internal_ID_part_definition__polng                                ( Internal_ID_part_definition__volng ),
    Model_partID_number__postr                                ( Model_partID_number__vostr ),
    Model_partID_short_string__postr                                ( Model_partID_short_string__vostr ),
    Model_part_SpeakingName_string__postr                                ( Model_part_SpeakingName_string__vostr ),
    Model_part_Latex_string__postr                                ( Model_part_Latex_string__vostr ),
    Model_locations_list_where_this_part_can_be_string__postr                                ( Model_locations_list_where_this_part_can_be_string__vostr ),
    Model_modelIDs_list_defining_this_part_string__postr                                ( Model_modelIDs_list_defining_this_part_string__vostr )     {
    }
    
    
    
}; ///////////////////////////////////////////////////////////////////////////// 





enum ee_model_arc_type_enu {
    // allows multiplying with stoichiometry to get stoichoimetry matrix entry
    Consuming_Model_arc_type_eni    = -1, 
    Modulating_Model_arc_type_eni   = 0,
    Producing_Model_arc_type_eni    = +1
    };

struct ee_model_arc { ///////////////////////////////////////////////////////////// 
    long        Internal_arcID__polng;              // index
    long        Internal_partID__polng;             // index  use for stoichiometry matrix?
    long        Internal_actionID__polng;           // index  use for stoichiometry matrix?

    
    
    // maybe the following two are needed for written equations ??? maybe not ???
    std::string Model_partID_number__postr;            // index  //    not clear if needed!
    std::string Model_actionID_number__postr;          // index  //    not clear if needed!

    
    // ee_model_arc_type_enu  Model_arc_TypeID__poenu;   
    int  Model_arc_TypeID__point;                                   // TODO rename to Internal_arc_TypeID__point
    std::string         Model_arc_TypeID_string__postr;   
    
    long                Model_part_stoichiometry_number__polng;
    std::string         Model_part_functional_identity_in_this_action_string__postr;
    std::string         Model_part_function_parameterslist_in_this_action_string__postr;
    
            // TODO change the three names above to the following names!
            //    long                Model_stoichiometry_number__polng;
            //    std::string         Model_functional_identity_of_part__postr;
            //    std::string         Model_functional_parameterslist_of_part__postr;

    
    // Literature references describing the background  of this interaction 
    // (e.g. why is this part (entity) part of this action?
    

    
    ////////////////////////////////////////////////////////////////////////////
    
    
    // Elementary Changes ??
    
    // Should this be stored here or elsewhere?
    // the following is valid only if the network is flat, i.e. no rules involved.
    std::string Compiled_ODE_DiffEquat_for_this_ElementaryChange_string__postr;  
    std::string Compiled_SSA_Propensity_for_this_ElementaryChange_string__postr;  
    // store function - bind  that computes the ODE needed here based on a sum 
    //       of precompiled functions that are selected based on model input
    
    
    ee_model_arc(
                 long Internal_arcID__volng , 
                 long Internal_partID__volng , 
                 long Internal_actionID__volng , 
                  
                 const std::string &Model_partID_number__rostr , 
                 const std::string &Model_actionID_number__rostr , 
                 
                 // ee_model_arc_type_enu  Model_arc_TypeID__voenu ,    
                 int  Model_arc_TypeID__voint ,    
                 std::string         Model_arc_TypeID_string__rostr,  
                 
                 long                Model_part_stoichiometry_number__volng,
                 std::string         Model_part_functional_identity_in_this_action_string__rostr,
                 std::string         Model_part_function_parameterslist_in_this_action_string__rostr 
    ) 
    :   
    Internal_arcID__polng                               ( Internal_arcID__volng ),
    Internal_partID__polng                              ( Internal_partID__volng ),
    Internal_actionID__polng                            ( Internal_actionID__volng ),
    Model_partID_number__postr                          ( Model_partID_number__rostr ),
    Model_actionID_number__postr                        ( Model_actionID_number__rostr ),
    Model_arc_TypeID__point                             ( Model_arc_TypeID__voint ),
    Model_arc_TypeID_string__postr                      ( Model_arc_TypeID_string__rostr ),
    Model_part_stoichiometry_number__polng              ( Model_part_stoichiometry_number__volng ),
    Model_part_functional_identity_in_this_action_string__postr         ( Model_part_functional_identity_in_this_action_string__rostr ),
    Model_part_function_parameterslist_in_this_action_string__postr     ( Model_part_function_parameterslist_in_this_action_string__rostr )     {
    }
    
    
}; ///////////////////////////////////////////////////////////////////////////// 





struct ee_model_parameter { //////////////////////////////////////////////////////
    // includes "Model_distributions_input" i.e. all prior distributions as estimated from references
    long        Internal_parameterID__polng;              // index
    std::string Model_parameterID_string__postr;          // index
    double      Internal_parameter_value__podbl;           
    
    // Literature references describing the background  
    
    ee_model_parameter(
                       long     Internal_parameterID__volng , 
                       const    std::string &Model_parameterID_string__rostr ,
                       double   Internal_parameter_value__volng   
                             ) 
    :   
    Internal_parameterID__polng                                ( Internal_parameterID__volng ),
    Model_parameterID_string__postr                            ( Model_parameterID_string__rostr ) ,   
    Internal_parameter_value__podbl                            ( Internal_parameter_value__volng )
    {
    }

}; ///////////////////////////////////////////////////////////////////////////// 













//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 

// The following definetions set up the MultiIndex containers needed 

//  - Law
//  - Action
//  - Part
//  - ParameterDistribution
//  - Link_Action_To_Part
//  - Link_ParameterDistribution_To_Part
//  - Link_ParameterDistribution_To_Action

//    EvolvixModel__Laws__ContainerMultiIndex_type                    Laws        ;
//    EvolvixModel__Actions__ContainerMultiIndex_type                 Actions     ;
//    EvolvixModel__Parts__ContainerMultiIndex_type                   Parts       ;
//    EvolvixModel__ParameterDistributions__ContainerMultiIndex_type              ParameterDistributions  ;
//    EvolvixModel__Links_Action_To_Part__ContainerMultiIndex_type                Links_Action_To_Part    ;
//    EvolvixModel__Links_ParameterDistribution_To_Part__ContainerMultiIndex_type        Links_ParameterDistribution_To_Part    ;
//    EvolvixModel__Links_ParameterDistribution_To_Action__ContainerMultiIndex_type      Links_ParameterDistribution_To_Action  ;



////////////////////////////////  MultiIndex for Laws


// define structs for tags to allow for convenient mnemnonics when calling indexes
struct EvolvixModel__Law_ID__tag {};
struct EvolvixModel__Law_UserIndex__tag {};
struct EvolvixModel__Law_UserName__tag {};

struct EvolvixModel__LawType_ID__tag {};
struct EvolvixModel__LawType_UserIndex__tag {};
struct EvolvixModel__LawType_UserName__tag {};

struct EvolvixModel__LawOutput_UserName__tag {};   // = rate for LawType RateLaw
// no need to search for input parameters (= list)
// no need to search for equation from ANTLR


typedef boost::multi_index::multi_index_container< 
    EvolvixModel__Law__type, 
    boost::multi_index::indexed_by< 
        boost::multi_index::ordered_unique< 
            boost::multi_index::tag<EvolvixModel__Law_ID__tag>,
            boost::multi_index::member< 
                ee_model_law, long, &EvolvixModel__Law__type::               Internal_lawID__polng 
            > 
        >,        

        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<EvolvixModel__Law_UserIndex__tag>,
            boost::multi_index::member< 
                ee_model_law, std::string, &EvolvixModel__Law__type::Model_lawID_string__postr 
            > 
        >
        
        
        //.... continue by listing outher indexcies...
        
        
        
    > 
> EvolvixModel__Laws__ContainerMultiIndex_type; 















-------------------

 

////////////////////////////////  MultiIndex for Actions


// define structs for tags to allow for convenient mnemnonics when calling indexes
struct Internal_actionID__tag {};
struct Model_actionID_number__tag {};
struct Model_actionID_string__tag {};



typedef boost::multi_index::multi_index_container< 
    ee_model_action, 
    boost::multi_index::indexed_by< 
        boost::multi_index::ordered_unique< 
            boost::multi_index::tag<Internal_actionID__tag>,
            boost::multi_index::member< 
                ee_model_action, long, &ee_model_action::Internal_actionID__polng 
            > 
        >,        
        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<Model_actionID_number__tag>,
            boost::multi_index::member< 
                ee_model_action, std::string, &ee_model_action::Model_actionID_number__postr 
            > 
        >,        
        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<Model_actionID_string__tag>,
            boost::multi_index::member< 
                ee_model_action, std::string, &ee_model_action::Model_actionID_string__postr 
            > 
        >  
    > 
> ee_model_action_MultIndex; 




////////////////////////////////  MultiIndex for Part definitions



// define structs for tags to allow for convenient mnemnonics when calling indexes
struct Internal_ID_part_definition__tag {};
struct Model_partID_number__tag {};
struct Model_partID_short_string__tag {};
struct Model_part_SpeakingName_string__tag {};



typedef boost::multi_index::multi_index_container< 
    ee_model_part_definition, 
    boost::multi_index::indexed_by< 
        boost::multi_index::ordered_unique< 
            boost::multi_index::tag<Internal_ID_part_definition__tag>,
            boost::multi_index::member< 
                ee_model_part_definition, long, &ee_model_part_definition::Internal_ID_part_definition__polng 
            > 
        >,        
        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<Model_partID_number__tag>,
            boost::multi_index::member< 
                ee_model_part_definition, std::string, &ee_model_part_definition::Model_partID_number__postr 
            > 
        >,        
        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<Model_partID_short_string__tag>,
            boost::multi_index::member< 
                ee_model_part_definition, std::string, &ee_model_part_definition::Model_partID_short_string__postr 
            > 
        >,  
        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<Model_part_SpeakingName_string__tag>,
            boost::multi_index::member< 
                ee_model_part_definition, std::string, &ee_model_part_definition::Model_part_SpeakingName_string__postr 
            > 
        >  
    > 
> ee_model_part_definition_MultIndex; 



////////////////////////////////  MultiIndex for Part instances local


// define structs for tags to allow for convenient mnemnonics when calling indexes
struct Internal_ID_part_instance_local__tag {};
// defined above: struct Internal_ID_part_definition__tag {};
struct Internal_ID_location_definition__tag {};



typedef boost::multi_index::multi_index_container< 
    ee_model_part_instance_local, 
    boost::multi_index::indexed_by< 
        boost::multi_index::ordered_unique< 
            boost::multi_index::tag<Internal_ID_part_instance_local__tag>,
            boost::multi_index::member< 
                ee_model_part_instance_local, long, &ee_model_part_instance_local::Internal_ID_part_instance_local__polng 
            > 
        >,        
        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<Internal_ID_part_definition__tag>,
            boost::multi_index::member< 
                ee_model_part_instance_local, long, &ee_model_part_instance_local::Internal_ID_part_definition__polng 
            > 
        >,        
        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<Internal_ID_location_definition__tag>,
            boost::multi_index::member< 
                ee_model_part_instance_local, long, &ee_model_part_instance_local::Internal_ID_location_definition__polng 
            > 
        > 
    > 
> ee_model_part_instance_local_MultIndex; 




////////////////////////////////  MultiIndex for Arcs


// define structs for tags to allow for convenient mnemnonics when calling indexes
struct Internal_arcID__tag {};
struct Internal_partID__tag {};
// struct Internal_actionID__tag {};
// struct Model_partID_number__tag {};
// struct Model_actionID_number__tag {};

typedef boost::multi_index::multi_index_container< 
    ee_model_arc, 
    boost::multi_index::indexed_by< 
        boost::multi_index::ordered_unique< 
            boost::multi_index::tag<Internal_arcID__tag>,
            boost::multi_index::member< 
                ee_model_arc, long, &ee_model_arc::Internal_arcID__polng 
            > 
        >,        

        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<Internal_partID__tag>,
            boost::multi_index::member< 
                ee_model_arc, long, &ee_model_arc::Internal_partID__polng 
            > 
        >,        
        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<Internal_actionID__tag>,
            boost::multi_index::member< 
                ee_model_arc, long, &ee_model_arc::Internal_actionID__polng 
            > 
        >,        
        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<Model_partID_number__tag>,
            boost::multi_index::member< 
                ee_model_arc, std::string, &ee_model_arc::Model_partID_number__postr 
            > 
        >,        
        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<Model_actionID_number__tag>,
            boost::multi_index::member< 
                ee_model_arc, std::string, &ee_model_arc::Model_actionID_number__postr 
            > 
        >
    > 
> ee_model_arc_MultIndex; 





////////////////////////////////  MultiIndex for Parameters




// define structs for tags to allow for convenient mnemnonics when calling indexes
struct Internal_parameterID__tag {};
struct Model_parameterID_string__tag {};

typedef boost::multi_index::multi_index_container< 
    ee_model_parameter, 
    boost::multi_index::indexed_by< 
        boost::multi_index::ordered_unique< 
            boost::multi_index::tag<Internal_lawID__tag>,
            boost::multi_index::member< 
                ee_model_parameter, long, &ee_model_parameter::Internal_parameterID__polng 
            > 
        >,        

        boost::multi_index::ordered_non_unique< 
            boost::multi_index::tag<Model_partID_number__tag>,
            boost::multi_index::member< 
                ee_model_parameter, std::string, &ee_model_parameter::Model_parameterID_string__postr 
            > 
        >
    > 
> ee_model_parameter_MultIndex; 








//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 

// The following superstructure brings it all together and includes the complete model description

struct EvolvixModel_Parsed_type {

//  - Law
//  - Action
//  - Part
//  - ParameterDistribution
//  - Link_Action_To_Part
//  - Link_ParameterDistribution_To_Part
//  - Link_ParameterDistribution_To_Action

    EvolvixModel__Laws__ContainerMultiIndex_type                    Laws        ;
    EvolvixModel__Actions__ContainerMultiIndex_type                 Actions     ;
    EvolvixModel__Parts__ContainerMultiIndex_type                   Parts       ;
    EvolvixModel__ParameterDistributions__ContainerMultiIndex_type              ParameterDistributions  ;
    EvolvixModel__Links_Action_To_Part__ContainerMultiIndex_type                Links_Action_To_Part    ;
    EvolvixModel__Links_ParameterDistribution_To_Part__ContainerMultiIndex_type        Links_ParameterDistribution_To_Part    ;
    EvolvixModel__Links_ParameterDistribution_To_Action__ContainerMultiIndex_type      Links_ParameterDistribution_To_Action  ;
    
};





// test function that checks out if the internal representation behaves as it should
// to make sure the parser will not introduce errors into the model.
int Evolvix_Model_Parsed_type__Test_Function_global ();   





#endif // DEFINED_Evolvix_Model_Parsed_type_LIGRTSCIEWLSPGLRI940349