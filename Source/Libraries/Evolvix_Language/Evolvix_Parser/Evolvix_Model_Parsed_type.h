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




///////////////////////////////////////////////////////////////////////////////////////////////////////
///
/// This file defines the parsed Evolvix model that will need some further transformations before being ready for passing it on. 
/// The sequence of definitions here is "upside down" in that the most interesting (highest level) definitions come at the end.
/// Overview of definitions:
/// 
/// 1. the elementary elements of a model (long and tedious definitions)
/// 2. the multi index structures that define the searchable lists (shorter and higher level)
/// 3. the highest level model definition that contains all model index structures 
///
///
/// The following structs are needed for storing the elementary data in Boost.MultiIndex structures:
///
///  - LawDefined:
///    EvolvixModel__LawDefined__type                                   instances stored in   
///    EvolvixModel__LawsDefined__ContainerMultiIndex_type
/// 
///  - Action:
///    EvolvixModel__Action__type                                       instances stored in   
///    EvolvixModel__Actions__ContainerMultiIndex_type
/// 
///  - Part:
///    EvolvixModel__Part__type                                         instances stored in   
///    EvolvixModel__Parts__ContainerMultiIndex_type
/// 
///  - Link_Action_To_Part:
///    EvolvixModel__Link_Action_To_Part__type                          instances stored in   
///    EvolvixModel__Links_Action_To_Part__ContainerMultiIndex_type
/// 
///
/// *** The following are not for now. Todo later, when introducing the keyword "parameter".
///
///  - Parameter:
///    EvolvixModel__Parameter__type                                    instances stored in   
///    EvolvixModel__Parameters__ContainerMultiIndex_type
/// 
///  - Link_Parameter_To_Part:
///    EvolvixModel__Link_Parameter_To_Part__type                       instances stored in   
///    EvolvixModel__Links_Parameter_To_Part__ContainerMultiIndex_type
/// 
///  - Link_Parameter_To_Action:
///    EvolvixModel__Link_Parameter_To_Action__type                     instances stored in   
///    EvolvixModel__Links_Parameter_To_Action__ContainerMultiIndex_type
/// 
///////////////////////////////////////////////////////////////////////////////////////////////////////
///
///
///  Usage:
///  1. Parse a given evolvix file and fill datastructures below with whatever info is available.
///  2. Walk over datastructures below and compare to fill in necessary details, draw links,
///     conduct checks, and transform equations. Produce specific error messages if necessary.
///  3. Then everything is ready for transformation into Analyzer specific model representations.





//////////////////////////////////////////////////////////////////////////////////////////////////// 
///  - LawDefined:
///    EvolvixModel__LawDefined__type                                   instances stored in   
///    EvolvixModel__LawsDefined__ContainerMultiIndex_type
/// 
///  Usage:
///  1. Parse each LawDefined. Nothing else needs to be done before that.
///     (This law definition is needed to build the equations inside of the actions)
///  3. Then everything is ready for transformation into Analyzer specific model representations


struct EvolvixModel__LawDefined__type { ////////////////////////////////////////////////////////////

    long        Law_ID ;                // internal index ID
    std::string Law_UserIndex ;         // defined by keyword "law" or internal code, format like version numbers (e.g. "1.2.3.1")
    std::string Law_UserName  ;         // defined by keyword "law" or internal code, format like identifiers 
    
    long        LawType_ID ;            // internal index ID
    std::string LawType_UserIndex ;     // defined by internal code, format like version numbers (e.g. "1.2.3.1")
    std::string LawType_UserName  ;     // defined by internal code, format like identifiers 
    
