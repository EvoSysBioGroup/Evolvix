#!/bin/bash


# Here Doc Hack - For block commenting, use the here doc hack.  It makes code review and merging a lot easier.
# Here's an example, with it's own documentation:

: <<'#A_UNIQUE_STRING_THAT_ENDS_THE_COMMENT_BLOCK'

This is a comment.  And here are a few things you might want to know about this comment style.
The string in quotes on the first line doesn't actually need to be unique. It only needs to be unique *and* on a single
line by itself to end the comment block.  Technically this is a here doc block that is being sent nowhere...

Make sure you use ' single quotes around the terminating string, or bad things could happen, like it won't work and
the code will execute.

You can add a # sign to the start of the ending string in order for the ending to always be a comment, regardless
of whether or not the here doc block is active.  That way, you can leave the here doc block in the code and just
add or remove a single # sign in front of the first line to switch the comment on or off, like this:

This is an active block and the script code will not be executed:
: <<'#ENDING_LINE_ALWAYS_COMMENTED'
<Inactivated script code>
#ENDING_LINE_ALWAYS_COMMENTED

This is an inactive block and the script code will be executed like usual:
#: <<'#ENDING_LINE_ALWAYS_COMMENTED'
<Active script code>
#ENDING_LINE_ALWAYS_COMMENTED

#A_UNIQUE_STRING_THAT_ENDS_THE_COMMENT_BLOCK


#Store the full path to the directory
#need to add code to make sure that the script is running from the right spot
EVOLVIX_ROOT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )/.."

# Store the often used paths in global variable so they are easy to change in a single location.
# Source Dirs
EVOLVIX_SOURCE_DIR="${EVOLVIX_ROOT_DIR}/Source"
EVOLVIX_SOURCE_LIB_DIR="${EVOLVIX_SOURCE_DIR}/Libraries"
EVOLVIX_SOURCE_DEPS_DIR="${EVOLVIX_SOURCE_DIR}/Dependencies"


# Build Dirs
EVOLVIX_BUILD_ROOT_DIR="${EVOLVIX_ROOT_DIR}/Build"
EVOLVIX_BUILD_DIR="${EVOLVIX_BUILD_ROOT_DIR}/Evolvix"
EVOLVIX_BUILD_LIB_DIR="${EVOLVIX_BUILD_DIR}/Libraries"
EVOLVIX_BUILD_DEPS_DIR="${EVOLVIX_BUILD_ROOT_DIR}/Dependencies"
EVOLVIX_BUILD_ERROR_LOG="${EVOLVIX_BUILD_ROOT_DIR}/Error_Log.txt"

EVOLVIX_DOCUMENTATION="${EVOLVIX_BUILD_ROOT_DIR}/Documentation"

EVOLVIX_BUILD_WORKERS_DIR="${EVOLVIX_BUILD_DIR}/Worker"
EVOLVIX_BUILD_COORDINATOR_DIR="${EVOLVIX_BUILD_DIR}/Coordinator"



#################################################################################

