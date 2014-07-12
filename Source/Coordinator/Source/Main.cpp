///
///  @file  Main.cpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 6/26/13  Authors and contributors as listed in the corresponding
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
///  @todo      <#ToDo_here#>
///  @bug       <#ToDo_here#>
////////////////////////////////////////////////////////////////////////////////
///  @brief     <#ToDo_brief_description#>
///  @details   <#ToDo_detailed_description#>
////////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////////////////////
//
// Prototype Workflow steps:

// Coordinator
//
//  +   Executable initialization
//  +   Determine which file to parse from command line or default, and verify it's existence.
//  +   Create an protobuf message instance object and pass that to the parser with the file name

// Parser
//
//  +   Test file existence/access
//  +   Create quest message object
//  /   Determine if the file is a pb message stored to disk or ascii text Quest file
//  +   Parse the file by calling the Evolvix_Parser library
//  +   After parsing everything should be stored in the internal representation.

// Coordinator
//
//  +   Tell interface to convert to full (either in one func or in several steps)

// Interface
//
//  +   Perform Transformations

// Coordinator
//
//  +   Tell interface to dump to disk
//
//  +   Tell interface to print debug_string
//  -   Get summaries from Interface (Item counts, etc.)
//  +   exec() to the worker script or dump in condor
//  +   Celebrate with some wine!
//

#include <sys/types.h>

#ifndef _WIN32
#include <unistd.h>
#else
#include <stdio.h>
#include <direct.h>
#endif

#include <iostream>
#include <fstream>
#include <string>

#include "Evolvix_Headers/Version.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"
#include "Evolvix_Headers/Parser.hpp"
#include "boost/filesystem.hpp"


namespace BFS = boost::filesystem;
namespace EPB = Evolvix::Internal_Rep::Protobuf;


// forward declaration for HDF5 test:
uint64_t	Create_CompactTypeID(void) ;



void Print_Usage(char*);

void Print_Usage(char* Executable_Name){
        std::cerr << "Usage:  " << Executable_Name << "    Name_Of_Your_Evolvix_File" << std::endl;
}