    std::string Law_OutputType  ;       // defined by keyword "law" or internal code, format in <identifier> identifiers (e.g. <Rate>)
    std::string Law_InputParametersList;// defined by keyword "law" or internal code, format list as sequence of <ID> <ID> <ID> ...
    std::string Law_MathFormula  ;      // muparser ready syntax with identifiers as only variables.
    
    
    /// Constructor for easy initialization
    EvolvixModel__LawDefined__type(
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

                // TODO elsewhere:
                    // Define the following
                    // Law abbreviation (e.g. MA, MM)
                    // Law full name (MassAction, MichaelisMenten)
                    // List of input parameters (function-words in string?)
                    // Equation RateLaw
                    // Return value def = Rate
                    // Literature references describing the background  

    

}; ///////////////////////////////////////////////////////////////////////////// 





//////////////////////////////////////////////////////////////////////////////////////////////
///  - Action:
///    EvolvixModel__Action__type                                       instances stored in   
///    EvolvixModel__Actions__ContainerMultiIndex_type
///
///  Usage:
///  1. Parse each action and report all details given in the action 
///     (incl parts list, parameter substitution lists etc).
///  2. Complete the parsing of all files to make sure all law definitions etc are known.
///  3. Identify the Law associated with the action and store its ID in the Law_IDs.
///  4. Take the generic MathFormula of the associated law and substitute its generic variables 
///     by the specifics given in this action.
///  5. Then everything is ready for transformation into Analyzer specific model representations

struct EvolvixModel__Action__type { ///////////////////////////////////////////////////////


    long            Action_ID ;         /// internal index ID
    std::string     Action_UserIndex ;  /// defined by keyword "action", format like version numbers (eg. "1.2")
    std::string     Action_UserName  ;  /// defined by keyword "action", format like identifiers 


    /// Law_ID //////////////////////////////////////////////////////////////////////////
    /// - Is the finally determined and checked internal index ID, 
    ///   as determined after searching the full list of laws after everything has ben parsed.
    /// - Used to identify MathFormula.
    /// - The standard is all forward laws. Backreactions need to be specified explicitly ("_Reverse").
    long            Law_ID_Forward ;     
    long            Law_ID_Reverse ;     
    
    /// Law_Reference_AsSpecifedInAction ////////////////////////////////////////////////
    /// Law reference is a name or index or alias as provided by the user in the action. 
    /// Directly stored here while parsing. Match to Law has not yet been made.
    std::string     Law_Reference_AsSpecifedInAction_Forward ;  
    std::string     Law_Reference_AsSpecifedInAction_Reverse ;  
    
    /// Law_InputParametersList_AsSpecifedInAction //////////////////////////////////////
    ///
    /// Complete list of input parameters for the law specified is compiled while walking
    /// over the whole action. Each entry is added after the last one in one long string.
    /// Format is as follows:
    ///     {ActionSpecificValue}<ParameterName> {ActionSpecificValue}<ParameterName> ...
    /// where the ActionSpecificValue can be the name of a part pointing to its counter or
    /// a value that is substituted for a parameter in the law for this action. Example:
    ///     {AcetylCoA}<substrate> {50}<Km> {0.5}<kcat> {HMGSDx}<enzyme> 
    /// Postprocessing will substitute all <> values in equations for their {} counterparts.
    /// 
    /// Future extensions: point to external parameter definitions that do anything from
    /// easy exchangable point estimates to pick current value from distributions to complex parameters...
    ///
    /// Both following lists are compiled while walking over the whole action:
    ///   _Forward covers sections "consumed, modifying, forward_law, produced", but not "backward_law" 
    ///   _Reverse covers sections "produced, modifying, backward_law, consumed", but not "forward_law" 
    /// In the absence of more complex parameters, these lists are all that is needed for avoiding "goto":
    std::string     Law_InputParametersList_AsSpecifedInAction_Forward ; 
    std::string     Law_InputParametersList_AsSpecifedInAction_Reverse ; 
    
    /// Law_MathFormula_AdaptedForThisAction //////////////////////////////////////////// 
    /// 
    /// Can only be compiled after file parsing is complete. Produced by combining information  
    /// in   Law_ID->Law_MathFormula   and   Action_ID->Law_InputParametersList_AsSpecifedInAction   .
    /// These equations are ready for evaluation in muParser.
    /// One is applied for the forward action, the other for the reverse action.
    /// LaTeX versions of these equations are produced as well for convenience.
    ///
    /// To compile ODEs, the equation given here is the "Elementary Change", the building block that
    /// ODEs are made out of. To get ODEs, walk over all actions associated with a part and add the following
    ///    ODE += Link_ID->TypeOfStoichiometry * Link_ID->Stoichiometry * Action_ID->Law_MathFormula_AdaptedForThisAction
    /// 
    /// These equations remain valid for rule based models, as long as the part counts are 
    /// replaced by corresponding group counts.
    ///
    std::string     Law_MathFormula_AdaptedForThisAction_Forward        ; /// ready for muParser computing   
    std::string     Law_MathFormula_AdaptedForThisAction_Reverse        ; /// ready for muParser computing   
    std::string     Law_MathFormula_AdaptedForThisAction_Forward_LaTeX  ; /// ready for publishing (equation only)
    std::string     Law_MathFormula_AdaptedForThisAction_Reverse_LaTeX  ; /// ready for publishing (equation only)  


