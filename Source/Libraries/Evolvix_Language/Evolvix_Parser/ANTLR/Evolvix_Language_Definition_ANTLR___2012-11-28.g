grammar Evolvix_Language_Definition_ANTLR
;

options 
{
    language = C;
    output = AST;
    ASTLabelType = pANTLR3_BASE_TREE;

    // If generating an AST (output=AST; option) or specifying a tree walker then
    // also add the following line
    // ASTLabelType=pANTLR3_BASE_TREE;
    
}

@lexer::header {
// E-lexer file automatically produced by ANTLRv3
// Copyright Laurence Loewe 2011,2012
}
@parser::header {
// E-parser file automatically produced by ANTLRv3
// Copyright Laurence Loewe 2011,2012
}

@parser::includes {

#include <string.h>




// include special file for declaring functions that lift the content from here to C++
#include "Evolvix_Headers/Evolvix_Language/Evolvix_Parser/Bridge_to_ANTLR/MoveData_From_ANTLR_To_Internal_Representation.h"


#define IdentifierLength_DEFINED 10000
#define ANTLR_text_size_minimum_DEFINED 0  // bytecount of actual string + null-byte  as given by  identifier.text->size



// Module wide visible C string variables for parser that are needed 
// to collect all context info needed for a single call to hand over info to C++


// action
char  Evolvix_Action_Forward_UserIndex___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Action_Forward_UserName___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Action_Forward_Law_Reference_AsSpecifedInAction___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Action_Forward_Law_InputParametersList_AsSpecifedInAction___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Action_Forward_Law_InputParametersList_AsSpecifedInAction_SingleEntry___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Action_Forward_Parts_List_Consumed___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Action_Forward_Parts_List_Modifying___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Action_Forward_Parts_List_Produced___cstring_mod_ptr [IdentifierLength_DEFINED];

// duplicate everything for defining reversible actions, since one evolvix actions can lead to two low level actions
char  Evolvix_Action_Reverse_UserIndex___cstring_mod_ptr [IdentifierLength_DEFINED]; // add ".0"
char  Evolvix_Action_Reverse_UserName___cstring_mod_ptr [IdentifierLength_DEFINED];  // add "_Back"
char  Evolvix_Action_Reverse_Law_Reference_AsSpecifedInAction___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Action_Reverse_Law_InputParametersList_AsSpecifedInAction___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Action_Reverse_Law_InputParametersList_AsSpecifedInAction_SingleEntry___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Action_Reverse_Parts_List_Consumed___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Action_Reverse_Parts_List_Modifying___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Action_Reverse_Parts_List_Produced___cstring_mod_ptr [IdentifierLength_DEFINED];

// help track the status of whether a parts list in an action is consumed, modifying or produced
// -1000 = meaningless, not initiated; -1 = consumed; 0 = modifying; +1 = produced; + 1000 = forward law_parameter without parts.
int   Evolvix_Action_Parts_List_Type_Flag___int_mod  ;  // = -1000 ; 

// to correctly file the links we need the final Action_ID, which we can only get back from the MultiIndex structures.
// negative numbers indicate errors, any positive number is taken to be a valid ActionID
int   Evolvix_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod  ;  // = -1000 ; 



// part
char  Evolvix_Part_UserIndex___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Part_UserName___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Part_Name_Short___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Part_Name_Short_LaTeX___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Part_Name_Speaking___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Part_Name_Speaking_LaTeX___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Part_Name_Graph_LaTeX___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Part_Count_Global_Current___cstring_mod_ptr [IdentifierLength_DEFINED];

// law
char  Evolvix_Law_UserIndex___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Law_UserName___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_LawType_UserIndex___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_LawType_UserName___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Law_OutputType__cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Law_InputParametersList___cstring_mod_ptr [IdentifierLength_DEFINED];
char  Evolvix_Law_MathFormula___cstring_mod_ptr [IdentifierLength_DEFINED];

int   Evolvix_Link_Action_To_Part_Stoichiometry_Sign___int_mod  ;  // = -1000;
char  Evolvix_Link_Action_To_Part_Stoichiometry_Number___cstring_mod_ptr [IdentifierLength_DEFINED];



long Evolvix_Current_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod   ;  // = -11111111; 
long Evolvix_Current_Part_ID_ReturnedFrom_MultiIndexContainter___int_mod     ;  // = -11111111;


//////////// below are leftovers from 2011 that should no longer be needed


				// Context: location and model
				// char Model_part_location_where_this_part_can_be__string___mod_ptr [IdentifierLength_DEFINED];	// hand the current location over for attching to end of list.
				// char Model_part_modelID_defining_this_part__string___mod_ptr [IdentifierLength_DEFINED];	// hand over the current model for attching to end of list.


					// Context: action
					// char  Model_actionID_number___mod_ptr [IdentifierLength_DEFINED];
					// char  Model_actionID_string___mod_ptr [IdentifierLength_DEFINED];
					// char  Model_law_forwardID_string___mod_ptr [IdentifierLength_DEFINED];
					// char  Model_law_forward_equation_customized_string___mod_ptr [IdentifierLength_DEFINED];
					// char  Model_law_forward_function_parameterslist_string___mod_ptr [IdentifierLength_DEFINED];
					// char  Model_law_backwardID_string___mod_ptr [IdentifierLength_DEFINED];
					// char  Model_law_backward_equation_customized_string___mod_ptr [IdentifierLength_DEFINED];
					// char  Model_law_backward_function_parameterslist_string___mod_ptr [IdentifierLength_DEFINED];
					
				
				
				
				// Context: part defined or used on the fly in an action
					// char Model_PartName_CurrentlyUsed____mod_ptr [IdentifierLength_DEFINED];  
					
				// Contex: arc related info
					//char Model_stoichiometry_number____mod_ptr [IdentifierLength_DEFINED]; // stoichiometry (for buildling arcs)
					//char Model_function_string____mod_ptr [IdentifierLength_DEFINED]; // functional identifier in equations of law and parameters associated with this part 
					
				
				// Context: part definition
					//char Model_partID_number___mod_ptr [IdentifierLength_DEFINED];
					//char Model_partID_short_string___mod_ptr [IdentifierLength_DEFINED];
					//char Model_part_SpeakingName___mod_ptr [IdentifierLength_DEFINED];
					//char Model_part_Latex_string___mod_ptr [IdentifierLength_DEFINED];
					
				//char Model_part_initial_condition___mod_ptr [IdentifierLength_DEFINED];
					//char Model_part_initial_count___mod_ptr [IdentifierLength_DEFINED];


					// not sure if needed
				//	long   Internal_ID_part_definition____mod ;        	// call extra function to get this BOOST internal ID
				//	long   Internal_ID_location_definition____mod  ;      	// call extra function to get this BOOST internal ID    
				//	double   Model_part_initial_count____mod ;  

				//	char Compiled_ODE_for_this_part_string___mod_ptr [IdentifierLength_DEFINED]; // TODO move this elsewhere.
				//	char Compiled_ODE_for_this_part_Latex___mod_ptr [IdentifierLength_DEFINED];  // TODO move this elsewhere.


					// Not sure the next two are really needed:
				//	char  Model_action_Context_LocationIDs_list_string___mod_ptr [IdentifierLength_DEFINED];
				//	char  Model_action_Context_ModelIDs_list_string___mod_ptr [IdentifierLength_DEFINED];



					// local test var, remove later
				//	char PartID___mod_ptr [IdentifierLength_DEFINED];





}

model	
	@init {  // these will be activated later
		//strcpy (Model_part_location_where_this_part_can_be__string____mod_ptr , "TODO" );
		//strcpy (Model_part_modelID_defining_this_part__string____mod_ptr , "TODO" );	
	
	 			printf( "Model was here.... \n" );   

	}
	:  'Model' statement+
	;
	

statement
	:	 //action_definition
//	|	part_definition       
	//|	
 	law_definition		 
	
//	|	parameter_definition	// implicit in arcs for now...
//	|	location_definition	// implicitly the same for now ...
//	|	compute_task	// implicitly the same for now ...
	;
	
	



		
law_definition 
	@init {
		// Prepare the infrastructure to remember the important details during parsing. Delete leftovers.
		strcpy (Evolvix_Law_UserIndex___cstring_mod_ptr , "" );
		strcpy (Evolvix_Law_UserName___cstring_mod_ptr , "" );
		strcpy (Evolvix_LawType_UserIndex___cstring_mod_ptr , "" );
		strcpy (Evolvix_LawType_UserName___cstring_mod_ptr , "" );
		strcpy (Evolvix_Law_OutputType__cstring_mod_ptr , "" );
		strcpy (Evolvix_Law_InputParametersList___cstring_mod_ptr , "" );
		strcpy (Evolvix_Law_MathFormula___cstring_mod_ptr , "" );
	}   
	: 'Law' ( keyword_law_ID ) 
		// TODO: Sort this out: Token keywords need to be matched preferentially ( SEPARATOR_LAW_LAWTYPE or'type' keyword_law_type_ID )  
		//http://www.antlr.org/wiki/pages/viewpage.action?pageId=1802308
		//http://www.antlr.org/article/1055467764609/index.html
	SEPARATOR_BLOCK_BEGIN
			'Input'  	SEPARATOR_BLOCK_BEGIN 	law_input_parameters_list  SEPARATOR_BLOCK_END 
			 'Output' 	SEPARATOR_BLOCK_BEGIN  	law_output_type  	   SEPARATOR_BLOCK_END  
			 'Type' 	SEPARATOR_BLOCK_BEGIN 	keyword_law_type_ID        SEPARATOR_BLOCK_END  
			'Computation'   SEPARATOR_BLOCK_BEGIN   law_computation_equations  SEPARATOR_BLOCK_END 
	SEPARATOR_BLOCK_END
	
	{
 			// collect all information first and then call the function that moves it to BOOST in one go
 			int Errors; 
 			Errors = Move__Law__Data_From_ANTLR_To_Boost (
						   Evolvix_Law_UserIndex___cstring_mod_ptr ,  
						   Evolvix_Law_UserName___cstring_mod_ptr ,  
						   Evolvix_LawType_UserIndex___cstring_mod_ptr ,  
						   Evolvix_LawType_UserName___cstring_mod_ptr ,  
						   $law_input_parameters_list.text->chars,   // Evolvix_Law_InputParametersList___cstring_mod_ptr ,  
						   $law_output_type.text->chars,   // Evolvix_Law_OutputType__cstring_mod_ptr ,  
						   $law_computation_equations.text->chars    // Evolvix_Law_MathFormula___cstring_mod_ptr 
			);
 			if (Errors != 0) {  printf( "*** Unspecified Error in law (TODO improve message) " ); 
 		 		// TODO: 
 		 		// printf( "*** Error in transfer to MultiIndex: law "
 		 		//	"\%s consuming \%s under law \%s \n",
 		 		//	$    keyword_law_ID.text->chars,$consumed.text->chars , $   forward_law.text->chars);   
 			}
 			
 			//Debug 
 			printf( "Debug Law ID \%s : Recognized: \n Input: \%s \n Output: \%s \n Type: \%s \n Computation: \%s \n ", $keyword_law_ID.text->chars, $law_input_parameters_list.text->chars, 
 			          $law_output_type.text->chars, $keyword_law_type_ID.text->chars, $law_computation_equations.text->chars);   
 			         

	}
	;
	
	
