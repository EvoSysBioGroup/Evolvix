#!/bin/bash

#Store the full path to the directory
#need to add code to make sure that the script is running from the right spot
ROOT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )/.."

function Display_Non_Fatal_Error_Message() {
	printf "%b" "\n-----------------------------------------------------------------\n"
	printf "%b" "\n[NON_FATAL_ERROR] ${1}\n"
}

function Display_Fatal_Error_Message() {
	printf "%b" "\n-----------------------------------------------------------------\n"
	printf "%b" "[FATAL_ERROR] ${1}\n"
}

Make_Build_Folder() {
	mkdir "$ROOT_DIR"/Build || { Display_Fatal_Error_Message "\n\nUnable to create the directory '${ROOT_DIR}/Build'.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
	
	cd "$ROOT_DIR"/Build
	
	{
		mkdir -p Libraries/Evolvix_Language/Evolvix_Parser;
	
		mkdir -p Libraries/Shared/Calculator;
		mkdir -p Libraries/Shared/Console;
		mkdir -p Libraries/Shared/Debug;
		mkdir -p Libraries/Shared/Display_Interface;
		mkdir -p Libraries/Shared/Errors;
		mkdir -p Libraries/Shared/Files;
		mkdir -p Libraries/Shared/HDF5;
		mkdir -p Libraries/Shared/ParameterSpace;
		mkdir -p Libraries/Shared/Threading;
		
		mkdir -p Libraries/Tools/Integration_Tests/SDM_TSM;
		
		mkdir -p Libraries/Tools/ModelAnalyzers/ODE_CVODES;
		mkdir -p Libraries/Tools/ModelAnalyzers/SSA_CNRM;
		mkdir -p Libraries/Tools/ModelAnalyzers/SSA_SDM;
		mkdir -p Libraries/Tools/ModelAnalyzers/ODE_IDAS;
		
		mkdir -p Libraries/Tools/ObservationManagers/ObservationManagers_TimeSeries;
		
		mkdir -p Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager;
		
		mkdir -p Libraries/Tools/SnapshotFilters;
		
		mkdir Worker; 
	} 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nFailed to create the directory structure in the build folder located at ${ROOT_DIR}/Build.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
}

function Get_User_Option_For_Cleaning() {
	printf "%b" "\n-----------------------------------------------------------------"
	
	#intro to the script
	printf "%b" "\nThis script builds the Module Networks IDE projects or makefiles.\n"
	
	printf "%b" "-----------------------------------------------------------------\n\n"
	
	#Ask the user if they want to clean the dependencies
	printf "%b" "For default behavior, press 'return'.\n\nIf you want to clean the dependencies (e.g. Boost libraries) before building them, then type 'clean' and press 'return'.\n\n"
	
	Clean_Dependencies=false
	
	local User_Input_Is_Validated=false
	
	while [ $User_Input_Is_Validated == false ];
	do
		read User_Input
		
		if [ "$User_Input" == "clean" ];
		then
			Clean_Dependencies=true
			User_Input_Is_Validated=true
		elif [ -z "$User_Input" ];
		then
			User_Input_Is_Validated=true
			Clean_Dependencies=false
		else
			Display_Non_Fatal_Error_Message "Unrecognized Input: $User_Input\n\nFor default behavior, press 'return'.\n\nIf you want to clean the dependencies (e.g. Boost libraries) before building them, then type 'clean' and press 'return'.\n"
		fi
	done
	
	printf "%b" "\n-----------------------------------------------------------------\n"
}

function Get_User_Option_For_CMake_Generator() {
	#Ask the user what kind of CMake output they would like (e.g. Xcode projects or makefiles)
	printf "%b" "\nThese are the choices for the final CMake output:\n\n"
	cmake >> "$ROOT_DIR"/Build/CMakeTerminalOutput.txt 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "Failed to display the possible CMake generators.  Make sure CMake is installed and the directory containing the CMake binary is in the PATH variable.  Installing the 'command line links' during the Cmake installation should fix this problem.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
	User_Input_Is_Validated=false
	
	while [ $User_Input_Is_Validated == false ];
	do
		while read Line
		do 
			if [ "$Line" == Generators ];
			then
				read Line
				read Line
				
				i=0
				
				while read Line
				do
					#print the generator name and short description
					printf "%b" "$Line\n"
				done
			fi
		done < "$ROOT_DIR"/Build/CMakeTerminalOutput.txt
		
		printf "%b" "\nTo choose on of the generators listed above, type 'GENERATOR_NAME' and then press 'return', or immediately press 'return' to choose Xcode.\n\n"
		
		#get the user's choice of generator
		read Generator_Name
		
		#Xcode is the default generator, so if Generator_Name is blank then Xcode becomes the generator
		if [ -z "$Generator_Name" ];
		then
			Generator_Name="Xcode"
			User_Input_Is_Validated=true
		else
			local CMake_Output_Testing_Generator_Name=$((cmake -G "$Generator_Name") 2>&1)
			
			#check the choice of generator	
			if [ "$CMake_Output_Testing_Generator_Name" != "CMake Error: Could not create named generator $Generator_Name" ];
			then
				User_Input_Is_Validated=true
			else
				Display_Non_Fatal_Error_Message "Unrecognized Input: $Generator_Name\n\nType the name of the generator as displayed in the far-left column.  Make sure there that your choice is capitalized exactly as shown and there are no spaces before or after what you type.\n\n"
			fi
		fi
	done

	rm "$ROOT_DIR"/Build/CMakeTerminalOutput.txt
	
	printf "%b" "\n-----------------------------------------------------------------\n\n"	
}

function Get_User_Option_For_Type_Of_Build() {
	local User_Input_Is_Validated=false
	
	while [ $User_Input_Is_Validated == false ];
	do
		printf "%b" "Type 'Release' or 'Debug' to choose a build configuration.  This option only affects the libaries of the dependencies (e.g. a boost library) if the libraries are going to be built.  To guarantee that they are built, then the 'clean' option must have been chosen earlier.\n\n"
		
		read Build_Type
		
		if [ "$Build_Type" == "Release" ] || [ "$Build_Type" == "Debug" ];
		then
			User_Input_Is_Validated=true
		else
			Display_Non_Fatal_Error_Message "Unrecognized Input: $Build_Type\n\n"
		fi
	done

	printf "%b" "\n-----------------------------------------------------------------\n\n"
}

function Check_Boost_Test() {
	#before we look for the boost directory, make sure the directory where the boost directory should be actually exists
	[ -d "${ROOT_DIR}"/Source/Dependencies/Free/boost ] || { Display_Fatal_Error_Message "\n\nCould not find directory ${ROOT_DIR}/Source/Dependencies/Free/boost.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
	
	#find the right boost directory
	local Boost_Directory=$(find "${ROOT_DIR}"/Source/Dependencies/Free/boost -type d -name "boost_*" -maxdepth 1)
	
	[ -z "$Boost_Directory" ] && { Display_Fatal_Error_Message "\n\nCould not find the boost directory in ${ROOT_DIR}/Dependencies.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
	
	if [ $Clean_Dependencies == true ] || [ ! -f "$Boost_Directory"/Build/libs/libboost_unit_test_framework.a ];
	then
		printf "%b" "Cleaning and building boost_unit_test_framework...\n\n"
		
		if [ -f "$Boost_Directory"/bjam ];
		then
			cd "$Boost_Directory"
			./bjam --clean
		fi
		
		rm -f "$Boost_Directory"/b2
		rm -f "$Boost_Directory"/bjam
		rm -rf "$Boost_Directory"/bin.v2
		rm -rf "$Boost_Directory"/Build/
		rm -f "$Boost_Directory"/project-config*
		
		cd "$Boost_Directory"
		
		./bootstrap.sh 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nbootstrap.sh failed to run.  Make sure bootstrap.sh is in $Boost_Directory.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
			
		cd "$Boost_Directory"/libs/test/build 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nFailed to find the directory ${Boost_Directory}/libs/test/build.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
		
		#the default build type is debug, so if Build_Type is not defined then we go with debug
		if [ "$Build_Type" == "Release" ]
		then
			"$Boost_Directory"/bjam --libdir="$Boost_Directory"/Build/libs variant=release link=static	
		else
			"$Boost_Directory"/bjam --libdir="$Boost_Directory"/Build/libs variant=debug link=static
		fi
		
		mkdir -p "$Boost_Directory"/Build/libs
		
		for File_Name in $(find "$Boost_Directory"/bin.v2/libs/test/build -type f -name "libboost*")
		do
			cp "$File_Name" "$Boost_Directory"/Build/libs 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nFailed to copy the boost test libraries from ${Boost_Directory}/libs/test/build to ${Boost_Directory}/Build/libs/.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
		done
		
		printf "%b" "\n-----------------------------------------------------------------\n\n"
	fi
}

function Check_muParser() {
	#before we look for the muParser directory, make sure the directory where the muParser directory should be actually exists
	[ -d "${ROOT_DIR}"/Source/Dependencies/Free/muparser ] || { Display_Fatal_Error_Message "\n\nCould not find directory ${ROOT_DIR}/Source/Dependencies/Free/muparser.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
	
	#find the right muParser directory
	local muParser_Directory=$(find "$ROOT_DIR"/Source/Dependencies/Free/muparser -type d -name "muparser_*" -maxdepth 1)
	
	[ -z "$muParser_Directory" ] && { Display_Fatal_Error_Message "\n\nCould not find the muParser directory in ${ROOT_DIR}/Source/Dependencies/Free/muparser.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
	
	Found_muParser_Library=false
	
	if [ -f "$muParser_Directory"/Evolvix_Build/lib/libmuparser.a ] || [ -f "$muParser_Directory"/Evolvix_Build/lib/libmuparserd.a ];
	then
		Found_muParser_Library=true
	else
		Found_muParser_Library=false
	fi
	
	if [ $Clean_Dependencies == true ] || ! $Found_muParser_Library;
	then
		printf "%b" "Cleaning and building muParser...\n"
		
		rm -rf "$muParser_Directory"/Evolvix_Build 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\n Failed to remove the Evolvix_Build directory in ${muParser_Directory}.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
		
		mkdir "$muParser_Directory"/Evolvix_Build 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\n Failed to create a build directory in ${muParser_Directory}.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
		
		cd "$muParser_Directory"/Evolvix_Build 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nCould not find the Evolvix_Build directory in ${muParser_Directory}.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
		
		#if build type is set to Release or Debug
		if [ "$Build_Type" == "Release" ];
		then
			"$muParser_Directory"/configure --enable-shared=no --enable-samples=no --enable-debug=no 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nFailed to run ${muParser_Directory}/configure.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
		else
			../configure --enable-shared=no --enable-samples=no --enable-debug=yes 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nFailed to run ${muParser_Directory}/configure.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
		fi
		
		make 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nFailed to run make in ${muParser_Directory}.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
		
		printf "%b" "\n-----------------------------------------------------------------\n\n"
	fi	
}


function Check_IDAS(){
    #before we look for the sundials directory, make sure the directory where the sundials directory should be actually exists
    [ -d "${ROOT_DIR}"/Source/Dependencies/Free/sundials ] || { Display_Fatal_Error_Message "\n\nCould not find directory ${ROOT_DIR}/Source/Dependencies/Free/sundials Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }

    #find the right idas directory
    local IDAS_Directory=$(find "$ROOT_DIR"/Source/Dependencies/Free/sundials -type d -name "idas-*" -maxdepth 1)

    [ -z "$IDAS_Directory" ] && { Display_Fatal_Error_Message "\n\nCould not find the IDAS directory in ${ROOT_DIR}/Source/Dependencies/Free/sundials.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }

    Found_IDAS_Library=false

    if [ -f "$IDAS_Directory"/Evolvix_Build/lib/libsundials_idas.a ] || [ -f "$IDAS_Directory"/Evolvix_Build/lib/libsundials_nvecserial.a ];
    then
    Found_IDAS_Library=true
    else
    Found_IDAS_Library=false
    fi

    if [ $Clean_Dependencies == true ] || ! $Found_IDAS_Library;
    then
    printf "%b" "Cleaning and building IDAS...\n"

    rm -rf "$IDAS_Directory"/Evolvix_Build 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\n Failed to remove the Evolvix_Build directory in ${IDAS_Directory}.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }

    mkdir "$IDAS_Directory"/Evolvix_Build 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\n Failed to create a build directory in ${IDAS_Directory}.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }

    cd "$IDAS_Directory"/Evolvix_Build 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nCould not find the Evolvix_Build directory in ${IDAS_Directory}.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }

    ../configure --prefix="$IDAS_Directory"/Evolvix_Build 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nFailed to run ${IDAS_Directory}/configure.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }

    make 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nFailed to run make in ${IDAS_Directory}.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
    make install
    printf "%b" "\n-----------------------------------------------------------------\n\n"
    fi
}

function Check_ANTLR() {
	#before we look for the ANTLR directory, make sure the directory where the ANTLR directory should be actually exists
	[ -d "${ROOT_DIR}"/Source/Dependencies/Free/ANTLR_C_Library ] || { Display_Fatal_Error_Message "\n\nCould not find the directory ${ROOT_DIR}/Source/Dependencies/Free/ANTLR_C_Library.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
	
	#find the right muParser directory
	local ANTLR_Directory=$(find "$ROOT_DIR"/Source/Dependencies/Free/ANTLR_C_Library -type d -name "libantlr*" -maxdepth 1)
	
	[ -z "$ANTLR_Directory" ] && { Display_Fatal_Error_Message "\n\nCould not find the ANTLR directory in ${ROOT_DIR}/Source/Dependencies/Free/ANTLR_C_Library.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
	
	if [ $Clean_Dependencies == true ] || [ ! -f "$ANTLR_Directory"/.libs/libantlr3c.a ];
	then
		printf "%b" "Cleaning and building ANTLR...\n"
		
		cd $ANTLR_Directory 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nCould not find the ${ANTLR_Directory}.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
		
		make distclean 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Non_Fatal_Error_Message "\n\n Failed to clean the ANTLR directory.  If the directory was previously cleaned, then this error message is expected.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; }
		
		if [ "$Build_Type" == "Release" ];
		then
			"$ANTLR_Directory"/configure --disable-debuginfo --enable-shared=no --enable-static=yes --disable-antlrdebug 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nFailed to run ${ANTLR_Directory}/configure.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
		else
			"$ANTLR_Directory"/configure --enable-debuginfo --enable-shared=no --enable-static=yes --enable-antlrdebug 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nFailed to run ${ANTLR_Directory}/configure.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
		fi
		
		make 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Fatal_Error_Message "\n\nFailed to run make in ${ANTLR_DIRECTORY}.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; exit 1; }
		
		printf "%b" "\n-----------------------------------------------------------------\n\n"
	fi
}

function Run_CMake() {
	#set the default build type to debug
	if [ "$Build_Type" != "Release" ];
	then
		Build_Type="Debug"
	fi
	
	printf "%b" "The message 'CMake Warning: Manually-specified variables were not used by the project: CMAKE_BUILD_TYPE' is expected when the CMake generator is an IDE (e.g. Xcode).  The warning should not appear when generating makefiles.\n" >> "$ROOT_DIR"/Build/Error_Log.txt
	
	#already made the right directories and made sure that they exist
	
	#Run CMake for SSA_SDM
	printf "%b" "\nRunning CMake for SSA_SDM...\n"
	cd "$ROOT_DIR"/Build/Libraries/Tools/ModelAnalyzers/SSA_SDM 2>> "$ROOT_DIR"/Build/Error_Log.txt
	cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" "$ROOT_DIR"/Source/Libraries/Tools/ModelAnalyzers/SSA_SDM/Test 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Non_Fatal_Error_Message "\n\nCMake did not run properly.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; } 

	#Run CMake for ODE_CVODES
	printf "%b" "\nRunning CMake for ODE_CVODES...\n"
	cd "$ROOT_DIR"/Build/Libraries/Tools/ModelAnalyzers/ODE_CVODES 2>> "$ROOT_DIR"/Build/Error_Log.txt
	cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" "$ROOT_DIR"/Source/Libraries/Tools/ModelAnalyzers/ODE_CVODES/Test 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Non_Fatal_Error_Message "\n\nCMake did not run properly.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; }
	
	#Run CMake for Evolvix_Parser
	printf "%b" "\nRunning CMake for Evolvix_Parser...\n"
	cd "$ROOT_DIR"/Build/Libraries/Evolvix_Language/Evolvix_Parser
	cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" "$ROOT_DIR"/Source/Libraries/Evolvix_Language/Evolvix_Parser 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Non_Fatal_Error_Message "\n\nCMake did not run properly.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; }
	
	#Run CMake for TimeSeries_Counts_Manager
	printf "%b" "\nRunning CMake for TimeSeries_Counts_Manager...\n"
	cd "$ROOT_DIR"/Build/Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager
	cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" "$ROOT_DIR"/Source/Libraries/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/Test 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Non_Fatal_Error_Message "\n\nCMake did not run properly.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; }
	
	#Run CMake for SDM_TSM_Test
	printf "%b" "\nRunning CMake for the SDM and TimeSeries_Counts_Manager Integration Test...\n"
	cd "$ROOT_DIR"/Build/Libraries/Tools/Integration_Tests/SDM_TSM
	cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" "$ROOT_DIR"/Source/Libraries/Tools/Integration_Tests/SDM_TSM 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Non_Fatal_Error_Message "\n\nCMake did not run properly.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; }
	
	#Run CMake for ODE_IDAS
	printf "%b" "\nRunning CMake for ODE_IDAS...\n"
	cd "$ROOT_DIR"/Build/Libraries/Tools/ModelAnalyzers/ODE_IDAS
	cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" "$ROOT_DIR"/Source/Libraries/Tools/ModelAnalyzers/ODE_IDAS/Test 2>> "$ROOT_DIR"/Build/Error_Log.txt || { Display_Non_Fatal_Error_Message "\n\nCMake did not run properly.  Check the error log for details, which is located in ${ROOT_DIR}/Build\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt; }
	
	printf "%b" "\n-----------------------------------------------------------------\n\n"	
}

#clean the build folder
rm -rf "$ROOT_DIR"/Build || Display_Non_Fatal_Error_Message "\n\nCould not delete the Build folder.  This might prevent the script from working properly.\n\n" | tee -a "$ROOT_DIR"/Build/Error_Log.txt

Make_Build_Folder

Get_User_Option_For_Cleaning

Get_User_Option_For_CMake_Generator

#if an IDE project is generated, then the type of build must be chosen within the IDE editor
if [ "$Generator_Name" == "Unix Makefiles" ] || [ $Clean_Dependencies == true ];
then
	Get_User_Option_For_Type_Of_Build	
fi

Check_Boost_Test

Check_muParser

Check_IDAS

Check_ANTLR

Run_CMake

if [ -s "$ROOT_DIR"/Build/Error_Log.txt ]
then
	printf "%b" "Encountered errors during the build process.  Check the error log for details, which is located in ${ROOT_DIR}/Build"
	printf "%b" "\n-----------------------------------------------------------------\n\n"
fi