    /// Action_AsChemicalEquation_LaTeX ////////////////////////////////////////////////// 
    /// The following stores a pretty equation for a full blown latex description of the model
    std::string     Law_MathFormula_AdaptedForThisAction_Reverse_LaTeX  ; /// ready for publishing with nice reaction arrows...


    /// List of parts specified
    /// These are mostly maintained to help error reporting when no IDs are specified.
    /// The perspective of the foward action is taken, as most actions are not reversible
    /// For reverse actions you need to reverse the order as specified:
    ///   Forward perspective   ( ==   neutral LHS/RHS names  ==  Reverse perspective )
    ///      Consumed           ( ==     Left_Hand_Side       ==     Produced         )
    ///      Modifying          ( ==     on both sides        ==     Modifying        )
    ///      Produced           ( ==     Left_Hand_Side       ==     Consumed         )
    /// Lists keep stoichiometry + given part names + <functional_identity> to help users identify errors.
    std::string     Parts_List_Consumed  ;    /// Parts consumed by the action
    std::string     Parts_List_Modifying ;    /// Parts modifying the action
    std::string     Parts_List_Produced  ;    /// Parts produced by the action


    
                // **** TODO  extensions ****
                // Space for spatial processing  
                //    Model_locationsID_list_where_this_action_can_occur_string      // where is this action possible?     //list or "all" to set default   
                //    Model_locationsID_list_where_this_action_can_NOT_occur_string  // where is this action NOT possible? //list or "" to set default   
                // Multi-file processing    
                //    Model_modelIDs_list_defining_this_action_string                // which model does this action come from if imported.                                     
                // Synonym support
                //    structures that make it easy to refer to the same IDs by short, long, Latex, Graphics, and many other synonym names
                //    here is an older idea to process.
                            // ********************************************************************************************************
                            //  struct Model_part_synonym  or also  Model_action_synonym etc ...??? make synonyms general??  
                            //    long        Part_ID    ;
                            //    long        SynonymID  ;
                            //    std::string Part_UserIndex,    Part_UserName;      // index  unique, location independent, as imported from the model
                            //    std::string SynonymType                     ;      // index  e.g. short, long, IUPAC, synonym1, synonym2, ... arbitrary
                            //    std::string SynonymName                            // index  payload; search for this to find Part_ID that links to Model_Opart
                            //    std::string ModelIDs_list_defining_this_synonym;   // list all modelIDs where this synonym occurs (import sources) 
                            //}; ******************************************************************************************************
                // Comments
                //    Literature references describing the background  
                // FastCompute
                //    Store pointer to a precompiled function here for known rate laws that are in a built in library
                //    These functions are preconfigured to the degree possible. 
                //      store function - bind  that computes the ODE needed here based on a sum 
                //      of precompiled functions that are selected based on model input
                //
                // Parameters: allow for external parameters that are not just substituted into eqns as numbers...
                //
                // ////// Not sure if the following is helpful.
                //    store list of connecting arcs?



    /// Constructor for full initialization by parser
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










//////////////////////////////////////////////////////////////////////////////////////////////
///  - Part:
///    EvolvixModel__Part__type                                         instances stored in   
///    EvolvixModel__Parts__ContainerMultiIndex_type
///
///  Usage:
///  1. Parse each part and report all details given in a new or existing parts structure 
///     (incl parts names, initial counts, etc). For parts defined implicitly in actions, only store what is known.
///  2. Complete the parsing of all files to make sure there is nothing more to say about this part.
///  3. Merge explicit and implicit parts. If a flag is set requiring that each part used in an action
///     be defined explicitly somewhere else (e.g. to catch typos), then report non-mergable parts as errors.
///  4. Wait until all MathFormula processing for actions has been completed, 
///     so each action has a well defined rate law, see usage of actions. 
///     Stop here if you only need Stochastic Simulations. 
///  5. For each Part walk over all actions it is involved in and compile a global CountChangeRate from all
///     actions that either produce or destroy this part. Store the results in the corresponding complied laws.
///     The muParser version is ready for integration into ODE solvers, the LaTeX version is ready for publication.
///  6. TODO: Compile higher derivatives like Jacobian or Hessian from the CountChangeRate equations
///     if needed for an Analyzer, but these are stored elsewhere outside of the parts.
///  7. Everything is ready for transformation into Analyzer specific model representations.
///  Computing CountChangeRates for parts is not possible if rule-based modelling is needed for simulation.

struct EvolvixModel__Part__type { ///////////////////////////////////////////////////////