int main(int argc, char* argv[]) {

///  @todo      Set up better command line arg handling code
///  @todo      Make a --condor arg to direct jobs to condor

// For system specific details on how to get the bin path:
// http://stackoverflow.com/questions/1023306/finding-current-executables-path-without-proc-self-exe

#ifdef _WIN32
    char *pathbuff = new char[_MAX_PATH];

	GetModuleFileName(NULL,pathbuff,_MAX_PATH);
    BFS::path Application_File_Path(pathbuff);

    free(pathbuff);
#else
    BFS::path Application_File_Path(argv[0]);
#endif
    Application_File_Path.remove_filename();
    //std::cout << "Bin Path: " << Application_File_Path << std::endl << std::endl;

////
//   Coordinator Initialization
////
    std::cout << std::endl << std::endl << "Welcome to Evolvix!" << std::endl << std::endl << "Version " << EVOLVIX_VERSION_DISPLAY << " will now process your Quest file." << std::endl << std::endl << std::endl ;

////
//   Determine which file to parse from command line (or use default), and verify it's existence.
////
    BFS::path Quest_File_Path;
    bool default_file = false;

    if (argc > 2) {
        std::cerr << std::endl << "You entered too many arguments on the command line." << std::endl << std::endl << std::endl;
        Print_Usage(argv[0]);
        return -1;
    }else if (argc == 2){
        Quest_File_Path = argv[1];
    }else{

        Quest_File_Path = BFS::current_path() / "Default_Quest.Evolvix.txt";
        default_file = true;
    }

    //std::cout << "Quest File: " << Quest_File_Path << std::endl << std::endl;

    if (! BFS::exists(Quest_File_Path)) {
        if (default_file){
            std::cerr << std::endl << "No default file " << Quest_File_Path << " was found in the current working directory." << std::endl << std::endl << std::endl;
        }else{
            std::cerr << std::endl << "The input argument: " << Quest_File_Path << " was not found." << std::endl;
            std::cerr << "Please check that the name is correct and that the file exists." << std::endl << std::endl;
        }

        Print_Usage(argv[0]);
        return -1;

    }

    std::cout << "Processing quest file: " << Quest_File_Path << std::endl << std::endl;


///  @todo      Determine if the file is text or a pre-parsed proto file


////
//   Create a parser object to parse the Quest file
////
    Evolvix::Parser myParser;

    // Parses the actual file input
	EPB::Quest* Internal_Rep_ptr = myParser.Evolvix_File_Parsing_glob(Quest_File_Path.string().c_str());

    


    if (Internal_Rep_ptr == NULL){
        std::cerr << "Unhandled error in parser.  NULL was returned from processing: " << Quest_File_Path.string() << std::endl;
        return -1;
    }



////
//   Here is where transformers will go    ===> for now do LLVM + HDF5 tests.
////




bool TestHDF5_ModeOn = true; 

////////////////////////////////////////////////////////////////////////////
// CODE TO USE THE LLVM DEMO

if (TestHDF5_ModeOn == true){  
	std::cout << "Starting  LLVM  Tests  "  << std::endl;
	
	
		
	EPB::Quest* Internal_Rep_ptr_demo = myParser.Parse(&Quest_File_Path);
	delete Internal_Rep_ptr_demo;

	
}	
	
	
if (TestHDF5_ModeOn == true){  
	std::cout << std::endl<< std::endl<< "Starting HDF5 Tests  "  << std::endl;
	

	
	
	std::cout << std::endl<< " HDF5 returned :  "  << Create_CompactTypeID()  << std::endl;

	 
	
	
	
	
	
	
	
		
	return -1;
}








////
//   Dump Evolvix protobuf to disk
////

    time_t Right_Now;
    struct tm * timeinfo;
    time (&Right_Now);
    timeinfo = localtime (&Right_Now);

    char Time_Stamp[80];
    strftime(Time_Stamp, 80, ".%Y%m%d_%H%M%S", timeinfo);

    std::stringstream Formatted_Protobuf_Base_Filename;
    std::stringstream Formatted_Protobuf_Filename;
    Formatted_Protobuf_Base_Filename << Quest_File_Path.filename().string() << Time_Stamp;
    Formatted_Protobuf_Filename << Formatted_Protobuf_Base_Filename.str() << ".epb";

    std::fstream output(Formatted_Protobuf_Filename.str().c_str(), std::ios::out | std::ios::trunc | std::ios::binary);

    if(!Internal_Rep_ptr->SerializeToOstream(&output)){
        std::cerr << "Error in the coordinator: Failed to write protobuf file to disk" << std::endl;
        return -1;
    }
    output.close();

////
//   Print debug file if necessary
////
    
    if (1 == 1) {
        std::stringstream Debug_Protobuf_Filename;
        Debug_Protobuf_Filename << Formatted_Protobuf_Base_Filename.str() << ".debug.txt";
        
        output.open(Debug_Protobuf_Filename.str().c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
        output << Internal_Rep_ptr->DebugString();
        output.close();
    }
    


////
//   Set up run command and execute simulator
////
	
    std::stringstream run_cmd;


#ifdef _WIN32
    run_cmd << "\"\"" << Application_File_Path.string() << "\\Scripts\\Run_and_Plot.bat\" \"";
#else
    run_cmd << "\"" << Application_File_Path.string() << "/Scripts/Run_and_Plot.sh\" \"";
#endif

	run_cmd << Quest_File_Path.string() << "\" \"" << Formatted_Protobuf_Base_Filename.str() << "\" ";

	//std::cout << "Script text: " << run_cmd.str() << std::endl << std::endl;

    EIR::Interface_Output Quest_Read(Internal_Rep_ptr);
    Evolvix::uint64 Simulation_Count = 0;

    for (Evolvix::Task_ID Current_Task_ID = 0; Current_Task_ID < Quest_Read.Get_EIR__Task__ID_Maximal(); Current_Task_ID++)
    {
        if ( !Quest_Read.Get_EIR__Task__Exists( Current_Task_ID )){}//{throw exception}
        for (Evolvix::Simulation_ID Current_Simulation_ID = 0; Current_Simulation_ID < Quest_Read.Get_EIR__Simulation__ID_Maximal(); Current_Simulation_ID++)
        {
            Quest_Read.Set_EIR__Task__Task_ID(Current_Task_ID); // This currently does nothing, maybe some day it will...
            switch(Quest_Read.Get_EIR__Simulation__Type(Current_Simulation_ID)){

                case 0:
                    if(!Quest_Read.Get_EIR__Simulation__DAE_IDAS_Dense__Exists()){}//{throw exception}
                    //  if condor, write submit code
                    //  if local, use std::system(xargs)
                    //  std::system(Test_Script_Path.c_str());
                    run_cmd << "stochastic";
                    Simulation_Count++; // = Simulation_Count + num_sims_run
                    break;
                case 1:
                    if(!Quest_Read.Get_EIR__SSA_SDM_Task__Exists(Current_Task_ID)){}//{throw exception}
                    run_cmd << "deterministic";
                    Simulation_Count++; // = Simulation_Count + num_sims_run
                    break;
            }
#ifdef _WIN32
			run_cmd << "\"";
#endif

			//std::cout << run_cmd.str().c_str() << std::endl;
            std::system(run_cmd.str().c_str());
        }
    }





////
//   Print debug_string
////

//    std::cout << Internal_Rep_ptr->DebugString();



////
//   Get summaries from Interface (Item counts, etc.)
////




  return 0;
}


////////////////////////////////////////////////////////////////////////////////
//
//	HDF5 docu intro example 4
//
/// This example shows how to create a compound datatype,
/// write an array which has the compound datatype to the file,
/// and read back fields' subsets.
////////////////////////////////////////////////////////////////////////////////


 

//#include "hdf5.h"
#include "/Users/LL/LLRepositories/Evolvix-working-EIR-2014/Source/Dependencies/Free/hdf5/hdf5-1.8.12/src/hdf5.h"

#define H5FILE_NAME          "SDScompound.h5"
#define DATASETNAME   "ArrayOfStructures"  // turn into CTIDs
#define LENGTH        10
#define RANK          1


uint64_t	
Create_CompactTypeID(void)
{   // // returns compact type ID


////////////////////////////////////////////////////////////////////////////////
//    

////////////////////////////////////////////////////////////////////////////////
//    Define Types somehow in C++



    /* First structure  and dataset*/
    typedef struct s1_t {
	int    a;
	float  b;
	double c;
    } s1_t;
    s1_t       s1[LENGTH];
    hid_t      s1_tid;     /* File datatype identifier */

    /* Second structure (subset of s1_t)  and dataset*/
    typedef struct s2_t {
	double c;
	int    a;
    } s2_t;
    s2_t       s2[LENGTH];
    hid_t      s2_tid;    /* Memory datatype handle */

    /* Third "structure" ( will be used to read float field of s1) */
    hid_t      s3_tid;   /* Memory datatype handle */
    float      s3[LENGTH];

    int        i;
    hid_t      file, dataset, space; /* Handles */
    herr_t     status;
    hsize_t    dim[] = {LENGTH};   /* Dataspace dimensions */


    /*
     * Initialize the data
     */
    for (i = 0; i< LENGTH; i++) {
        s1[i].a = i;
        s1[i].b = i*i;
        s1[i].c = 1./(i+1);
    }


////////////////////////////////////////////////////////////////////////////////
//    Create data space


    /*
     * Create the data space.
     */
    space = H5Screate_simple(RANK, dim, NULL);

////////////////////////////////////////////////////////////////////////////////
//    create File


    /*
     * Create the file.
     */
    file = H5Fcreate(H5FILE_NAME, H5F_ACC_TRUNC, H5P_DEFAULT, H5P_DEFAULT);

////////////////////////////////////////////////////////////////////////////////
//    Create Memory data type


    /*
     * Create the memory data type.
     */
    s1_tid = H5Tcreate (H5T_COMPOUND, sizeof(s1_t));
    H5Tinsert(s1_tid, "a_name", HOFFSET(s1_t, a), H5T_NATIVE_INT);
    H5Tinsert(s1_tid, "c_name", HOFFSET(s1_t, c), H5T_NATIVE_DOUBLE);
    H5Tinsert(s1_tid, "b_name", HOFFSET(s1_t, b), H5T_NATIVE_FLOAT);
	
	
////////////////////////////////////////////////////////////////////////////////
//     


    /*
     * Create the dataset.
     */
    dataset = H5Dcreate2(
	// ParameterContent    Type  Name	 In/Out/Ch   	Meaning
		file,			// hid_t loc_id		IN: Location identifier
		DATASETNAME, 	// const char *name	IN: Dataset name
		s1_tid,			// hid_t dtype_id	IN: Datatype identifier
		space,			// hid_t space_id	IN: Dataspace identifier
		H5P_DEFAULT,	// hid_t lcpl_id	IN: Link creation property list
		H5P_DEFAULT, 	// hid_t dcpl_id	IN: Dataset creation property list
		H5P_DEFAULT		// hid_t dapl_id	IN: Dataset access property list
	);
////////////////////////////////////////////////////////////////////////////////
//     


    /*
     * Wtite data to the dataset;
     */
    status = H5Dwrite(dataset, s1_tid, H5S_ALL, H5S_ALL, H5P_DEFAULT, s1);
////////////////////////////////////////////////////////////////////////////////
//     


    /*
     * Release resources
     */
    H5Tclose(s1_tid);
    H5Sclose(space);
    H5Dclose(dataset);
    H5Fclose(file);

////////////////////////////////////////////////////////////////////////////////
//     


    /*
     * Open the file and the dataset.
     */
    file = H5Fopen(H5FILE_NAME, H5F_ACC_RDONLY, H5P_DEFAULT);

    dataset = H5Dopen2(file, DATASETNAME, H5P_DEFAULT);
////////////////////////////////////////////////////////////////////////////////
//     


    /*
     * Create a data type for s2
     */
    s2_tid = H5Tcreate(H5T_COMPOUND, sizeof(s2_t));

    H5Tinsert(s2_tid, "c_name", HOFFSET(s2_t, c), H5T_NATIVE_DOUBLE);
    H5Tinsert(s2_tid, "a_name", HOFFSET(s2_t, a), H5T_NATIVE_INT);

////////////////////////////////////////////////////////////////////////////////
//     

    /*
     * Read two fields c and a from s1 dataset. Fields in the file
     * are found by their names "c_name" and "a_name".
     */
    status = H5Dread(dataset, s2_tid, H5S_ALL, H5S_ALL, H5P_DEFAULT, s2);


////////////////////////////////////////////////////////////////////////////////
//    Same Read as below


    /*
     * Display the fields
     */
    printf("\n");
    printf("Field c : \n");
    for( i = 0; i < LENGTH; i++) printf("%.4f ", s2[i].c);
    printf("\n");

    printf("\n");
    printf("Field a : \n");
    for( i = 0; i < LENGTH; i++) printf("%d ", s2[i].a);
    printf("\n");



////////////////////////////////////////////////////////////////////////////////
//    Create type 


    /*
     * Create a data type for s3.
     */
    s3_tid = H5Tcreate(H5T_COMPOUND, sizeof(float));

    status = H5Tinsert(s3_tid, "b_name", 0, H5T_NATIVE_FLOAT);


////////////////////////////////////////////////////////////////////////////////
//   Read_CompactType_Field

//////////// C++ Call:  EVMC.MemoryManager.Read_CompactType_Field     
//////////// Type:		MemoryManager_HDF5proto       
//////////// Purpose:	Load into Memory (== local Access) 
// the Local C++ Variable					 



    /*
     * Read field b from s1 dataset. Field in the file is found by its name.
     */
    status = H5Dread(dataset, s3_tid, H5S_ALL, H5S_ALL, H5P_DEFAULT, s3);


////////////////////////////////////////////////////////////////////////////////
//////////// Purpose:	Access the Local C++ Variable: no difference to non-HDF5					 

			/*
			 * Display the field
			 */
			printf("\n");
			printf("Field b : \n");
			for( i = 0; i < LENGTH; i++) printf("%.4f ", s3[i]);
			printf("\n");
//////////// End  ///////////
 

////////////////////////////////////////////////////////////////////////////////
//////////// C++ Call:  EVMC.MemoryManager.Close      
//////////// Type:		MemoryManager_HDF5proto       
//////////// Purpose:	Release resources					 

	// Comments:
	//		- Type with HDF5 is only used once => hide behind Object call.
	// TODO: Questions:
	//		- (all open or close indivdually?? ) 
	
    /*
     * Release resources
     */
    H5Tclose(s2_tid);
    H5Tclose(s3_tid);
    H5Dclose(dataset);
    H5Fclose(file);
	
//////////// End  ///////////



    return 0;
	
}




/*    


TODO:  

Enums:
 TODO Draft - - Evolvix_Punctuation_Enum
 TODO Draft - - Symbol_Header_Structure_BitMap_Enum
 TODO Draft - MemoryTypes_Enum

 
 
 Done Draft - Command_Fragment_ContentType_Enumeration
 Done Draft - Command_Fragment_Permissions_Enumeration   //  In Out Change roles, Immutability, Purity... Constants
 Done Draft - Command_Fragment_LinkType_Enumeration

 TODO Draft - Command_Fragment_Punctuation_Enumeration
				- SinglePoint
				- CombinationSequences
				- Bracket environments (ordered or not, ...)
				
				
CTID Constants for ID info access. 
Network API
Dictionary API

Class SymbolID

Symbol
 
















 


// Define CTID for Symbol Types
//
class CompactType_Symbol_Type {

	// Data is private
	Text_CCID             NameExplicit       = "Any";
	Dictionary_Symbol_ID  SynonymsDictionary = 



  // not stored inside and notCTID_const = 100 // or whatever is assigned 
	
  instance variables

public:
  <#member functions#>
};




*/