law_input_parameters_list 	:  
		( '<' identifier_in_equation '>' )*
		;
law_output_type 	:  
		( '<' identifier_in_equation '>' ) 
		;
law_computation_equations 	:  
		( IDENTIFIER_SIMPLE ) 
		;
		

/*		
		
part_definition 
	@init {
		// Prepare the infrastructure to remember the important details during parsing. Delete leftovers.
		strcpy (Evolvix_Part_UserIndex___cstring_mod_ptr , "" );
		strcpy (Evolvix_Part_UserName___cstring_mod_ptr , "" );
		strcpy (Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr , "" );
		strcpy (Evolvix_Part_Name_Short___cstring_mod_ptr , "" );
		strcpy (Evolvix_Part_Name_Short_LaTeX___cstring_mod_ptr , "" );
		strcpy (Evolvix_Part_Name_Speaking___cstring_mod_ptr , "" );
		strcpy (Evolvix_Part_Name_Speaking_LaTeX___cstring_mod_ptr , "" );
		strcpy (Evolvix_Part_Name_Graph_LaTeX___cstring_mod_ptr , "" );
		strcpy (Evolvix_Part_Count_Global_Current___cstring_mod_ptr , "" );
	}   	
	: 'part' ( keyword_part_ID )  
	SEPARATOR_BLOCK_BEGIN
			part_definition_statement_list
	SEPARATOR_BLOCK_END
	
	{
 			// collect all information first and then call the function that moves it to BOOST in one go
 			int Errors; 
 			Errors = Move__Part_Explicit__Data_From_ANTLR_To_Boost (
						   Evolvix_Part_UserIndex___cstring_mod_ptr ,  
						   Evolvix_Part_UserName___cstring_mod_ptr ,  
						   Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr  ,  
						   Evolvix_Part_Name_Short___cstring_mod_ptr  ,  
						   Evolvix_Part_Name_Short_LaTeX___cstring_mod_ptr  ,  
						   Evolvix_Part_Name_Speaking___cstring_mod_ptr  ,  
						   Evolvix_Part_Name_Speaking_LaTeX___cstring_mod_ptr  ,  
						   Evolvix_Part_Name_Graph_LaTeX___cstring_mod_ptr  ,  
						   Evolvix_Part_Count_Global_Current___cstring_mod_ptr  
			);
 			if (Errors != 0) {  printf( "*** Unspecified Error in part (TODO improve message) " ); 

 			}
	}
	;		
	
	
part_definition_statement_list
	: part_definition_statement*
	;

part_definition_statement
	:	
	('short name'  ':' identifier_string) 
	{
		strcpy (Evolvix_Part_Name_Short___cstring_mod_ptr , $identifier_string.text->chars );
	}  |
	('short name LaTeX'  ':' identifier_string) 
	{
		strcpy (Evolvix_Part_Name_Short_LaTeX___cstring_mod_ptr , $identifier_string.text->chars );
	}  |
	('speaking name'  ':' identifier_string) 
	{
		strcpy (Evolvix_Part_Name_Speaking___cstring_mod_ptr , $identifier_string.text->chars );
	}  |
	('speaking name LaTeX'  ':' identifier_string) 
	{
		strcpy (Evolvix_Part_Name_Speaking_LaTeX___cstring_mod_ptr , $identifier_string.text->chars );
	}  |
	('graphics LaTeX'  ':' identifier_string) 
	{
		strcpy (Evolvix_Part_Name_Graph_LaTeX___cstring_mod_ptr , $identifier_string.text->chars );
	}  |
	('count'  ':' identifier_string) 
	{
		strcpy (Evolvix_Part_Count_Global_Current___cstring_mod_ptr , $identifier_string.text->chars );
	}  
	;
	
	 
	
action_definition 
	@init {
		// Prepare the infrastructure to remember the important details during parsing. Delete leftovers.
		strcpy (Evolvix_Action_Forward_UserIndex___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Forward_UserName___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Forward_Law_Reference_AsSpecifedInAction___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Forward_Law_InputParametersList_AsSpecifedInAction___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Forward_Law_InputParametersList_AsSpecifedInAction_SingleEntry___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Forward_Parts_List_Consumed___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Forward_Parts_List_Modifying___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Forward_Parts_List_Produced___cstring_mod_ptr  , "" );
		
		strcpy (Evolvix_Action_Reverse_UserIndex___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Reverse_UserName___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Reverse_Law_Reference_AsSpecifedInAction___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Reverse_Law_InputParametersList_AsSpecifedInAction___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Reverse_Law_InputParametersList_AsSpecifedInAction_SingleEntry___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Reverse_Parts_List_Consumed___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Reverse_Parts_List_Modifying___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Action_Reverse_Parts_List_Produced___cstring_mod_ptr  , "" );

		// help track the status of whether a parts list in an action is consumed, modifying or produced
		// -1000 = meaningless, not initiated; -1 = consumed; 0 = modifying; +1 = produced; + 1000 = forward law_parameter without parts.
		Evolvix_Action_Parts_List_Type_Flag___int_mod = -1000 ; 
		
		// to correctly file the links we need the final Action_ID, which we can only get back from the MultiIndex structures.
		// negative numbers indicate errors, any positive number is taken to be a valid ActionID
	    Evolvix_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod = -1000 ; 
	    
	    
	    
	    // reset the local part name after every single part definition
		strcpy (Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr  , "" );
	    
	    
	}   	
	: // do the most general case later....: reversible action with enzymes (all others are simpler)
	  // reversible actions need tricks as they need to realize from the start that the consumed parts 
	  // could also be the produced parts of the back reaction. This needs more thought to develop...
	  // e.g. set everything to record both but use only one when it comes to the end, based on a status flag.
	
	// do the 2nd most general case non-reversible action with enzymes  
	( 	'action' ( keyword_action_ID )  
	{
 		// to correctly file the links to parts we need the final Action_ID, which we can only get back from the MultiIndex structures.
		// negative numbers indicate errors, any positive number is taken to be a valid ActionID
 			
 			int Errors; 
 			Evolvix_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod
 				 = Move__Action_Register_Basics_Forward__Data_From_ANTLR_To_Boost (
						   Evolvix_Action_Forward_UserIndex___cstring_mod_ptr ,  
						   Evolvix_Action_Forward_UserName___cstring_mod_ptr    
			);
 			if (Errors != 0) {  printf( "*** Unspecified Error in action ID (TODO improve message) " ); 

 			}
	}  
		SEPARATOR_BLOCK_BEGIN
					action_parts_consumed_list  
	 		// '<'('-')+'[' 
	 		('-')+'[' 
	 				action_parts_modifying_list   
	 		('-')+ 'law' 'forward'? 
	 				action_law_placeholder_forward  
	 		// ('-')+ 'law'? ('back'| 'backward' | 'reverse')
	 		// 		action_law_placeholder_backward 
	 		']'('-')+'>' 
	 				action_parts_produced_list 
 		SEPARATOR_BLOCK_END
	)
	{
 			// collect all information first and then call the function that moves it to BOOST in one go
 			int Errors; 
 			Errors = Move__Action_Register_Final_Forward__Data_From_ANTLR_To_Boost (
						   // Evolvix_Action_Forward_UserIndex___cstring_mod_ptr ,  
						   // Evolvix_Action_Forward_UserName___cstring_mod_ptr ,  
						   Evolvix_Action_Forward_Law_Reference_AsSpecifedInAction___cstring_mod_ptr , 
							   //  The following two need to be updated constantly as parameters get discovered. 
							   //			Evolvix_Action_Forward_Law_InputParametersList_AsSpecifedInAction___cstring_mod_ptr ,  
							   //           Evolvix_Action_Forward_Law_InputParametersList_AsSpecifedInAction_SingleEntry___cstring_mod_ptr
						   $action_parts_consumed_list.text->chars ,  // Evolvix_Action_Forward_Parts_List_Consumed___cstring_mod_ptr
						   $action_parts_modifying_list.text->chars ,  // Evolvix_Action_Forward_Parts_List_Modifying___cstring_mod_ptr
						   $action_parts_produced_list.text->chars    // Evolvix_Action_Forward_Parts_List_Produced___cstring_mod_ptr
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
 			if (Errors != 0) {  printf( "*** Unspecified Error in action (TODO improve message) " ); 

 			}
	} // |
	;		
		
		
	
action_parts_consumed_list 
	@init {
		// help track the status of whether a parts list in an action is consumed, modifying or produced
		// -1000 = meaningless, not initiated; -1 = consumed; 0 = modifying; +1 = produced; + 1000 = forward law_parameter without parts.
		Evolvix_Action_Parts_List_Type_Flag___int_mod = -1 ; 
	} :	( action_part_implicit_definition  ( SEPARATOR_PARTS_LIST )? )*
	;			 

action_parts_modifying_list 
	@init {
		// help track the status of whether a parts list in an action is consumed, modifying or produced
		// -1000 = meaningless, not initiated; -1 = consumed; 0 = modifying; +1 = produced; + 1000 = forward law_parameter without parts.
		Evolvix_Action_Parts_List_Type_Flag___int_mod = 0 ; 
	} :	( action_part_implicit_definition  ( SEPARATOR_PARTS_LIST )? )*
	;

action_parts_produced_list 
	@init {
		// help track the status of whether a parts list in an action is consumed, modifying or produced
		// -1000 = meaningless, not initiated; -1 = consumed; 0 = modifying; +1 = produced; + 1000 = forward law_parameter without parts.
		Evolvix_Action_Parts_List_Type_Flag___int_mod = +1 ; 
	} :	( action_part_implicit_definition  ( SEPARATOR_PARTS_LIST )? )*
	;
	
action_part_implicit_definition
	@init {
		// Reset everything associated with an implicit part definition in an action:
		strcpy (Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr  , "" );
		strcpy (Evolvix_Link_Action_To_Part_Stoichiometry_Number___cstring_mod_ptr  , "" );
		// Evolvix_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod was set upstream
	
		// TODO check: following may not be needed.
		Evolvix_Link_Action_To_Part_Stoichiometry_Sign___int_mod = -1000;
		strcpy (Evolvix_Action_Forward_Law_InputParametersList_AsSpecifedInAction_SingleEntry___cstring_mod_ptr  , "" );  

	} 
	:	( action_part_stoichiometry )? part_name_used_in_action  ( action_part_parameters_list )?
	{
		// part name needs to be stored in case needed in parameters list.
		strcpy ( Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr  , 
		 		$part_name_used_in_action.text->chars );
		   
	
		// TODO there may be more that differs between the various lists. If not, clean up the ifs. 
		// decide on treatment based on type of part as recorded in Evolvix_Action_Parts_List_Type_Flag___int_mod
		// values: -1000 = meaningless, not initiated; -1 = consumed; 0 = modifying; +1 = produced; + 1000 = forward law_parameter without parts.
		if ( Evolvix_Action_Parts_List_Type_Flag___int_mod == -1 ) { // consumed part
			 Evolvix_Link_Action_To_Part_Stoichiometry_Sign___int_mod = Evolvix_Action_Parts_List_Type_Flag___int_mod ;
		}
		
		if ( Evolvix_Action_Parts_List_Type_Flag___int_mod == 0 ) { // modifying part
			 Evolvix_Link_Action_To_Part_Stoichiometry_Sign___int_mod = Evolvix_Action_Parts_List_Type_Flag___int_mod ;
		}
		
		if ( Evolvix_Action_Parts_List_Type_Flag___int_mod == +1 ) { // produced part
			 Evolvix_Link_Action_To_Part_Stoichiometry_Sign___int_mod = Evolvix_Action_Parts_List_Type_Flag___int_mod ;
		}
		
		// construct link, register part and add everything needed to the action.
		Move__Action_Forward__Register_Part_Name_Implicit_AsSpecifedInAction_And_Link__Data_From_ANTLR_To_Boost (
				Evolvix_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod, 
			 	Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr     ,
			 	Evolvix_Link_Action_To_Part_Stoichiometry_Number___cstring_mod_ptr    ,
			 	Evolvix_Link_Action_To_Part_Stoichiometry_Sign___int_mod
		);
		
		

	}
	;	
	
	
	
	
action_law_placeholder_forward 
	:	action_pure_parameters_list
	;

	

	
XXXXXXXXXX_above_is_OK 
	:	('XXXXXXXXX_above_is_OK' ) { };
	



// do reversible actions later.
//action_law_placeholder_backward 
//	:	('XXXXXXXjXXX_above_is_OK' ) 
//	{ 
//	
//	};
						  
	 		 
*/	 		 
	 		 
	 		 
	 		 
	 		 
//////////////////////////////////// below are the TODOs from 2012-07 : old code from 2011-04 marked for deletion, but should be checked with a bit more time. ////////////////////////////////