    long            Part_ID ;         /// internal index ID
    std::string     Part_UserIndex ;  /// defined by keyword "part", format like version numbers (eg. "1.2")
    std::string     Part_UserName  ;  /// defined by keyword "part", format like identifiers 
    

    /// Part_NameImplicit_AsSpecifedInAction /////////////////////////////////////// 
    /// Parts can be defined implicitly, just by listing them in an action or explicitly by using the keyword "part". 
    /// It is not clear if implicit part names are a UserIndex, UserName or 
    /// any of the other defined names specified below (or a synonym defined later).
    /// All files will need to be parsed, before this can be decided and parts can be merged appropriately.
    /// 
    /// Before accepting a new implicit part definition (i.e. any part, listed in an action): 
    ///  1. Check all existing implicit definitions, as reoccurrence will signify that this is the same part.
    ///  2. A new implicit part definition will have empty identifiers etc in all other places, 
    ///     so these indices cannot be unique (except Part_ID).
    /// Merging implicit with explicit part definitions:
    ///  1. For each implicit part def, walk over all explicit part defs.
    ///  2.   - for a given part def check all potential candidates (UserIndex, UserName, Long, Short, Latex ...)
    ///  3.   - if there is a match, then 
    ///  4.        - replace the Part_ID in all links between the implicit def and actions by the explicit def.
    ///  5.        - adjust the parts list in actions: do nothing, replace or add (pending a flag set by user).
    ///  6.        - move over all data (i.e. the implicit name def) from the implicit to the explicit def.
    ///  7.        - delete the implicit name def.
    ///  8. Goto 1. to check next implicit part.
    std::string     Name_Implicit_AsSpecifedInAction  ;  /// defined by user on the fly in action, format: contains anything but spaces 
    
    /// Definition_Status /////////////////
    /// See explanations for EvolvixModel__Part_Definition_Status__enu below
    /// Having numers here allows for a quick search for errors (<0) or incomplete merges (>0)
    int             Definition_Status ; /// If OK, then Definition_Status == Part_Definition_Status_Ready_For_Use == 0.
    
    
    /// Convenient names  /////////////////////////////////////// 
    /// - A full naming system with synonyms etc will need to follow later. 
    /// - These are just the most frequently needed identifiers for a part.
    ///   They can be defined using the keyword "part". 
    /// - All these identifiers must be UNIQE among ALL such identifiers of all parts in a model,
    ///   else a     Part_Definition_Status_Merging_Conflicts_Error   will occur. 
    ///   Only one exception is allowed: "" means no definition and all parts are allowed to have that.
    ///   Allowing "" means we cannot use the uniqueness enforcing mechanisms of boost MultiIndex.
    /// - Check uniqueness after partsing the whole model to produce a full list of all errors
    ///   and do not just stop after the first error has been found (=> reduce round trips needed for fixing bugs)
    std::string     Name_Short          ;  /// unique short name for use in equations, parameter selection etc, where long names are tedious.
    std::string     Name_Short_LaTeX    ;  /// same as short name, only preformatted ready to be dropped into LaTeX math mode.
    std::string     Name_Speaking       ;  /// full speaking scientific, chemical or other long name (allows for maximal flexibility in ASCII)
    std::string     Name_Speaking_LaTeX ;  /// same as speaking name, only preformatted ready to be dropped into LaTeX math mode.
    std::string     Name_Graph_LaTeX    ;  /// graph (e.g. of chem symbol) preformatted and ready to be dropped into the appropriate LaTeX context.
    