function Print_Section_Divider() {
# Takes 0 to 3 args.
#  if 0, use default vals
#  if 1, arg1 is the number of trailing newlines
#  if 2, arg1 is the number of leading newlines, arg2 is trailing newlines
#  if 3, arg1 is the number of leading newlines, arg2 is length of dashes, arg3 is trailing newlines
#  if >3 then just use defaults

    local leading_newline=1
    local num_dashes=80
    local trailing_newline=2

    if [ $# -eq 1 ]; then
        trailing_newline=$1

    elif [ $# -eq 2 ]; then
        leading_newline=$1
        trailing_newline=$2

    elif [ $# -eq 3 ]; then
        leading_newline=$1
        num_dashes=$2
        trailing_newline=$3
    fi

    for iterator in $(jot $leading_newline); do
        printf "%b" "\n"
    done

    for iterator in $(jot $num_dashes); do
        printf "%b" "-"
    done

    for iterator in $(jot $trailing_newline); do
        printf "%b" "\n"
    done

}



#################################################################################

function Display_Non_Fatal_Error_Message() {
	Print_Section_Divider
	printf "%b" "[NON_FATAL_ERROR] ${1}\nCheck the error and warning log for details, which is located at ${EVOLVIX_BUILD_ERROR_LOG}\n\n"
}



#################################################################################

function Display_Fatal_Error_Message() {
	Print_Section_Divider
	printf "%b" "[FATAL_ERROR] ${1}\nCheck the error log for details, which is located at ${EVOLVIX_BUILD_ERROR_LOG}\n\n"
}



#################################################################################

Make_Build_Folders() {
	mkdir -p "$EVOLVIX_BUILD_DIR" || { Display_Fatal_Error_Message "\n\nUnable to create the directory '${EVOLVIX_BUILD_DIR}'." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

	{
        mkdir -p "${EVOLVIX_BUILD_DEPS_DIR}"
        mkdir -p "${EVOLVIX_DOCUMENTATION}"

		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Internal_Rep
		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Model_Analyzer/DAE_IDAS_Dense
		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Model_Analyzer/SSA_SDM
		
		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Parser
		
		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Query/TimeSeries_Amounts_Manager
		
		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Tool
		
		mkdir -p "${EVOLVIX_BUILD_LIB_DIR}"/Transformer

	} 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the directory structure in the build folder located at ${EVOLVIX_BUILD_ROOT_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
}



#################################################################################

function Get_User_Option_For_CMake_Generator() {

    EVOLVIX_CMAKE_TERMINAL="${EVOLVIX_BUILD_ROOT_DIR}/CMakeTerminalOutput.txt"

	#Ask the user what kind of CMake output they would like (e.g. Xcode projects or makefiles)
	printf "%b" "\nThese are the choices for the final CMake output:\n\n"
	cmake > "${EVOLVIX_CMAKE_TERMINAL}" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to display the possible CMake generators.  Make sure CMake is installed and the directory containing the CMake binary is in the PATH variable.  Installing the 'command line links' during the Cmake installation should fix this problem." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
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
		done < "${EVOLVIX_CMAKE_TERMINAL}"
		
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
				Display_Non_Fatal_Error_Message "Unrecognized Input: $Generator_Name\n\nType the name of the generator as displayed in the far-left column.  Make sure there that your choice is capitalized exactly as shown and there are no spaces before or after what you type."
			fi
		fi
	done

	rm "${EVOLVIX_CMAKE_TERMINAL}"
	
	Print_Section_Divider	
}



#################################################################################

function Get_User_Option_For_Type_Of_Build() {

	# Prompt the user for the build configuration they want to use
    printf "%b" "Choose a build configuration.  This option only affects the libaries of the dependencies \(e.g. a boost library\) if the libraries are going to be built.  To guarantee that they are built, either clean all or clean dependencies must have been chosen earlier.\n\n"
    printf "%b" "1) Debug (Default)\n"
    printf "%b" "2) Release\n\n"

    while true; do
        read -p "Please type a number on the list and press Enter: " build_response
        case ${build_response} in
            1|Debug|debug|"" )  Build_Type="Debug";   break;;
            2|Release|release ) Build_Type="Release"; break;;
            * )                 printf "%b" "Invalid Selection.  Please try again.\n";;
        esac
    done

	Print_Section_Divider
}



#################################################################################
function Check_muParser() {

    local muParser_Root_Src_Dir="${EVOLVIX_SOURCE_DEPS_DIR}/Free/muparser"

	#before we look for the muParser directory, make sure the directory where the muParser directory should be actually exists
	[ -d "${muParser_Root_Src_Dir}" ] || { Display_Fatal_Error_Message "Could not find directory ${muParser_Root_Src_Dir}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
	
	#find the right muParser directory
	local muParser_Directory=$(find "$muParser_Root_Src_Dir" -type d -name "muparser_*" -maxdepth 1)
	
	[ -z "$muParser_Directory" ] && { Display_Fatal_Error_Message "Could not find the muParser directory in ${muParser_Root_Src_Dir}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
	
	Found_muParser_Library=false
	
	if [ -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libmuparser.a" ] || [ -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libmuparserd.a" ];
	then
		Found_muParser_Library=true
	fi
	
	if [ $Clean_Dependencies_Build_Dir == true ] || ! $Found_muParser_Library;
	then

		mkdir -p "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the muParser temp build directory in ${EVOLVIX_BUILD_DEPS_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
		
		cd "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Could not find the muParser temp build dir: ${EVOLVIX_BUILD_DEPS_DIR}/temp." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        muParser_Cmd_Line="$muParser_Directory/configure --prefix=${EVOLVIX_BUILD_DEPS_DIR} --enable-shared=no --enable-samples=no"

		#if build type is set to Release or Debug
		if [ "$Build_Type" == "Release" ];
		then
			${muParser_Cmd_Line} --enable-debug=no 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run ${muParser_Directory}/configure." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
		else
			${muParser_Cmd_Line} --enable-debug=yes 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run ${muParser_Directory}/configure." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
		fi

		make install 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run make in ${muParser_Directory}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
		
		rm -rf "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to delete the muParser temp build directory ${EVOLVIX_BUILD_DEPS_DIR}/temp." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        mkdir -p "${EVOLVIX_BUILD_DEPS_DIR}/include/muParser"
        mv "${EVOLVIX_BUILD_DEPS_DIR}/include/"muParser*.h "${EVOLVIX_BUILD_DEPS_DIR}/include/muParser"
		
		Print_Section_Divider
	fi	
}


#################################################################################

function Move_Coordinator_External_Files(){


    # Move over the files necessary to run tests

    mkdir -p "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the Coordinator build directory in ${EVOLVIX_BUILD_COORDINATOR_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
    cp "${EVOLVIX_SOURCE_LIB_DIR}/Parser/Source/e.txt" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/"
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/Run_Multiple_Simulations.sh" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/"

    mkdir "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the Coordinator script directory in ${EVOLVIX_BUILD_COORDINATOR_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/scripts/TS_RScript.R" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts"
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/scripts/Run_and_Plot.sh"  "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts"
}


#################################################################################

function Check_And_Build_Dependencies() {

    Check_muParser

    Print_Section_Divider

}



#################################################################################

function Get_User_Options() {

    Get_User_Option_For_Cleaning

    Get_User_Option_For_CMake_Generator

    #if an IDE project is generated, then the type of build must be chosen within the IDE editor
    if [ "$Generator_Name" == "Unix Makefiles" ] || ${Clean_Dependencies_Build_Dir} || [ ! -d "${EVOLVIX_BUILD_DEPS_DIR}" ] ;
    then
        Get_User_Option_For_Type_Of_Build
    fi

}




#################################################################################
#################################################################################
#################################################################################
#
#   Main code of the shell script starts here
#


# Make sure the root build dir is created so we have someplace to store the logs
mkdir -p "${EVOLVIX_BUILD_ROOT_DIR}" || { Display_Fatal_Error_Message "Could not create the Build folder.  This will prevent the script from working properly."; exit 1; }

# Clear out the error log
printf "%s" "" > "${EVOLVIX_BUILD_ERROR_LOG}"

#Get_User_Options

Clean_Evolvix_Build_Dir=false
Clean_Dependencies_Build_Dir=false

Make_Build_Folders

Build_Type="Debug"
Check_And_Build_Dependencies

cd "${EVOLVIX_ROOT_DIR}/Build"

Generator_Name="Xcode"
if [ ${Generator_Name} == "Unix Makefiles" ]; then
    cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" ../CMake/
else
    cmake -G "$Generator_Name" ../CMake/
fi

Move_Coordinator_External_Files

if [ -s "${EVOLVIX_BUILD_ERROR_LOG}" ];
then
    printf "%b" "Encountered errors during the build process."
    Print_Section_Divider
fi