/*

action_definition 	
@init {

// Prepare the infrastructure to remember the action context while parsing the rest
strcpy (Model_actionID_number___mod_ptr , "" );
strcpy (Model_actionID_string___mod_ptr , "" );
strcpy (Model_law_forwardID_string___mod_ptr , "" );
strcpy (Model_law_forward_equation_customized_string___mod_ptr , "" );
strcpy (Model_law_forward_function_parameterslist_string___mod_ptr , "" );
strcpy (Model_law_backwardID_string___mod_ptr , "" );
strcpy (Model_law_backward_equation_customized_string___mod_ptr , "" );
strcpy (Model_law_backward_function_parameterslist_string___mod_ptr , "" );
 
}
	// reversible action with enzymes
	: 'action'  action_ID '{' 
 		consumed=list_of_parts_of_action   ===== action_list_of_parts_consumed
 		'<'('-')+'[' 
 		modifying=list_of_parts_of_action  
 		('-')+ 'law' 'forward'? forward_law=law_placeholder_forward ('-')+ 'law'? 'backward' backward_law=law_placeholder_backward   
 		']'('-')+'>' 
 		produced=list_of_parts_of_action  
 		'}'
 		{   
 			// collect all information first and then call the function that moves it to BOOST in one go
 			int Errors_loint; 
 			Errors_loint = StoreInternally_Action_int (
			   Model_actionID_number___mod_ptr , // $action_ID.text->chars ,     // Model_actionID_number_rpcha,
			   Model_actionID_string___mod_ptr , // ""   , // Model_actionID_string_rpcha, 
			   Model_law_forwardID_string___mod_ptr , // $forward.text->chars   , //  Model_law_forwardID_string_rpcha, 
			   Model_law_forward_equation_customized_string___mod_ptr, // ""   , //  Model_law_forward_equation_customized_string_rpcha, 
			   Model_law_forward_function_parameterslist_string___mod_ptr , // ""   , //  Model_law_forward_function_parameterslist_string_rpcha, 
			   Model_law_backwardID_string___mod_ptr , // $backward.text->chars   , //  Model_law_backwardID_string_rpcha, 
			   Model_law_backward_equation_customized_string___mod_ptr , // ""   , //  Model_law_backward_equation_customized_string_rpcha, 
			   Model_law_backward_function_parameterslist_string___mod_ptr , // ""   , //  Model_law_backward_function_parameterslist_string_rpcha, 
			   Model_action_Context_LocationIDs_list_string___mod_ptr  , // "TODO"   , //  Model_action_Context_LocationIDs_list_string_rpcha, 
			   Model_action_Context_ModelIDs_list_string___mod_ptr   //  "TODO"     //  Model_action_Context_ModelIDs_list_string_rpcha 
			);
 			if (Errors_loint != 0) {
 		 		printf( "*** Error in transfer to MultiIndex: reversible action "
 		 			"\%s consuming \%s under law \%s \n",
 		 			$action_ID.text->chars,$consumed.text->chars , $forward_law.text->chars);   
 			}
 		}  
 		
 	// non-reversible action with enzymes
	| 'action'  action_ID '{' 
		consumed=list_of_parts_of_action  
		'-'+'[' 
		modifying=list_of_parts_of_action  
		('-')+ 'law' forward_law=law_placeholder_forward 
		']'('-')+'>' 
		produced=list_of_parts_of_action  
		'}'
		{   
 			// collect all information first and then call the function that moves it to BOOST in one go
 			int Errors_loint; 
 			Errors_loint = StoreInternally_Action_int (
			   Model_actionID_number___mod_ptr , // $action_ID.text->chars ,     // Model_actionID_number_rpcha,
			   Model_actionID_string___mod_ptr , // ""   , // Model_actionID_string_rpcha, 
			   Model_law_forwardID_string___mod_ptr , // $forward.text->chars   , //  Model_law_forwardID_string_rpcha, 
			   Model_law_forward_equation_customized_string___mod_ptr, // ""   , //  Model_law_forward_equation_customized_string_rpcha, 
			   Model_law_forward_function_parameterslist_string___mod_ptr , // ""   , //  Model_law_forward_function_parameterslist_string_rpcha, 
			   Model_law_backwardID_string___mod_ptr , // $backward.text->chars   , //  Model_law_backwardID_string_rpcha, 
			   Model_law_backward_equation_customized_string___mod_ptr , // ""   , //  Model_law_backward_equation_customized_string_rpcha, 
			   Model_law_backward_function_parameterslist_string___mod_ptr , // ""   , //  Model_law_backward_function_parameterslist_string_rpcha, 
			   Model_action_Context_LocationIDs_list_string___mod_ptr  , // "TODO"   , //  Model_action_Context_LocationIDs_list_string_rpcha, 
			   Model_action_Context_ModelIDs_list_string___mod_ptr   //  "TODO"     //  Model_action_Context_ModelIDs_list_string_rpcha 
			);
 			if (Errors_loint != 0) {
 		 		printf( "*** Error in transfer to MultiIndex: any law action "
 		 			"\%s consuming \%s under law \%s \n",
 		 			$action_ID.text->chars,$consumed.text->chars, $forward_law.text->chars);   
 			}
		}

	// non-reversible action without enzymes
	| 'action'  action_ID '{' 
		consumed=list_of_parts_of_action  
		'-'+'[' 'law' forward_law=law_placeholder_forward ']'('-')+'>' 
		produced=list_of_parts_of_action  
		'}'
	    	{   
 			// collect all information first and then call the function that moves it to BOOST in one go
 			int Errors_loint; 
 			Errors_loint = StoreInternally_Action_int (
			   Model_actionID_number___mod_ptr , // $action_ID.text->chars ,     // Model_actionID_number_rpcha,
			   Model_actionID_string___mod_ptr , // ""   , // Model_actionID_string_rpcha, 
			   Model_law_forwardID_string___mod_ptr , // $forward.text->chars   , //  Model_law_forwardID_string_rpcha, 
			   Model_law_forward_equation_customized_string___mod_ptr, // ""   , //  Model_law_forward_equation_customized_string_rpcha, 
			   Model_law_forward_function_parameterslist_string___mod_ptr , // ""   , //  Model_law_forward_function_parameterslist_string_rpcha, 
			   Model_law_backwardID_string___mod_ptr , // $backward.text->chars   , //  Model_law_backwardID_string_rpcha, 
			   Model_law_backward_equation_customized_string___mod_ptr , // ""   , //  Model_law_backward_equation_customized_string_rpcha, 
			   Model_law_backward_function_parameterslist_string___mod_ptr , // ""   , //  Model_law_backward_function_parameterslist_string_rpcha, 
			   Model_action_Context_LocationIDs_list_string___mod_ptr  , // "TODO"   , //  Model_action_Context_LocationIDs_list_string_rpcha, 
			   Model_action_Context_ModelIDs_list_string___mod_ptr   //  "TODO"     //  Model_action_Context_ModelIDs_list_string_rpcha 
			);
 			if (Errors_loint != 0) {
 		 		printf( "*** Error in transfer to MultiIndex: any law no enzyme action "
 		 			"\%s consuming \%s under law \%s \n",
 		 			$action_ID.text->chars,$consumed.text->chars, $forward_law.text->chars);   
 			}
	    	}


	// non-reversible mass action of any rate without enzymes
	// TODO: don't allow functions in the parts!
	//       add reversible function and add enzymes
	| 'action'  action_ID '{' 
		consumed=list_of_parts_of_action  
		'-'+'[' forward_law=parameter_definition_local ']'('-')+'>' 
		produced=list_of_parts_of_action  
		'}'
	    	{   
 			// collect all information first and then call the function that moves it to BOOST in one go
 			int Errors_loint; 
 			Errors_loint = StoreInternally_Action_int (
			   Model_actionID_number___mod_ptr , // $action_ID.text->chars ,     // Model_actionID_number_rpcha,
			   Model_actionID_string___mod_ptr , // ""   , // Model_actionID_string_rpcha, 
			   "MassAction"   , //Model_law_forwardID_string___mod_ptr , // $forward.text->chars   , //  Model_law_forwardID_string_rpcha, 
			   Model_law_forward_equation_customized_string___mod_ptr, // ""   , //  Model_law_forward_equation_customized_string_rpcha, 
			   $parameter_definition_local.text->chars , // Model_law_forward_function_parameterslist_string___mod_ptr , // ""   , //  Model_law_forward_function_parameterslist_string_rpcha, 
			   Model_law_backwardID_string___mod_ptr , // $backward.text->chars   , //  Model_law_backwardID_string_rpcha, 
			   Model_law_backward_equation_customized_string___mod_ptr , // ""   , //  Model_law_backward_equation_customized_string_rpcha, 
			   Model_law_backward_function_parameterslist_string___mod_ptr , // ""   , //  Model_law_backward_function_parameterslist_string_rpcha, 
			   Model_action_Context_LocationIDs_list_string___mod_ptr  , // "TODO"   , //  Model_action_Context_LocationIDs_list_string_rpcha, 
			   Model_action_Context_ModelIDs_list_string___mod_ptr   //  "TODO"     //  Model_action_Context_ModelIDs_list_string_rpcha 
			);
 			if (Errors_loint != 0) {
 		 		printf( "*** Error in transfer to MultiIndex: MA action "
 		 			"\%s consuming \%s under law \%s \n",
 		 			$action_ID.text->chars,$consumed.text->chars, $forward_law.text->chars);   
 			}
	    	}

	// non-reversible mass action with standard rate 1 without enzymes
	// TODO: don't allow functions in the parts!
	//       add reversible function and add enzymes
	| 'action'  action_ID '{' 
		consumed=list_of_parts_of_action  
		('-')+'>' 
		produced=list_of_parts_of_action  
		'}'
	    	{   
 			// collect all information first and then call the function that moves it to BOOST in one go
 			int Errors_loint; 
 			Errors_loint = StoreInternally_Action_int (
			   Model_actionID_number___mod_ptr , // $action_ID.text->chars ,     // Model_actionID_number_rpcha,
			   Model_actionID_string___mod_ptr , // ""   , // Model_actionID_string_rpcha, 
			   "MassAction"   , //Model_law_forwardID_string___mod_ptr , // $forward.text->chars   , //  Model_law_forwardID_string_rpcha, 
			   Model_law_forward_equation_customized_string___mod_ptr, // ""   , //  Model_law_forward_equation_customized_string_rpcha, 
			   "rate=1" , // Model_law_forward_function_parameterslist_string___mod_ptr , // ""   , //  Model_law_forward_function_parameterslist_string_rpcha, 
			   Model_law_backwardID_string___mod_ptr , // $backward.text->chars   , //  Model_law_backwardID_string_rpcha, 
			   Model_law_backward_equation_customized_string___mod_ptr , // ""   , //  Model_law_backward_equation_customized_string_rpcha, 
			   Model_law_backward_function_parameterslist_string___mod_ptr , // ""   , //  Model_law_backward_function_parameterslist_string_rpcha, 
			   Model_action_Context_LocationIDs_list_string___mod_ptr  , // "TODO"   , //  Model_action_Context_LocationIDs_list_string_rpcha, 
			   Model_action_Context_ModelIDs_list_string___mod_ptr   //  "TODO"     //  Model_action_Context_ModelIDs_list_string_rpcha 
			);
 			if (Errors_loint != 0) {
 		 		printf( "*** Error in transfer to MultiIndex: MA std action "
 		 			"\%s consuming \%s under law \%s \n",
 		 			$action_ID.text->chars,$consumed.text->chars );   
 			}
	    	}
;


list_of_parts_of_action  
	: ( part_of_action  list_separator	)+  part_of_action 
	| part_of_action 
	
	;
	// the following leads to recursion problems:    ( part_of_act '+'	) list_of_parts_of_act    |  part_of_act


part_of_action 

@init {

// Prepare the infrastructure to remember the part context while parsing the rest
//	strcpy (Model_partID_number___mod_ptr , "" );
//	strcpy (Model_partID_short_string___mod_ptr , "" );
//	strcpy (Model_part_SpeakingName___mod_ptr , "" );
//	strcpy (Model_part_Latex_string___mod_ptr , "" );
//	strcpy (Model_part_initial_condition___mod_ptr , "" );
//	strcpy (Compiled_ODE_for_this_part_string___mod_ptr , "" );
//	strcpy (Compiled_ODE_for_this_part_Latex___mod_ptr , "" );

strcpy (Model_PartName_CurrentlyUsed____mod_ptr , "" );

strcpy (Model_stoichiometry_number____mod_ptr , "" );
strcpy (Model_function_string____mod_ptr , "" );

Internal_ID_part_definition____mod = -11111111      ;  // call extra function to get this BOOST internal ID
Internal_ID_location_definition____mod= -11111111    ;   // call extra function to get this BOOST internal ID    
Model_part_initial_count____mod = -11111111    ;

 
 
// do not overwrite the following the following strings that are set by the context
	// Model_actionID_number___mod_ptr
	// Model_actionID_string___mod_ptr
	// Model_location_where_this_part_can_be__string__rpcha 
	// Model_modelID_defining_this_part__string__rpcha 
}


	: stoichiometry part_identifier function
	
	{
		strcpy (Model_PartName_CurrentlyUsed____mod_ptr , $part_identifier.text->chars );
		 
		strcpy (Model_stoichiometry_number____mod_ptr , $stoichiometry.text->chars );
		strcpy (Model_function_string____mod_ptr , $function.text->chars );


		int  ErrorsDuringTransferToBoost_loint = StoreInternally_Arc_PartInActionDefinedOnTheFly__int  (
	                                                            
		        Model_PartName_CurrentlyUsed____mod_ptr, // char * Model_PartName_CurrentlyUsed__rpcha,  // c++ code will work out which of the many synonymous identifiers this is
		                                           
		        Model_actionID_number___mod_ptr, // char * Model_actionID_number_rpcha,  // define the current action (for buildling arcs)
		        Model_actionID_string___mod_ptr, // char * Model_actionID_string_rpcha,  // define the current action (for buildling arcs)
		                                              
		        Model_stoichiometry_number____mod_ptr, // char * Model_stoichiometry_number_rpcha,// stoichiometry (for buildling arcs)
		        Model_function_string____mod_ptr, // char * Model_function_string_rpcha,     // functional identifier in equations of law and parameters associated with this part (for buildling arcs)
		        0.0 , // double  Model_ArcType_vodbl  ,     // type of this arc (for buildling arcs)
			                //    enum ArcType_enu  {
			                //        Part_is_consumed_ArcType_eni = -1,
			                //        Part_is_modulating_ArcType_eni = 0,
			                //        Part_is_produced_ArcType_eni = 1,
			                //    }   ;
		                                                               
		        Model_part_location_where_this_part_can_be__string____mod_ptr, // char * Model_location_where_this_part_can_be__string__rpcha,    // hand the current location over for attching to end of list.
		        Model_part_modelID_defining_this_part__string____mod_ptr  // char * Model_modelID_defining_this_part__string__rpcha          // hand over the current model for attching to end of list.                                                          
		                                                            
		);

	 	if ($part_identifier.text->size < IdentifierLength_DEFINED ) {
			strcpy (Model_partID_short_string___mod_ptr , $part_identifier.text->chars );
			printf("-- New part_ID = \%s\n", Model_partID_short_string___mod_ptr );
		} else {
			printf("*** New part_ID is >= IdentifierLength_DEFINED \n" );
		}
		
		
	
	
	}

	| stoichiometry part_identifier 
		{ 	
		
		
	 	strcpy (Model_PartName_CurrentlyUsed____mod_ptr , $part_identifier.text->chars );
		 
		strcpy (Model_stoichiometry_number____mod_ptr , $stoichiometry.text->chars );
		strcpy (Model_function_string____mod_ptr , "" );


		int  ErrorsDuringTransferToBoost_loint = StoreInternally_Arc_PartInActionDefinedOnTheFly__int  (
	                                                            
		        Model_PartName_CurrentlyUsed____mod_ptr, // char * Model_PartName_CurrentlyUsed__rpcha,  // c++ code will work out which of the many synonymous identifiers this is
		                                           
		        Model_actionID_number___mod_ptr, // char * Model_actionID_number_rpcha,  // define the current action (for buildling arcs)
		        Model_actionID_string___mod_ptr, // char * Model_actionID_string_rpcha,  // define the current action (for buildling arcs)
		                                              
		        Model_stoichiometry_number____mod_ptr, // char * Model_stoichiometry_number_rpcha,// stoichiometry (for buildling arcs)
		        Model_function_string____mod_ptr, // char * Model_function_string_rpcha,     // functional identifier in equations of law and parameters associated with this part (for buildling arcs)
		        0.0 , // double  Model_ArcType_vodbl  ,     // type of this arc (for buildling arcs)
			                //    enum ArcType_enu  {
			                //        Part_is_consumed_ArcType_eni = -1,
			                //        Part_is_modulating_ArcType_eni = 0,
			                //        Part_is_produced_ArcType_eni = 1,
			                //    }   ;
		                                                               
		        Model_part_location_where_this_part_can_be__string____mod_ptr, // char * Model_location_where_this_part_can_be__string__rpcha,    // hand the current location over for attching to end of list.
		        Model_part_modelID_defining_this_part__string____mod_ptr  // char * Model_modelID_defining_this_part__string__rpcha          // hand over the current model for attching to end of list.                                                          
		                                                            
		);

		
		
		
		if ($part_identifier.text->size < IdentifierLength_DEFINED ) {
			strcpy (Model_partID_short_string___mod_ptr , $part_identifier.text->chars );
			printf("-- New part_ID = \%s\n", Model_partID_short_string___mod_ptr );
		} else {
			printf("*** New part_ID is >= IdentifierLength_DEFINED \n" );
		}
	}
 
	| part_identifier function
		{ 	
		
		
	 	strcpy (Model_PartName_CurrentlyUsed____mod_ptr , $part_identifier.text->chars );
		 
		strcpy (Model_stoichiometry_number____mod_ptr , "" );
		strcpy (Model_function_string____mod_ptr , $function.text->chars );


		int  ErrorsDuringTransferToBoost_loint = StoreInternally_Arc_PartInActionDefinedOnTheFly__int  (
	                                                            
		        Model_PartName_CurrentlyUsed____mod_ptr, // char * Model_PartName_CurrentlyUsed__rpcha,  // c++ code will work out which of the many synonymous identifiers this is
		                                           
		        Model_actionID_number___mod_ptr, // char * Model_actionID_number_rpcha,  // define the current action (for buildling arcs)
		        Model_actionID_string___mod_ptr, // char * Model_actionID_string_rpcha,  // define the current action (for buildling arcs)
		                                              
		        Model_stoichiometry_number____mod_ptr, // char * Model_stoichiometry_number_rpcha,// stoichiometry (for buildling arcs)
		        Model_function_string____mod_ptr, // char * Model_function_string_rpcha,     // functional identifier in equations of law and parameters associated with this part (for buildling arcs)
		        0.0 , // double  Model_ArcType_vodbl  ,     // type of this arc (for buildling arcs)
			                //    enum ArcType_enu  {
			                //        Part_is_consumed_ArcType_eni = -1,
			                //        Part_is_modulating_ArcType_eni = 0,
			                //        Part_is_produced_ArcType_eni = 1,
			                //    }   ;
		                                                               
		        Model_part_location_where_this_part_can_be__string____mod_ptr, // char * Model_location_where_this_part_can_be__string__rpcha,    // hand the current location over for attching to end of list.
		        Model_part_modelID_defining_this_part__string____mod_ptr  // char * Model_modelID_defining_this_part__string__rpcha          // hand over the current model for attching to end of list.                                                          
		                                                            
		);

				
		
		if ($part_identifier.text->size < IdentifierLength_DEFINED ) {
			strcpy (Model_partID_short_string___mod_ptr , $part_identifier.text->chars );
			printf("-- New part_ID = \%s\n", Model_partID_short_string___mod_ptr );
		} else {
			printf("*** New part_ID is >= IdentifierLength_DEFINED \n" );
		}
	} 

	| part_identifier  
		{ 	
		
		
		strcpy (Model_PartName_CurrentlyUsed____mod_ptr , $part_identifier.text->chars );
		 
		strcpy (Model_stoichiometry_number____mod_ptr , "" );
		strcpy (Model_function_string____mod_ptr , "" );


		int  ErrorsDuringTransferToBoost_loint = StoreInternally_Arc_PartInActionDefinedOnTheFly__int  (
	                                                            
		        Model_PartName_CurrentlyUsed____mod_ptr, // char * Model_PartName_CurrentlyUsed__rpcha,  // c++ code will work out which of the many synonymous identifiers this is
		                                           
		        Model_actionID_number___mod_ptr, // char * Model_actionID_number_rpcha,  // define the current action (for buildling arcs)
		        Model_actionID_string___mod_ptr, // char * Model_actionID_string_rpcha,  // define the current action (for buildling arcs)
		                                              
		        Model_stoichiometry_number____mod_ptr, // char * Model_stoichiometry_number_rpcha,// stoichiometry (for buildling arcs)
		        Model_function_string____mod_ptr, // char * Model_function_string_rpcha,     // functional identifier in equations of law and parameters associated with this part (for buildling arcs)
		        0.0 , // double  Model_ArcType_vodbl  ,     // type of this arc (for buildling arcs)
			                //    enum ArcType_enu  {
			                //        Part_is_consumed_ArcType_eni = -1,
			                //        Part_is_modulating_ArcType_eni = 0,
			                //        Part_is_produced_ArcType_eni = 1,
			                //    }   ;
		                                                               
		        Model_part_location_where_this_part_can_be__string____mod_ptr, // char * Model_location_where_this_part_can_be__string__rpcha,    // hand the current location over for attching to end of list.
		        Model_part_modelID_defining_this_part__string____mod_ptr  // char * Model_modelID_defining_this_part__string__rpcha          // hand over the current model for attching to end of list.                                                          
		                                                            
		);

		
		
		if ($part_identifier.text->size < IdentifierLength_DEFINED ) {
			strcpy (Model_partID_short_string___mod_ptr , $part_identifier.text->chars );
			printf("-- New part_ID = \%s\n", Model_partID_short_string___mod_ptr );
		} else {
			printf("*** New part_ID is >= IdentifierLength_DEFINED \n" );
		}
	}

//	| stoichiometry part_definition
//	| part_definition
	;

	
part_identifier
	:	identifier_in_equation	
	;
	


law_placeholder_backward
	: law_name_and_parameters_backward   	// points to law defined elsewhere
	// | law_inline_definition		// defines law on the spot without need for going elsewhere
	;
law_placeholder_forward
	: law_name_and_parameters_forward   	// points to law defined elsewhere
	// | law_inline_definition		// defines law on the spot without need for going elsewhere
	;
	
/*  law_inline_definition 
	:	law_name_and_parameters   //TODO replace this by proper inline definition
		// later also allow on the spot law definitions made from the <var_placeholders>
	;
*/