    /// Counting numbers of parts in a simulation /////////////////////////////////////// 
    /// - Evolvix uses counts of parts, not concentrations. 
    /// - This counter is a global sum of all parts of this type in the whole model.
    /// - Current indicates simulation time. If simulation has not yet started, then this is initialization time. 
    double          Count_Global_Current ;     

     
    /// Law_CountChangeRate_CompiledForThisPart //////////////////////////////////////////// 
    /// These equations are produced by combining information  
    /// in          AssociatedAction->Law_ID->Law_MathFormula   
    /// and         Stochiometry from Law_InputParametersList_AsSpecifedInAction   
    /// and         the sign change (Consume-, produce+) for this part in that action.
    /// These equations are ready for evaluation in muParser and are only forward in time.
    /// To derive, see steps for using parts above: 
    ///  4. Wait until all MathFormula processing for actions has been completed, 
    ///     so each action has a well defined rate law, see usage of actions. 
    ///     Stop here if you only need Stochastic Simulations. 
    ///  5. For each Part walk over all actions it is involved in and compile a global CountChangeRate from all
    ///     actions that either produce or destroy this part. Store the results in the corresponding complied laws.
    ///     The muParser version is ready for integration into ODE solvers, the LaTeX version is ready for publication.
    ///  6. TODO: Compile higher derivatives like Jacobian or Hessian from the CountChangeRate equations
    ///     if needed for an Analyzer, but these are stored elsewhere outside of the parts.
    ///  Computing CountChangeRates for parts is not possible if rule-based modelling is needed for simulation.
    std::string     Law_CountChangeRate_CompiledForThisPart       ;  // ready for muParser computing
    std::string     Law_CountChangeRate_CompiledForThisPart_LaTeX ;  // ready for publishing
    

    /// List of actions associated with a part
    /// These are mostly maintained to help error reporting or debugging. 
    /// These lists provide a view of a model similar to that provided by  
    /// ordinary differential equations (or some process algebras like Bio-PEPA).
    /// Actions 
    ///         Consuming (stoich >0), 
    ///         ModifiedBy (stoich = 0) and 
    ///         Producing (stoich <0) this part  
    /// are all sorted into their respective lists, while reporting full stoichiometry (stoich).
    /// Default format (separator: space; always include sign of stochiometry, except for 0):     
    ///       stoich1<Action1_UserName> stoich2<Action2_UserName> stoich3<Action3_UserName>
    /// Example concatenating all lists:  "+3<ActionA> +1<ActionB> 0<ActionD> -2<ActionG>"
    /// 
    /// Forward and reverse actions are treated as two independent actions, where the direction
    /// is indicated only after the reverse Action_UserName by adding ",Back". Example:
    ///         Consuming:  -2<ActionA,Back> 
    ///         Producing:  +2<ActionA> -2<ActionA,Back> 
    /// 
    std::string     Actions_List_Consuming   ;    /// Actions consuming this part
    std::string     Actions_List_ModifiedBy  ;    /// Actions modified by this part
    std::string     Actions_List_Producing   ;    /// Actions producing this part
    
     
     
     
                // **** TODO  extensions ****
                // Space for spatial processing  
                //   - Maybe Counts are better stored in unique historic actions associated with a part.
                //   - Do we need to differentiate between part and part_instance_local? is this only for compartments or metapopulations? or grids or open spaces?
                //   - what else do we need for defining parts separately (and not implicitly as part of actions)
                //   - Where is the location of a part being stored?
                //   -   Model_locationsID_list_where_this_action_can_occur_string      // where is this action possible?     //list or "all" to set default   
                //   -   Model_locationsID_list_where_this_action_can_NOT_occur_string  // where is this action NOT possible? //list or "" to set default 
                // Do we need a separate type like this for each spearate space that needs to be tracked independently:
                //          EvolvixModel__Part_Instance_Local__type (
                //             long Part_Instance_Local_ID , 
                //             long Part_ID , 
                //             long Space_Compartment_ID , 
                //             double Count_Global_Current , 
                //             const std::string Compiled_ODE_for_this_part_string__vostr , 
                //             const std::string Compiled_ODE_for_this_part_Latex__vostr  ... ) 
                    
