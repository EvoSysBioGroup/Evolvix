#!/bin/bash


#Store the full path to the directory
#need to add code to make sure that the script is running from the right spot
EVOLVIX_ROOT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
EVOLVIX_BUILD_ROOT_DIR="${EVOLVIX_ROOT_DIR}/Build"
EVOLVIX_BUILD_DEPS_DIR="${EVOLVIX_BUILD_ROOT_DIR}/Dependencies"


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

function Get_User_Option_For_Cleaning() {

    Print_Section_Divider

    Clean_Evolvix_Build_Dir=false
    Clean_Dependencies_Build_Dir=false

	#Ask the user what, if anything, they want to clean
	printf "%b" "Type the number of the cleaning option you prefer and press 'Enter' or type 'Enter to select the default option.\n\n"
    printf "%b" "1) All\n"
    printf "%b" "2) Evolvix (default)\n"
    printf "%b" "3) Dependencies\n"
    printf "%b" "4) Nothing\n"

    while true; do
        read -p "Please type a number on the list and press Enter: " clean_response
        case ${clean_response} in
            1|All )           Clean_Evolvix_Build_Dir=true;      Clean_Dependencies_Build_Dir=true; break;;
            2|Evolvix|"" )    Clean_Evolvix_Build_Dir=true;      break;;
            3|Dependencies )  Clean_Dependencies_Build_Dir=true; break;;
            4|Nothing )       break;;
            * )               printf "%b" "***Invalid Selection.  Please try again.\n\n";;
        esac
    done
	
	Print_Section_Divider
}



#################################################################################

function Get_User_Option_For_CMake_Generator() {

    EVOLVIX_CMAKE_TERMINAL="${EVOLVIX_BUILD_ROOT_DIR}/CMakeTerminalOutput.txt"

	#Ask the user what kind of CMake output they would like (e.g. Xcode projects or makefiles)
	printf "%b" "\nThese are the choices for the final CMake output:\n\n"
	cmake > "${EVOLVIX_CMAKE_TERMINAL}"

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

function Get_User_Options() {

    #check to see if the doc flag was set
    while getopts "dh" opt; do
        case $opt in
            d)
                #Need to be able to call doxygen from terminal
                Generate_Documentation
                ;;
            \?)
                Display_Fatal_Error_Message "Invalid option: -$OPTARG" | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1
                ;;
        esac
    done

    Get_User_Option_For_Cleaning

    Get_User_Option_For_CMake_Generator

    #if an IDE project is generated, then the type of build must be chosen within the IDE editor
    if [ "$Generator_Name" == "Unix Makefiles" ] || ${Clean_Dependencies_Build_Dir} || [ ! -d "${EVOLVIX_BUILD_DEPS_DIR}" ] ;
    then
        Get_User_Option_For_Type_Of_Build
    fi

}


#################################################################################