/*

law_name_and_parameters_forward:
	identifier_in_equation parameter_definition_local_list_law_associated_forward?
	{   
		if ( ($identifier_in_equation.text->size < IdentifierLength_DEFINED ) && 
		     ($identifier_in_equation.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Model_law_forwardID_string___mod_ptr , $identifier_in_equation.text->chars );
		} else {// TODO print a more comprehensive error message highlighting action/rule/etc where the problem occurred
			printf("*** Error: Identifier length ( \%i ) out of range ( \%i  , \%i )! \n", 
				$identifier_in_equation.text->size , ANTLR_text_size_minimum_DEFINED , IdentifierLength_DEFINED );
		}	
 	}  
 	;
parameter_definition_local_list_law_associated_forward
	:	( list_separator parameter_definition_local )+
	{
		if ( ($parameter_definition_local_list_law_associated_forward.text->size < IdentifierLength_DEFINED ) && 
		     ($parameter_definition_local_list_law_associated_forward.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Model_law_forward_function_parameterslist_string___mod_ptr , $parameter_definition_local_list_law_associated_forward.text->chars );
		} else {// TODO print a more comprehensive error message highlighting action/rule/etc where the problem occurred
			printf("*** Error: Identifier length ( \%i ) out of range ( \%i  , \%i )! \n", 
				$parameter_definition_local_list_law_associated_forward.text->size , ANTLR_text_size_minimum_DEFINED , IdentifierLength_DEFINED );
		}	

	}
	;
	
law_name_and_parameters_backward:
	identifier_in_equation parameter_definition_local_list_law_associated_backward?
	{   
		if ( ($identifier_in_equation.text->size < IdentifierLength_DEFINED ) && 
		     ($identifier_in_equation.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Model_law_backwardID_string___mod_ptr , $identifier_in_equation.text->chars );
		} else {// TODO print a more comprehensive error message highlighting action/rule/etc where the problem occurred
			printf("*** Error: Identifier length ( \%i ) out of range ( \%i  , \%i )! \n", 
				$identifier_in_equation.text->size , ANTLR_text_size_minimum_DEFINED , IdentifierLength_DEFINED );
		}	
 	}  
 	;
parameter_definition_local_list_law_associated_backward
	:	( list_separator parameter_definition_local )+
	{
		if ( ($parameter_definition_local_list_law_associated_backward.text->size < IdentifierLength_DEFINED ) && 
		     ($parameter_definition_local_list_law_associated_backward.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Model_law_backward_function_parameterslist_string___mod_ptr , $parameter_definition_local_list_law_associated_backward.text->chars );
		} else {// TODO print a more comprehensive error message highlighting action/rule/etc where the problem occurred
			printf("*** Error: Identifier length ( \%i ) out of range ( \%i  , \%i )! \n", 
				$parameter_definition_local_list_law_associated_backward.text->size , ANTLR_text_size_minimum_DEFINED , IdentifierLength_DEFINED );
		}	

	}
	;	
	
	
	
*/