                // Initialization of non-counter parts:      
                //     How do we store initial conditions (e.g. genotype strings etc)?
                //     e.g.      const std::string  Model_part_initial_condition     ?
                // Multi-file processing    
                //     Model_modelIDs_list_defining_this_action_string                // which model does this action come from if imported.                                     
                // Synonym support
                //     structures that make it easy to refer to the same IDs by short, long, Latex, Graphics, and many other synonym names
                //     here is an older idea to process.
                            // ********************************************************************************************************
                            //  struct Model_part_synonym  or also  Model_action_synonym etc ...??? make synonyms general??  
                            //    long        Part_ID    ;
                            //    long        SynonymID  ;
                            //    std::string Part_UserIndex,    Part_UserName;      // index  unique, location independent, as imported from the model
                            //    std::string SynonymType                     ;      // index  e.g. short, long, IUPAC, synonym1, synonym2, ... arbitrary
                            //    std::string SynonymName                            // index  payload; search for this to find Part_ID that links to Model_Opart
                            //    std::string ModelIDs_list_defining_this_synonym;   // list all modelIDs where this synonym occurs (import sources) 
                            //}; ******************************************************************************************************
                // Comments
                //     Literature references describing background  
                // FastCompute via function bind?
                //     Store pointer to a precompiled Law_CountChangeRate_CompiledForThisPart for sums of 
                //     known rate laws that are in a built in library
                //     store function - bind  that computes the ODE needed here based on a sum 
                //     of precompiled functions that are selected based on model input

                //     These functions are preconfigured to the degree possible. 
                //
                // ////// Not sure if the following is helpful.
                //     store list of connecting arcs?
                //
                // ////// Open questions:
                // Not sure how to do the following.   Can the following info always be obtained by MultiIndex queries?
                // store list of synonyms - how to do this for synonym lists of different length??
                // store rule to access all elements that can play this part
                // store sequence  (which format?)
                // store structure (of complexes, which format?)
                // store function  (many different substitute identities in 
                //                  different equations; is this worth storing here?)


    
    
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


///////////////////////////////////////////////////
/// EvolvixModel__Part_Definition_Status    
///
/// This variable is an index to make searching all parts defs easy.
/// All parts explicitly defined by the "part" keyword have first       "Part_Definition_Status_Explicit_Only" = 2.
/// All parts implicitly defined by the "action" keyword have first     "Part_Definition_Status_Implicit_Only" = 1.
/// Parts where explicit and implicit defs were merged OK ahve          "Part_Definition_Status_Ready_For_Use" = 0.
/// Parts where one implicit def maches multiple explicit defs at merge "Part_Definition_Status_Merging_Conflicts_Error"  = -1.
/// What else could go wrong? Make all errors negative.
/// Parts with multiple implicit def conflicts do not exist, as these are defined to be the same parts.
/// Parts with multiple explicit conflicting defs before merging will be caught by the merge error above. 
///    - this could be conflicts within identical categories (e.g. A->UserIndex = "1.1" and B->UserIndex = "1.1") or
///    - this could be conflicts between different categories (e.g. A->UserName = "bmf" and B->ShortName = "bmf") 
/// Having numers here allows for a quick search for errors (<0) or incomplete merges (>0)    
enum EvolvixModel__Part_Definition_Status__enu {
        Part_Definition_Status_Explicit_Only_eni            = +2, 
        Part_Definition_Status_Implicit_Only_eni            = +1, 
        Part_Definition_Status_Ready_For_Use_eni            = 0, 
        Part_Definition_Status_Merging_Conflicts_Error_eni  = -1 
};









///////////////////////////////////////////////////
/// EvolvixModel__Link_Action_To_Part_Stoichiometry_Sign    
///
/// This variable is defined while parsing actions. For _Forward actions:
///   everything before the arrow --[]--> is Part_Is_Consumed__eni
///   everything    --[ in the arrow ]--> is Part_Is_Modifying__eni
///   everything after the arrow  --[]--> is Part_Is_Produced__eni
/// For _Reverse actions the association is reversed.
///
/// The _Stoichiometry_Sign allows multiplying with the actual stoichiometry 
/// to get a valid entry for the stoichoimetry matrix. 
///
/// Do not merge sign and stoichiometry, as this would prohibit cases, where
/// Enzymes are required in a stoichiometry of >1. Not that I have an example in mind,
/// but I do not want to categorically exclude that possibility for now.
/// Keeping both entries separate gives the right entry for the stoichiometry matrix,
/// as e.g. 2 enzymes * 0 (stoich sign) -> 0 (i.e. no change when the action happens).
///
/// Searching for Part_Is_Modifying__eni, gives a global list of all modifiers.   
///
enum EvolvixModel__Link_Action_To_Part_Stoichiometry_Sign__enu {
        Part_Is_Consumed__eni            = -1, 
        Part_Is_Modifying__eni           =  0, 
        Part_Is_Produced__eni            = +1
};



//////////////////////////////////////////////////////////////////////////////////////////////
///  - Link_Action_To_Part:
///    EvolvixModel__Link_Action_To_Part__type                          instances stored in   
///    EvolvixModel__Links_Action_To_Part__ContainerMultiIndex_type
///
///  Usage:
///  1. Generate a new (temporary) one for each part met while parsing actions. 
///  2. Substitute the temporary links to implicit part definitions by final links to explicit part definitions.
///  3. Everything is ready for further use in model transformations.
struct EvolvixModel__Link_Action_To_Part__type { ///////////////////////////////////////////// 