function Generate_Protocol_Buffer_Message_Code() {

    local pb_source="${EVOLVIX_SOURCE_LIB_DIR}/Internal_Rep/Protobuf"
    local pb_dest="${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep/Protobuf"

    mkdir -p "${pb_dest}"

    for current_message in "${pb_source}"/*.proto; do
        printf "%b" "Processing protobuf file: ${current_message}\n"
        printf "%b" "Output Dir: ${pb_dest}\n"
        "${Protobuf_Build_Dir}"/bin/protoc -I="${pb_source}" --cpp_out="${pb_dest}" "${current_message}"
    done
 
}



#################################################################################

function Clean_Build_Dirs() {

    if $Clean_Evolvix_Build_Dir; then
        #clean just the Evolvix build folders
        rm -rf "${EVOLVIX_BUILD_LIB_DIR}" || Display_Non_Fatal_Error_Message "Could not delete the ${EVOLVIX_BUILD_ROOT_DIR}/Libraries folder.  This might prevent the script from working properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"
        rm -rf "${EVOLVIX_DOCUMENTATION}" || Display_Non_Fatal_Error_Message "Could not delete the ${EVOLVIX_DOCUMENTATION} folder.  This might prevent the script from working properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"
        rm -rf "${EVOLVIX_BUILD_WORKERS_DIR}" || Display_Non_Fatal_Error_Message "Could not delete the ${EVOLVIX_BUILD_WORKERS_DIR} folder.  This might prevent the script from working properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"
        rm -rf "${EVOLVIX_BUILD_COORDINATOR_DIR}" || Display_Non_Fatal_Error_Message "Could not delete the ${EVOLVIX_BUILD_COORDINATOR_DIR} folder.  This might prevent the script from working properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"
    fi

    if $Clean_Dependencies_Build_Dir; then
        #clean just the Dependencies build folder
        rm -rf "$EVOLVIX_BUILD_DEPS_DIR" || Display_Non_Fatal_Error_Message "Could not delete the Dependencies Build folder.  This might prevent the script from working properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"
    fi

}


#################################################################################

function Generate_Evolvix_Cpp_Sources_From_ANTLR() {

    if type -p java; then
        java_exe=java
    elif [[ -n "$JAVA_HOME" ]] && [[ -x "$JAVA_HOME/bin/java" ]];  then
        java_exe="$JAVA_HOME/bin/java"
    else
        java_exe=""
    fi

    # Java needs a valid CWD, so just to be safe make sure we're in a valid directory
    # An error occurs when the CWD is rm'ed without cd'ing out first, like when building in the dependencies
    cd "${EVOLVIX_BUILD_ROOT_DIR}"

    if [ ! $java_exe == "" ]; then
        #Generate_Language_Headers_Using_ANTLRWorks
        ANTLR_OPTIONS="  -report -verbose  "  # other potential options:  -debug

        echo -e "Attempting to compile the C++ sources for the ANTLR lexer and parser for the Evolvix grammar.\n"
        echo -e "Using the following ANTLR options:    "${ANTLR_OPTIONS}" \n"

        local Evolvix_Source_ANTLR_Dir="${EVOLVIX_SOURCE_LIB_DIR}/Parser/ANTLR"

        local Generate_Evolvix_Language_Files="java -jar ${EVOLVIX_SOURCE_DEPS_DIR}/Free/ANTLR/antlr3-latest-version.jar -o ${EVOLVIX_BUILD_LIB_DIR}/Parser  ${ANTLR_OPTIONS} ${Evolvix_Source_ANTLR_Dir}/Evolvix_Language_Definition_ANTLR.g"

        ${Generate_Evolvix_Language_Files}

        cp "${Evolvix_Source_ANTLR_Dir}/e.txt" "${EVOLVIX_BUILD_LIB_DIR}/Parser/"

        echo -e "\n\nIf you just want to regenerate the parser code without running the whole build script, copy and past the following lines in a terminal window:   \n"
        echo -e ${Generate_Evolvix_Language_Files}

    else
        printf "%b" "java was not found on this system, skipping building the parser headers"
    fi

}


#################################################################################

function Generate_Autogenerated_Code() {

    #Generate_Protocol_Buffer_Message_Code

    #Generate_Evolvix_Cpp_Sources_From_ANTLR

	Print_Section_Divider

}




#################################################################################
#################################################################################
#################################################################################
#
#   Main code of the shell script starts here
#
#################################################################################
#################################################################################

rm -rf "${EVOLVIX_BUILD_ROOT_DIR}"

# Make sure the root build dir is created so we have someplace to store the logs
mkdir -p "${EVOLVIX_BUILD_ROOT_DIR}" || { Display_Fatal_Error_Message "Could not create the Build folder.  This will prevent the script from working properly."; exit 1; }

Get_User_Options

Clean_Build_Dirs

Generate_Autogenerated_Code

cd "${EVOLVIX_ROOT_DIR}/Build"

if [ ${Generator_Name} == "Unix Makefiles" ]; then
    cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" ../CMake/
else
    cmake -G "$Generator_Name" ../CMake/
fi