//////////////////////////////////// above are the TODOs from 2012-07 ////////////////////////////////






























//////////////////////////////////// below were the TODOs from 2011-04 ////////////////////////////////

// TODO work through the parts definition to incorporate SBGN complexes + BNG rules + sequ-struct-funct...
// TODO define a nice frame for importing of subdefinitions + submaps for more detailed modelling if needed...
// TODO define evolution + life history + ecology operators...
// TODO define michaelis menten + mass action + hill kinetics ... operators...

// TODO define equations to recognze michaelis menten etc...


/*  TODO: work throught the following to see that it is all covered in the other defs...	
	
	unit 	:	'[' 
			identifier_in_equation | 
			MULTIPLY | 
			DIVIDE | 
			ADD | 
			SUBTRACT  
		 ']'
	;









arc
	:	'Arc' arc_id '{'   // integer running number with type prefix generated by visual SBGN editor
			
			// Labels + comments are not needed in SBGN  
			
			
			'ManualEquationArcID' 		'=' 	manual_equation_arc_id   ';' 
				// Introduced to facilitate naming in equations
				// ManualEquationArcID are a convenient way of writing down equations:
				// Instead of referring to the number of entity molecules by <EntityID>, which
				// could become very long and ugly, it is better to refer to the entity by
				// giving ManualEquationArcID of the connecting arc. 
				// ==> sole requirements: these labes must be unique among all arcs connected
				// to one reaction (and among all other such labels connected to its entity).
						 
			'ArcType' 				'=' 	arc_type_id   ';'  

			'Entity' 				'=' 	entity_id   ';'  

			'Process'	  			'=' 	process_node_id   ';'  

			'Stoichiometry'	  		'=' 	stoichiometry   ';'  
				// Stoichiometry has a clear SBGN meaning for consumption + production arcs.
				// For all other arcs: it counts how many modifiers are needed for the process.
				// default value = 1 (should be adopted if consequences of >1 are unclear)
			

			{ 	
				// Java code to process the results of the parsing 

			   
				// set strCurrentArcID here to have it accessible for 
				// registering the quantitative properties as well
				strCurrentArcID =  $arc_id.text   ;   // ArcID as generated by visual SBGN editor
				strCurrentManualEquationArcID =  $manual_equation_arc_id.text   ;  

				int intStoichiometry = Integer.parseInt ($stoichiometry.text ) ;				
			
				map_strArcID_strManualID_forEquation.put(  strCurrentArcID ,
					         $manual_equation_arc_id.text );   
				map_strArcID_intStochiometry.put(  strCurrentArcID ,
					         intStoichiometry );  
					          
				map_strArcID_strEntityID.put(  strCurrentArcID ,
					         $entity_id.text );   
				map_strArcID_strProcessID.put(  strCurrentArcID ,
					         $process_node_id.text );   
				map_strArcID_strArcTypeID.put(  strCurrentArcID ,
					         $arc_type_id.text );   
	
				
				// the following cascade is currently unnecessary, since 
				// each arc_id is assumed to be generated by the visual SBGN editor
				// with the following two letter abbreviations.
				//     String strArcTypeID_Long = $arc_type_id.text ;
				//     String strArcTypeID_Short = "" ;
				//     if ( (strArcTypeID_Long).equals("Consumption") ) {
				//     	strArcTypeID_Short = "cn" ;          }
				//     if ( (strArcTypeID_Long ).equals( "Production") ) {
				//     	strArcTypeID_Short = "pr" ;          }
				//     if ( (strArcTypeID_Long ).equals( "LeftHandSide") ) {
				//     	strArcTypeID_Short = "lh" ;          }
				//     if ( (strArcTypeID_Long ).equals( "RightHandSide") ) {
				//     	strArcTypeID_Short = "rh" ;          }
				//     if ( (strArcTypeID_Long ).equals( "Modulation") ) {
				//     	strArcTypeID_Short = "mo" ;          }
				//     if ( (strArcTypeID_Long ).equals( "Stimulation") ) {
				//     	strArcTypeID_Short = "st" ;          }
				//     if ( (strArcTypeID_Long ).equals( "Catalysis") ) {
				//     	strArcTypeID_Short = "ct" ;          }
				//     if ( (strArcTypeID_Long ).equals( "Inhibition") ) {
				//     	strArcTypeID_Short = "ih" ;          }
				//     if ( (strArcTypeID_Long ).equals( "Trigger") ) {
				//     	strArcTypeID_Short = "tr" ;          }
				


				// generate strCurrentArcID_BioPEPA here to have it accessible for 
				// registering all quantitative properties 
				
				intArcID = intArcID + 1 ;
		
	        	///// start local print environment
		        StringBuffer strBufArcID_BioPEPA = new StringBuffer ("");
 				// strBufArcID_BioPEPA.append ( strArcTypeID_Short  +  intArcID + 
 				//                                "arc_" + strCurrentArcID );
 				// for the moment use the simplest approach, which is to assume that  
				// visual SBGN editor generates the  correct ArcIDs.
 				strBufArcID_BioPEPA.append ( strCurrentArcID );

				strCurrentArcID_BioPEPA = strBufArcID_BioPEPA.toString();
	        	///// end local print environment

		}
			



		// Quantitative information 
			'QuantitativeProperties' 	'=' 	'{' ( arc_property  )* '}' ';'  
			 // These properties describe parameters of a reaction that 
			 // are related to the entity that is connected via this arc.
			 // For example
			 //   - Km = 0.01 and vm = 100 could be used to parameterise a 
			 //     MichaelisMenten reaction
			 //     Access in equations:  <par: ArcID.Km> * <par: ArcID.vm> ...
						
						
						
											
							// Graphics
							//	'GraphicsPolygon' 			'=' 	GraphicsPointCollection  ';' 
									// arcs can have arbitrary shapes
									// the sequence of points given defines the line that 
									// ALLWAYS starts at the entity (also if it's a product!) and
									// ALLWAYS ends at a process node. 
									// If its a logic arc, then the orientation is also
									// from entities (start) towards process nodes (end),
									// even if other logic gates are the immediate connectors.
									
									// It is up to the software how many points are specified
									// (e.g. allow only direct lines or 'smooth' 'flowing' lines.) 
				

		'}'
		
		
	;

stoichiometry
	:	 integer
	;

arc_property
	:	'(' arc_property_id '=' arc_property_value  ')' 
	
	{ 	
			// Java code to process the results of the parsing 

			//  local print to generate strQuantPropertyID as Key for the TreeMap 
			// (= identical to Bio-PEPA parameter name)
	        StringBuffer strBufQuantPropertyID = new StringBuffer ("");
	        strBufQuantPropertyID.append ( strCurrentArcID_BioPEPA + "_" + $arc_property_id.text  );
	        String strQuantPropertyID = strBufQuantPropertyID.toString();
	
			map_strQuantPropertyID_strParameterNameBioPEPA.put(  strQuantPropertyID ,
				         strQuantPropertyID );   


	        
	        // strQuantPropertyID is now usable as the TreeMapKey
	       	
			map_strQuantPropertyID_strArcID.put(  strQuantPropertyID ,
				         strCurrentArcID );   
	
			map_strQuantPropertyID_strManualID_forEquation.put(  strQuantPropertyID ,
				         $arc_property_id.text  );   
	
			map_strQuantPropertyID_f64NumericValue.put(  strQuantPropertyID ,
				         Double.parseDouble( $arc_property_value.text ) );   
	
			map_strQuantPropertyID_strCompartmentID.put(  strQuantPropertyID ,
				         "" );   // leave empty if not generated by comparment	       
	
	}
	;
	
arc_type_id  		// these are all types of connecting arcs that exist in SBML
	:	  'Consumption' 		// Direction of Point sequence is correct
		| 'Production' 			// Direction of Point sequence is inverted
		| 'LeftHandSide' 		// For Bidirectional reactions consumption for forward reactions
								//     and production for backward reactions
		| 'RightHandSide' 		// For Bidirectional reactions production for forward reactions
								//     and consumption for backward reactions
		| 'Modulation' 			// generic effect on the process all others are more specific
		| 'Stimulation' 		// can be catalysis or positive allosteric regulation
		| 'Catalysis' 			// = particular case of stimulation (activation energy is lowered)	
		| 'Inhibition' 			// can be competitive or allosteric inhibition
		| 'Trigger' 			// process is only possible, if trigger is active.
		
		// no logic arcs here, as these are integral parts of the logic gates
		// and have special properties (digitalise the signal). 
		// no equivalence arcs here, as they are integral parts of the submap logic. 
	;
	
	
*/