    long        Link_Action_To_Part_ID ;     /// internal index ID to guarantee uniqueness
    long        Action_ID ;                  /// internal index ID for quick searching
    long        Part_ID ;                    /// internal index ID for quick searching

    /// Stoichiometry_Sign //////////////
    /// Is this part in this action consumed, produced or modifying? Select
    /// one of 3 options in EvolvixModel__Link_Action_To_Part_Stoichiometry_Sign__enu to indicate.
    int         Stoichiometry_Sign ;       /// Alternative name: Type_of_Link  
    
    /// Stoichiometry_Number
    /// Always positive; indicates how many parts of the given type are involved in this action. 
    /// Is double, as it will ultimately be integrated into rates that are computed as doubles.
    double      Stoichiometry_Number ;     /// Positive count as in chemistry
    
        
                // *** Todo later ***
                // Literature references 
                //     describing the background  of this interaction 
                //     (e.g. why is this part (entity) part of this action?
                //     ?? How can this be referenced in the main action or part def or elsewhere without much complication??
                // 
                // Leftovers to check if needed:
                // Check if the following is needed (PROBABLY NOT, since this identity is stored in the action list ready for conversion in the equation) . 
                //     std::string   Model_part_functional_identity_in_this_action_string__postr; or Model_functional_identity_of_part__postr
                //     std::string   Model_part_function_parameterslist_in_this_action_string__postr; or Model_functional_parameterslist_of_part__postr
                // Elementary Changes 
                //     Should this be stored here in addition to equations in Action? PROBABLY NOT.
                //     the following is probably only valid if the network is flat, i.e. no rules involved. (ODEs and SSAs differ on this!)
                //        std::string Compiled_ODE_DiffEquat_for_this_ElementaryChange_string__postr;  
                //        std::string Compiled_SSA_Propensity_for_this_ElementaryChange_string__postr;  
                //     store function - bind  that computes the ODE needed here based on a sum 
                //     of precompiled functions that are selected based on model input
    

    
    
    // ******************* Methods *******************
    
