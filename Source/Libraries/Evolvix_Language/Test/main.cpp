


#include "../../../Evolvix_Headers/Evolvix_Language/Evolvix_Parser/Evolvix_File_Parsing.h"
#include "../../../Evolvix_Headers/Evolvix_Language/Evolvix_Preprocessing/Evolvix_InternalFormat_Generate_ODEs.h"

#include <iostream>
using namespace std;
 
// This should not be needed -   /Users/LL/LLRepositories/Evolvix-working/Source/Evolvix_Headers/Evolvix_Language/Evolvix_Parser/ANTLR_specifics/MoveData_From_ANTLR_To_ModelParsed.h


extern Evolvix_Internal_Representation   Evolvix_IR    ;  

// defined below
Evolvix_IR__Test_Function_glob();



// Main entry point for this example
//
int  // ANTLR3_CDECL
main	(int argc, char *argv[])
{
    
    
    // int ANTLR3_CDECL
    // int a = 
    Evolvix_File_Initial_Parsing_glob	("./input.txt");  // char Filename_racha[] == 

    
    // the next function tests a few dummy structures that might later hold model data.
    // ParseModelTest_g_funct_int ();
    
    // produce the ODE model that is ready for computation
    Evolvix_Internal_Representation_Generate_ODEs_glob ();
    
    
    
    Evolvix_IR__Test_Function_glob();
    
    

    

    return 0;
}



int Evolvix_IR__Test_Function_glob	( ) {
 
     // This function has some simple test/learning code for common perusal...
    
    
     
    Evolvix_IR.actions.insert( ee_model_action ( 23,"G","Gg" ) ) ; 
    Evolvix_IR.actions.insert( ee_model_action ( 25,"i","ii" ) ) ; 
    Evolvix_IR.actions.insert( ee_model_action ( 33,"jzy","Gg" ) ) ; 
    
    
    // How to check if the insert of a unique element worked or not (element will not be added if it was non-unique in any index)
    // see: http://boost.2283326.n4.nabble.com/multi-index-best-way-to-do-insert-or-replace-td2557347.html
    // and: http://stackoverflow.com/questions/3129409/multi-index-insert-failure-return-boost
    // pointing to http://www.boost.org/doc/libs/1_36_0/libs/multi_index/doc/reference/seq_indices.html#modifiers
    pair< ee_model_action_MultIndex::iterator, bool> Insert_was_successful_loboo =
        Evolvix_IR.actions.insert( ee_model_action ( 34,"jsd","Ggsd" ) ) ; 
    
    if( Insert_was_successful_loboo.second == false ) { 
                    // Do the following to replace
                    // Evolvix_IR.actions.erase(  Insert_was_successful_loboo.first      ); 
                    // Evolvix_IR.actions.insert( ee_model_action ( 333,"This is the ","replacement test" )   ); 
        cout    << "insert did not work"   << Insert_was_successful_loboo.second      << "\n" ;
    } else {
        cout    << "insert worked"   << Insert_was_successful_loboo.second      << "\n" ;
    }
    
    // print data from the inserted element or the element that banned the insertion 
    cout  << Insert_was_successful_loboo.first->Model_actionID_number__postr   << "\n" ;

    
    
    // set up index with simple index order is not very readable  
    // (but always possible; order is defined by sequence in template def of ee_model_action_MultIndex!)
    const ee_model_action_MultIndex::nth_index<0>::type 
    &Model_actionID_number__index0           = Evolvix_IR.actions.get<0>(); 
    const ee_model_action_MultIndex::nth_index<1>::type 
    &Model_actionID_number__index1           = Evolvix_IR.actions.get<1>(); 
    const ee_model_action_MultIndex::nth_index<2>::type 
    &Model_actionID_number__index2           = Evolvix_IR.actions.get<2>(); 
    
    // use the following more readable alternative
    // set up index with tags is much more readable  (the tags need to be defined in template ee_model_action_MultIndex!)
    const ee_model_action_MultIndex::index<Internal_actionID__tag>::type 
    &Model_actionID_number_Internal_actionID__tag_index            = Evolvix_IR.actions.get<Internal_actionID__tag>(); 
    const ee_model_action_MultIndex::index<Model_actionID_number__tag>::type 
    &Model_actionID_number_Model_actionID_number__tag_index        = Evolvix_IR.actions.get<Model_actionID_number__tag>(); 
    const ee_model_action_MultIndex::index<Model_actionID_string__tag>::type 
    &Model_actionID_number_Model_actionID_string__tag_index        = Evolvix_IR.actions.get<Model_actionID_string__tag>(); 
    
    
    
    
    // count number of elements with a certain index
    
    // next line is identical to ::  long count_instance_lolng = Model_actionID_number__index2.count("Gg"); 
    long count_instance_lolng = Model_actionID_number_Model_actionID_string__tag_index.count("Gg"); 
        
    cout << "Hello MultiIndex \n " << count_instance_lolng << "Hello MultiIndex \n "  ;// << Model_actionID_number__index.count("H") << " <<<\n";
    
    

    // Find an element and access other properties of the element
    ee_model_action Test_element_lo() ;
    

    // give a list of all elements ordered according to an index    
    const ee_model_action_MultIndex::index<Internal_actionID__tag>::type &ordered_index = Evolvix_IR.action.get<Internal_actionID__tag>(); 
    ee_model_action_MultIndex::index<Internal_actionID__tag>::type::iterator lower = ordered_index.lower_bound(20); 
    ee_model_action_MultIndex::index<Internal_actionID__tag>::type::iterator upper = ordered_index.upper_bound(40); 
    for (; lower != upper; ++lower) {
        std::cout << lower->Internal_actionID__polng <<lower->Model_actionID_number__postr <<lower->Model_actionID_string__postr << std::endl; 
    }

    
    
    
    return 0; // assume everything went OK == 0 errors. else higher numbers... 
    
    
    
} // end of test function Evolvix_IR__Test_Function_glob