// TODO define compartments (see SBGNtext and others... + think about it)
// TODO define submaps (see SBGNtext)
// TODO define logical arcs and suboperators (see SBGNtext) ... but also check what they would mean for simulation!!!


// TODO : adapt the following list to E needs.... 
// elementary data type definitions

/*
		//  distinguish the various IDs to allow for different actions upon reading them
		entity_id 			:		identifier_in_equation ;
		parent_entity_id 		:		identifier_in_equation ;
		process_node_id 		:		identifier_in_equation ;
		arc_id 				:		identifier_in_equation ;
		logical_operator_id 		:		identifier_in_equation ;
		compartment_id			:		identifier_in_equation ;
		manual_equation_arc_id		:		identifier_in_equation ;					
					
					
		submap_id			:		identifier_in_equation ;
			// identical to submap_placeholder glyph = globally unique
		input_terminal_port_id  	:		identifier_in_equation ;
		output_terminal_port_id  	:		identifier_in_equation ;



		compartment_property_id  	:		identifier_in_equation ;
		compartment_property_value	:		real_number ;
		arc_property_id  		:		identifier_in_equation ;
		arc_property_value		:		real_number ;
					
					
		// distinguish the various Labels to allow for different actions upon reading them
		entity_pool_node_label 		:		IDENTIFIER_PART_IUPAC_WITH_WHITESPACE ;
		process_node_comment 		:		IDENTIFIER_PART_IUPAC_WITH_WHITESPACE ;
		arc_label 			:		IDENTIFIER_PART_IUPAC_WITH_WHITESPACE ;
		logical_operator_label 		:		IDENTIFIER_PART_IUPAC_WITH_WHITESPACE ;
		compartment_label		:		IDENTIFIER_PART_IUPAC_WITH_WHITESPACE ;
		submap_label			:		IDENTIFIER_PART_IUPAC_WITH_WHITESPACE ;
		tag_label			:		IDENTIFIER_PART_IUPAC_WITH_WHITESPACE ;









IDENTIFIER_PART_IUPAC 
	: ( IDENTIFIER_PART_IUPAC_WITH_WHITESPACE | IDENTIFIER_PART_IUPAC_WITHOUT_WHITESPACE )
	;


// The following is like a LABEL ready to be displayed for the user
IDENTIFIER_PART_IUPAC_WITH_WHITESPACE   
	:	'"' ( IDENTIFIER_PART_IUPAC_WITHOUT_WHITESPACE )*  
		'"'      //  The empty label "" is allowed as well. 
	;

IDENTIFIER_PART_IUPAC_WITHOUT_WHITESPACE
	:	
	(	'a'..'z'|'A'..'Z'|'0'..'9'|'_'   // The normal identifier letters incl. leading numbers etc
	  	| '+' | '-' | '*' |  '=' |  '.' | ',' | '\'' | ':' | ';'  | // Typical special chars for IUPAC names
		'(' | ')' | '[' | ']' | '{' | '}' // IUPAC names use all brackets (except <>)
		'/'  | // subscript for content of following bracket e.g. /(23)
		'\\' | // superscript for content of following bracket e.g. \(3+)
		'!' | // italics for content of following bracket e.g. !(iso)
		CONTINUE_IDENTIFIER_IN_NEW_LINE  // To allow for super-long identiiers at 80 char line width
	)+
	;
	
CONTINUE_IDENTIFIER_IN_NEW_LINE 
	:	'____'  (WHITESPACE | COMMENT )*
	;



STAR	:'*' ;
SLASH		:'/' ;
PLUS		:'+' ;
MINUS	:'-' ;
*/