    StoichiometryMatrixEntry__as__Part_CounterChange_IfActionIsExecuted ( )    {
        /// Needs to compute separately else we can't deal with 2 parts needed in an action! 
        /// the following multiplication gets it right.
        return  static_cast<double>(Stoichiometry_Sign) *  Stoichiometry_Number ;
        
        // if the code above needs to get a double from an enum more directly, then
        // look up this code in boost:
        // http://www.boost.org/doc/libs/1_50_0/libs/type_traits/doc/html/boost_typetraits/examples/to_double.html
                //     template<class T>
                //     inline double to_double(T const& value)
                //     {
                //         typedef typename boost::promote<T>::type promoted;
                //         return boost::numeric::converter<double,promoted>::convert(value);
                //     }
    } // end of StoichiometryMatrixEntry__as__Part_CounterChange_IfActionIsExecuted

    
    
    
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













//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 

//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 
//////////////////////////////////////////////////////////////////////////////// 
// 
////////////// The following definetions set up the MultiIndex containers needed 
//
// Reminder: 
//
// The following structs are needed for storing the elementary data in Boost.MultiIndex structures:
//
/// The following structs are needed for storing the elementary data in Boost.MultiIndex structures:
///
///  - LawDefined:
///    EvolvixModel__LawDefined__type                                   instances stored in   
///    EvolvixModel__LawsDefined__ContainerMultiIndex_type
/// 
///  - Action:
///    EvolvixModel__Action__type                                       instances stored in   
///    EvolvixModel__Actions__ContainerMultiIndex_type
/// 
///  - Part:
///    EvolvixModel__Part__type                                         instances stored in   
///    EvolvixModel__Parts__ContainerMultiIndex_type
/// 
///  - Link_Action_To_Part:
///    EvolvixModel__Link_Action_To_Part__type                          instances stored in   
///    EvolvixModel__Links_Action_To_Part__ContainerMultiIndex_type
/// 
///
/// *** The following are not for now. Todo later, when introducing the keyword "parameter".
///
///  - Parameter:
///    EvolvixModel__Parameter__type                                    instances stored in   
///    EvolvixModel__Parameters__ContainerMultiIndex_type
/// 
///  - Link_Parameter_To_Part:
///    EvolvixModel__Link_Parameter_To_Part__type                       instances stored in   
///    EvolvixModel__Links_Parameter_To_Part__ContainerMultiIndex_type
/// 
///  - Link_Parameter_To_Action:
///    EvolvixModel__Link_Parameter_To_Action__type                     instances stored in   
///    EvolvixModel__Links_Parameter_To_Action__ContainerMultiIndex_type
// 
// The following definetions set up the MultiIndex containers needed 
//





////////////////////////////////  MultiIndex for Laws
//  - LawUsed:
//    EvolvixModel__LawUsedInAction__type                           instances stored in   
//    EvolvixModel__LawsUsedInAction__ContainerMultiIndex_type
//
//  - LawDefined:
//    EvolvixModel__LawDefined__type                                instances stored in   
//    EvolvixModel__LawsDefined__ContainerMultiIndex_type
// 
// 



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
//  - Action:
//    EvolvixModel__Action__type                                    instances stored in   
//    EvolvixModel__Actions__ContainerMultiIndex_type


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
//  - Part:
//    EvolvixModel__Part__type                                      instances stored in   
//    EvolvixModel__Parts__ContainerMultiIndex_type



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
// 
//  - Link_Action_To_Part:
//    EvolvixModel__Link_Action_To_Part__type                       instances stored in   
//    EvolvixModel__Links_Action_To_Part__ContainerMultiIndex_type
// 
//  - Link_ParameterDistribution_To_Part:
//    EvolvixModel__Link_ParameterDistribution_To_Part__type        instances stored in   
//    EvolvixModel__Links_ParameterDistribution_To_Part__ContainerMultiIndex_type
// 
//  - Link_ParameterDistribution_To_Action:
//    EvolvixModel__Link_ParameterDistribution_To_Action__type      instances stored in   
//    EvolvixModel__Links_ParameterDistribution_To_Action__ContainerMultiIndex_type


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
//  - ParameterDistribution:
//    EvolvixModel__ParameterDistribution__type                     instances stored in   
//    EvolvixModel__ParameterDistributions__ContainerMultiIndex_type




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

    EvolvixModel__Laws__ContainerMultiIndex_type                                    Laws        ;
    EvolvixModel__Actions__ContainerMultiIndex_type                                 Actions     ;
    EvolvixModel__Parts__ContainerMultiIndex_type                                   Parts       ;
    EvolvixModel__ParameterDistributions__ContainerMultiIndex_type                  ParameterDistributions  ;
    EvolvixModel__Links_Action_To_Part__ContainerMultiIndex_type                    Links_Action_To_Part    ;
    EvolvixModel__Links_ParameterDistribution_To_Part__ContainerMultiIndex_type     Links_ParameterDistribution_To_Part    ;
    EvolvixModel__Links_ParameterDistribution_To_Action__ContainerMultiIndex_type   Links_ParameterDistribution_To_Action  ;
    
};



// test function that checks out if the internal representation behaves as it should
// to make sure the parser will not introduce errors into the model.
int Evolvix_Model_Parsed_type__Test_Function_global ();   



#endif // DEFINED_Evolvix_Model_Parsed_type_LIGRTSCIEWLSPGLRI940349