/*  PROCESS_REACTION_PROPENSITY_FUNCTION
	: '"' ( 
		'a'..'z' | 'A'..'Z' | '0'..'9' | '_' |  			// IDENTIFIERS
		'+' | '-' | '*' | '/'  | '=' |  '.' |  				// operators, decimal point
		 '(' | ')' | '[' | ']' |  '{' | '}' |				// bracckets
		' '  | '\n'  | '\r'  | 	'\t'  | 					// whitespace				
		'<'  | ':' | '>'  		
				
	  )*  '"'     
	   //  The empty label "" is allowed as well. 
	;	   
*/


	
//part_name_and_parameters:
//	identifier_in_equation ( list_separator parameter_definition_local )*
//	{   printf("part name = \%s and part_name_and_parameters = \%s \n",
// 		$identifier_in_equation.text->chars,$part_name_and_parameters.text->chars);   
// 	}  	;

    
    
XXXXXXXXXX_below_is_OK 
	:	('XXXXXXXXXX_below_is_OK' ) { }
	; 





action_part_parameters_list // add only after parts (consumed, modifying, produced)
	:	'<'  ( action_assign_partcounter_to_parameter ) 
		     ( action_pure_parameters_list              )  '>' 
    {

		// returns Error_ID  
		Move__Action_Forward__InputParametersList_AsSpecifedInAction_SingleEntry__Data_From_ANTLR_To_Boost (   
		    	Evolvix_Current_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod, 
	    		Evolvix_Current_Part_ID_ReturnedFrom_MultiIndexContainter___int_mod, 
	    		Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr ,	    // Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr   
	    		$action_assign_partcounter_to_parameter.text->chars 					// Evolvix_Part_Equation_Name_Generic___cstring_mod_ptr_rpar                         //  
		); 


		// Move__Action_Forward__InputParametersList_AsSpecifedInAction_SingleEntry__Data_From_ANTLR_To_Boost (
		// 	Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr , 
		// 	$  action_assign_partcounter_to_parameter.text->chars
		// 	); 
	}
	;

action_pure_parameters_list  // add only after law or as part of bigger parameter lists
	:	 ( ( SEPARATOR_PARAMETERS_LIST  )?     action_parameter_definition_local )* 
	;
	
action_parameter_definition_local
	:	identifier_in_equation ('=') ( numerical_value )
	{ 	

	// returns Error_ID  
	Move__Action_Forward__InputParametersList_AsSpecifedInAction_SingleEntry__Data_From_ANTLR_To_Boost (   
	    	Evolvix_Current_Action_ID_ReturnedFrom_MultiIndexContainter___int_mod, 
    		Evolvix_Current_Part_ID_ReturnedFrom_MultiIndexContainter___int_mod, 
    		$numerical_value.text->chars ,				// Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr   
    		$identifier_in_equation.text->chars 		// Evolvix_Part_Equation_Name_Generic___cstring_mod_ptr_rpar                         //  
	); 


	//	Move__Action_Forward__InputParametersList_AsSpecifedInAction_SingleEntry__Data_From_ANTLR_To_Boost (
	//		$   numerical_value.text->chars , 
	//		$   identifier_in_equation.text->chars 
	//		); 
			//	printf("Parameter for action {\%s} part {\%s} local parameter = {\%s} has value = {\%s} \n", 
			//	      Model_actionID_number___mod_ptr,  PartID___mod_ptr,  
			//	      $   identifier_in_equation.text->chars , $   numerical_value.text->chars);
			//
	}
	;

action_assign_partcounter_to_parameter   // defines the link between part count and law
	:	identifier_in_equation
	;        



    
action_part_stoichiometry 
	:	INTEGER_COUNTER  
	{	if ( ($action_part_stoichiometry.text->size < IdentifierLength_DEFINED ) && 
		     ($action_part_stoichiometry.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Evolvix_Link_Action_To_Part_Stoichiometry_Number___cstring_mod_ptr , $action_part_stoichiometry.text->chars );
		} else {// TODO print a more comprehensive error message highlighting where the problem occurred
			strcpy (Evolvix_Link_Action_To_Part_Stoichiometry_Number___cstring_mod_ptr , "1" );
		}	
	} 
	;
	
	
	
	



























  
numerical_value
	:	integer | double_float
	; 
    
integer 
	:	INTEGER_SIGNED | INTEGER_COUNTER 
	;
double_float 
	:	FLOAT_ARBITRARY_PRECISION 
	;
		
keyword_user_index 
	:	(INTEGER_COUNTER |'.')+ 
	;
keyword_user_name 
	:	IDENTIFIER_SIMPLE 
	;
	
	  
keyword_law_type_ID
	:	keyword_law_type_ID_user_index?  keyword_law_type_ID_user_name?  
		// WARNING: do not refer to these identities if they are not existent! that will result in EXC_BAD_ACCESS
		//          ===> move the string moving code to rules that guarantee that there is something there!
		//          ===> THAT solved the problem with random crashes in the middle of nowhere of ANTLR.
	;
	
keyword_law_type_ID_user_index  
	:	keyword_user_index
	{	if ( ($keyword_law_type_ID_user_index.text->size < IdentifierLength_DEFINED ) && 
		     ($keyword_law_type_ID_user_index.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Evolvix_LawType_UserIndex___cstring_mod_ptr , $keyword_law_type_ID_user_index.text->chars );
		} else {// TODO print a more comprehensive error message highlighting where the problem occurred
			printf("*** Error: Identifier ( \$s ) length ( \%i ) out of range ( \%i  , \%i )! \n", 
				$keyword_law_type_ID_user_index.text->chars,
				$keyword_law_type_ID_user_index.text->size , 
				ANTLR_text_size_minimum_DEFINED , 
				IdentifierLength_DEFINED );
		}	
	}
	;
	
	
keyword_law_type_ID_user_name
	:	keyword_user_name
	{	if ( ($keyword_law_type_ID_user_name.text->size < IdentifierLength_DEFINED ) && 
		     ($keyword_law_type_ID_user_name.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Evolvix_LawType_UserName___cstring_mod_ptr , $keyword_law_type_ID_user_name.text->chars );
		} else {// TODO print a more comprehensive error message highlighting where the problem occurred
			printf("*** Error: Identifier ( \$s ) length ( \%i ) out of range ( \%i  , \%i )! \n", 
				$keyword_law_type_ID_user_name.text->chars,
				$keyword_law_type_ID_user_name.text->size , 
				ANTLR_text_size_minimum_DEFINED , 
				IdentifierLength_DEFINED );
		}	
	}
	;
	
keyword_law_ID
	:	 
		  ( keyword_law_ID_user_index )?   (keyword_law_ID_user_name)?    
		// WARNING: do not refer to these identities if they are not existent! that will result in EXC_BAD_ACCESS
		//          ===> move the string moving code to rules that guarantee that there is something there!
		//          ===> THAT solved the problem with random crashes in the middle of nowhere of ANTLR.
	;
	
keyword_law_ID_user_index  
	:	keyword_user_index
	{	if ( ($keyword_law_ID_user_index.text->size < IdentifierLength_DEFINED ) && 
		     ($keyword_law_ID_user_index.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Evolvix_Law_UserIndex___cstring_mod_ptr , $keyword_law_ID_user_index.text->chars );
		} else {// TODO print a more comprehensive error message highlighting where the problem occurred
			printf("*** Error: Identifier ( \$s ) length ( \%i ) out of range ( \%i  , \%i )! \n", 
				$keyword_law_ID_user_index.text->chars,
				$keyword_law_ID_user_index.text->size , 
				ANTLR_text_size_minimum_DEFINED , 
				IdentifierLength_DEFINED );
		}	
	}
	;
	
keyword_law_ID_user_name
	:	keyword_user_name 
	{	if ( ($keyword_law_ID_user_name.text->size < IdentifierLength_DEFINED ) && 
		     ($keyword_law_ID_user_name.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Evolvix_Law_UserName___cstring_mod_ptr , $keyword_law_ID_user_name.text->chars );
		} else {// TODO print a more comprehensive error message highlighting where the problem occurred
			printf("*** Error: Identifier ( \$s ) length ( \%i ) out of range ( \%i  , \%i )! \n", 
				$keyword_law_ID_user_name.text->chars,
				$keyword_law_ID_user_name.text->size , 
				ANTLR_text_size_minimum_DEFINED , 
				IdentifierLength_DEFINED );
		}	
	}
	;
	
	
	
keyword_action_ID
	:	keyword_action_ID_user_index?  keyword_action_ID_user_name? 
		// WARNING: do not refer to these identities if they are not existent! that will result in EXC_BAD_ACCESS
		//          ===> move the string moving code to rules that guarantee that there is something there!
		//          ===> THAT solved the problem with random crashes in the middle of nowhere of ANTLR.
	;
	
keyword_action_ID_user_index  
	:	keyword_user_index
	{	if ( ($keyword_action_ID_user_index.text->size < IdentifierLength_DEFINED ) && 
		     ($keyword_action_ID_user_index.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Evolvix_Action_Forward_UserIndex___cstring_mod_ptr , $keyword_action_ID_user_index.text->chars );
		} else {// TODO print a more comprehensive error message highlighting where the problem occurred
			printf("*** Error: Identifier ( \$s ) length ( \%i ) out of range ( \%i  , \%i )! \n", 
				$keyword_action_ID_user_index.text->chars,
				$keyword_action_ID_user_index.text->size , 
				ANTLR_text_size_minimum_DEFINED , 
				IdentifierLength_DEFINED );
		}	
	}
	;
	
keyword_action_ID_user_name
	:	keyword_user_name
	{	if ( ($keyword_action_ID_user_name.text->size < IdentifierLength_DEFINED ) && 
		     ($keyword_action_ID_user_name.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Evolvix_Action_Forward_UserName___cstring_mod_ptr , $keyword_action_ID_user_name.text->chars );
		} else {// TODO print a more comprehensive error message highlighting where the problem occurred
			printf("*** Error: Identifier ( \$s ) length ( \%i ) out of range ( \%i  , \%i )! \n", 
				$keyword_action_ID_user_name.text->chars,
								$keyword_action_ID_user_name.text->size , 
				ANTLR_text_size_minimum_DEFINED , 
				IdentifierLength_DEFINED );
		}	
	}
	;
	
	
keyword_part_ID
	:	keyword_part_ID_user_index?  keyword_part_ID_user_name?  
		// WARNING: do not refer to these identities if they are not existent! that will result in EXC_BAD_ACCESS
		//          ===> move the string moving code to rules that guarantee that there is something there!
		//          ===> THAT solved the problem with random crashes in the middle of nowhere of ANTLR.
	;
	
keyword_part_ID_user_index  
	:	keyword_user_index
	{	if ( ($keyword_part_ID_user_index.text->size < IdentifierLength_DEFINED ) && 
		     ($keyword_part_ID_user_index.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Evolvix_Part_UserIndex___cstring_mod_ptr , $keyword_part_ID_user_index.text->chars );
		} else {// TODO print a more comprehensive error message highlighting where the problem occurred
			printf("*** Error: Identifier ( \$s ) length ( \%i ) out of range ( \%i  , \%i )! \n", 
				$keyword_part_ID_user_index.text->chars,
				$keyword_part_ID_user_index.text->size , 
				ANTLR_text_size_minimum_DEFINED , 
				IdentifierLength_DEFINED );
		}	
	}
	;
	
keyword_part_ID_user_name
	:	keyword_user_name
	{	if ( ($keyword_part_ID_user_name.text->size < IdentifierLength_DEFINED ) && 
		     ($keyword_part_ID_user_name.text->size > ANTLR_text_size_minimum_DEFINED  )  
		){
			strcpy (Evolvix_Part_UserName___cstring_mod_ptr , $keyword_part_ID_user_name.text->chars );
		} else {// TODO print a more comprehensive error message highlighting where the problem occurred
			printf("*** Error: Identifier ( \$s ) length ( \%i ) out of range ( \%i  , \%i )! \n", 
				$keyword_part_ID_user_name.text->chars,
				$keyword_part_ID_user_name.text->size , 
				ANTLR_text_size_minimum_DEFINED , 
				IdentifierLength_DEFINED );
		}	
	}
	;		
	
	

	
	
	
	
	
	
identifier_in_equation 
	:	IDENTIFIER_SIMPLE
	;
	
identifier_string 
	:	STRING
	;
	
part_name_used_in_action
	:	( identifier_in_equation | identifier_string )
	{   // remember the name of this part for internal representation	
		strcpy (Evolvix_Part_Name_Implicit_AsSpecifedInAction___cstring_mod_ptr , $part_name_used_in_action.text->chars );
	}
	;	

equation 
	:	STRING
	;

	
//list_separator	// TODO add whitespace to this list...
//	:	(',' |';' |'-' |'+' )?  // the WHITESPACE alternative is implicit (not visible to parser, since on Hidden channel)
//	;















SEPARATOR_BLOCK_BEGIN
	:	( '{' )	 
	;
	
	
SEPARATOR_BLOCK_END
	:	( '}' )	 
	;

	 
// Not sure if the following separators symbols belong here.	
SEPARATOR_PARTS_LIST
	:	( '+' )	// ?   // Either "+" or space to separate parts
	;
SEPARATOR_PARAMETERS_LIST
	:	( ',' )	// ?   // Either "," or space to separate parts
		;
		
	
IDENTIFIER_SIMPLE  :	('a'..'z'|'A'..'Z'|'_') ('a'..'z'|'A'..'Z'|'0'..'9'|'_')*
	;

INTEGER_COUNTER 	:	('0'..'9')+ ;	
		
INTEGER_SIGNED		:   ( '+' | '-' ) INTEGER_COUNTER    ;		


FLOAT_ARBITRARY_PRECISION
    :   ( '+' | '-' )? INTEGER_COUNTER  ( '.' ('0'..'9')* )? EXPONENT? 
		;



STRING
    :  '"' ( ESC_SEQ | ~('\\'|'"') )* '"'
    ;

CHAR:  '\'' ( ESC_SEQ | ~('\''|'\\') ) '\''
    ;

fragment
EXPONENT : ('e'|'E') ('+'|'-')? ('0'..'9')+ ;

fragment
HEX_DIGIT : ('0'..'9'|'a'..'f'|'A'..'F') ;

fragment
ESC_SEQ
    :   '\\' ('b'|'t'|'n'|'f'|'r'|'\"'|'\''|'\\')
    |   UNICODE_ESC
    |   OCTAL_ESC
    ;

fragment
OCTAL_ESC
    :   '\\' ('0'..'3') ('0'..'7') ('0'..'7')
    |   '\\' ('0'..'7') ('0'..'7')
    |   '\\' ('0'..'7')
    ;

fragment
UNICODE_ESC
    :   '\\' 'u' HEX_DIGIT HEX_DIGIT HEX_DIGIT HEX_DIGIT
    ;
    
    
    // LEARN how to use tokens and key words...
    // http://www.antlr.org/wiki/pages/viewpage.action?pageId=1802308
    // tokens {
    //   // IMAGINERY_TOKEN;
    //    SEPARATOR_LAW_LAWTYPE='type' 
    // } 
    
    
WHITESPACE  :   ( ' '
        | '\t'
        | '\r'
        | '\n'
        | '\u000C'
        ) {$channel=HIDDEN;}
    ;

    
COMMENT
    :   '//' ~('\n'|'\r')* '\r'? '\n' {$channel=HIDDEN;}
    |   '/*' ( options {greedy=false;} : . )* '*/' {$channel=HIDDEN;}
    ;

    

    
    
    
    
