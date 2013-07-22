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

#used by the CMake files
#export EVOLVIX_ROOT_DIR=${EVOLVIX_ROOT_DIR}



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

function Generate_Documentation() {
    printf "%b" "Generating documentation...\n\n"
#Generate Evolvix documentation
   cd "${EVOLVIX_ROOT_DIR}/Documentation/Developer/"
   doxygen 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Non_Fatal_Error_Message "Could not generate doxygen protobuf documentation" | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
   EVOLVIX_DEVELOPER=$(pwd)

#Generate Protobuf documentation
    cd "${EVOLVIX_ROOT_DIR}/Source/Libraries/Internal_Rep/Protobuf/"
    doxygen 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Non_Fatal_Error_Message "Could not generate doxygen protobuf documentation" | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

   ln -s "Evolvix_Documentation/index.html" "${EVOLVIX_DEVELOPER}/Evolvix.html"
   ln -s "Protobuf_Documentation/index.html" "${EVOLVIX_DEVELOPER}/Protobuf.html"
    Print_Section_Divider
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

function Check_Boost_Libs() {

    local Boost_Root_Dir="${EVOLVIX_SOURCE_DEPS_DIR}/Free/boost"

	#before we look for the boost directory, make sure the directory where the boost directory should be actually exists
	[ -d "${Boost_Root_Dir}" ] || { Display_Fatal_Error_Message "Could not find directory ${Boost_Root_Dir}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
	
	#find the right boost directory
	local Boost_Directory=$(find "${Boost_Root_Dir}" -type d -name "boost_*" -maxdepth 1)
	
	[ -z "$Boost_Directory" ] && { Display_Fatal_Error_Message "Could not find the boost directory in ${EVOLVIX_SOURCE_DEPS_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

	if [ $Clean_Dependencies_Build_Dir == true ]; then

        cd "$Boost_Directory"

		if [ -f "./b2" ];
		then
			./b2 --clean 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run ./b2 --clean." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
		fi
		
		rm -f  b2 bjam project-config* 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run: rm -f b2 bjam project-config*." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
		rm -rf bin.v2 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run: rm -rf bin.v2" | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
    fi

    if [ ! -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libboost_unit_test_framework.a" ] || [ ! -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libboost_filesystem.a" ] || [ ! -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libboost_system.a" ] ; then

		printf "%b" "Building boost libs...\n\n"

        cd "$Boost_Directory"
				
		./bootstrap.sh 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "bootstrap.sh failed to run.  Make sure bootstrap.sh is in $Boost_Directory." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        mkdir -p "${EVOLVIX_BUILD_DEPS_DIR}" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to make the directory ${EVOLVIX_BUILD_DEPS_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }


        local Boost_Run_Command_Base="${Boost_Directory}/b2 install --prefix=${EVOLVIX_BUILD_DEPS_DIR} --build-dir=${EVOLVIX_BUILD_DEPS_DIR} link=static"
		#the default build type is debug, so if Build_Type is not defined then we go with debug
		if [ "$Build_Type" == "Release" ]; then
			local Boost_Run_Command="${Boost_Run_Command_Base} variant=release"
		else
			local Boost_Run_Command="${Boost_Run_Command_Base} variant=debug"
		fi


        # Boost unit test
		cd "${Boost_Directory}/libs/test/build" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to find the directory ${Boost_Directory}/libs/test/build." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        ${Boost_Run_Command} 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to build the boost test lib." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        # Boost filesystem
		cd "${Boost_Directory}/libs/filesystem/build" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to find the directory ${Boost_Directory}/libs/filesystem/build." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        ${Boost_Run_Command} 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to build the boost filesystem lib." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        # Boost system
		cd "${Boost_Directory}/libs/system/build" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to find the directory ${Boost_Directory}/libs/system/build." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        ${Boost_Run_Command} 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to build the boost filesystem lib." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

		rm -rf ${EVOLVIX_BUILD_DEPS_DIR}/boost 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to remove the directory ${EVOLVIX_BUILD_DEPS_DIR}/bin.v2 after boost install." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

		Print_Section_Divider
	fi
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
	else
		Found_muParser_Library=false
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
function Check_Protobuf() {

    local Protobuf_Root_Dir="${EVOLVIX_SOURCE_DEPS_DIR}/Free/google"

    #before we look for the Protobuf directory, make sure the directory where the Protobuf directory should be actually exists
    [ -d "$Protobuf_Root_Dir" ] || { Display_Fatal_Error_Message "Could not find directory $Protobuf_Root_Dir." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

    #find the right Protobuf directory
    local Protobuf_Version_Directory=$(find "$Protobuf_Root_Dir" -type d -name "protobuf-*" -maxdepth 1)

    [ -z "$Protobuf_Version_Directory" ] && { Display_Fatal_Error_Message "Could not find the protobuf directory in $Protobuf_Root_Dir." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

    Found_Protobuf_Library=false

    #: <<'#DISABLE_FIND_LIB_CHECK'
    shopt -s dotglob
    if [ -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libprotobuf.a" ] || [ -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libprotobuf-lite.a" ]; then
        Found_Protobuf_Library=true
    else
        Found_Protobuf_Library=false
    fi
    #DISABLE_FIND_LIB_CHECK

    if $Clean_Dependencies_Build_Dir || ! $Found_Protobuf_Library; then

        mkdir -p "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create a temp build directory in ${EVOLVIX_BUILD_DEPS_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        cd "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Could not locate ${EVOLVIX_BUILD_DEPS_DIR}/temp." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        "${Protobuf_Version_Directory}/configure" --disable-shared "--prefix=${EVOLVIX_BUILD_DEPS_DIR}" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run configure in ${EVOLVIX_BUILD_DEPS_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        printf "%b" "ToDo: Setup up debug and release version of protocol buffers"
        
        make install 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run make install in ${EVOLVIX_BUILD_DEPS_DIR}/temp." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        rm -rf "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Could not delete ${EVOLVIX_BUILD_DEPS_DIR}/temp." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        Print_Section_Divider
    fi
}


#################################################################################
function Check_Gtest() {

    local Gtest_Root_Dir="${EVOLVIX_SOURCE_DEPS_DIR}/Free/google"

    #before we look for the gtest directory, make sure the directory where the Protobuf directory should be actually exists
    [ -d "$Gtest_Root_Dir" ] || { Display_Fatal_Error_Message "Could not find directory $Gtest_Root_Dir." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

    #find the right gtest directory
    local Gtest_Version_Directory=$(find "$Gtest_Root_Dir" -type d -name "gtest-*" -maxdepth 1)

    [ -z "${Gtest_Version_Directory}" ] && { Display_Fatal_Error_Message "Could not find the gtest directory in $Gtest_Root_Dir." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

    Found_Gtest_Library=false

    #: <<'#DISABLE_FIND_LIB_CHECK'
    shopt -s dotglob
    if [ -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libgtest.a" ] || [ -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libgtest_main.a" ]; then
        Found_Gtest_Library=true
    else
        Found_Gtest_Library=false
    fi
    #DISABLE_FIND_LIB_CHECK

    if $Clean_Dependencies_Build_Dir || ! $Found_Gtest_Library; then

        mkdir -p "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create a temp build directory in ${EVOLVIX_BUILD_DEPS_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        cd "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Could not locate ${EVOLVIX_BUILD_DEPS_DIR}/temp for gtest." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        cmake "${Gtest_Version_Directory}" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run cmake in ${EVOLVIX_BUILD_DEPS_DIR} for gtest." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        make 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run make in ${EVOLVIX_BUILD_DEPS_DIR}/temp for gtest." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        cp libg* ../lib 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed copy library files in ${EVOLVIX_BUILD_DEPS_DIR}/temp to ${EVOLVIX_BUILD_DEPS_DIR}/lib/ for gtest." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        cd ..

        rm -rf "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Could not delete ${EVOLVIX_BUILD_DEPS_DIR}/temp for gtest." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        cp -r "${Gtest_Version_Directory}/include/gtest" ./include/google/ 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed copy header files to ${EVOLVIX_BUILD_DEPS_DIR}/include/google/ for gtest." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        Print_Section_Divider
    fi
}


#################################################################################
function Check_Gmock() {

    local Gmock_Root_Dir="${EVOLVIX_SOURCE_DEPS_DIR}/Free/google"

    #before we look for the gmock directory, make sure the directory where the Protobuf directory should be actually exists
    [ -d "$Gmock_Root_Dir" ] || { Display_Fatal_Error_Message "Could not find directory $Gmock_Root_Dir." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

    #find the right gmock directory
    local Gmock_Version_Directory=$(find "$Gmock_Root_Dir" -type d -name "gmock-*" -maxdepth 1)

    [ -z "${Gmock_Version_Directory}" ] && { Display_Fatal_Error_Message "Could not find the gmock directory in $Gmock_Root_Dir." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

    Found_Gmock_Library=false

    #: <<'#DISABLE_FIND_LIB_CHECK'
    shopt -s dotglob
    if [ -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libgmock.a" ] || [ -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libgmock_main.a" ]; then
        Found_Gmock_Library=true
    else
        Found_Gmock_Library=false
    fi
    #DISABLE_FIND_LIB_CHECK

    if $Clean_Dependencies_Build_Dir || ! $Found_Gmock_Library; then

        mkdir -p "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create a temp build directory in ${EVOLVIX_BUILD_DEPS_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        cd "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Could not locate ${EVOLVIX_BUILD_DEPS_DIR}/temp for gmock." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        cmake "${Gmock_Version_Directory}" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run cmake in ${EVOLVIX_BUILD_DEPS_DIR} for gmock." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        make 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run make in ${EVOLVIX_BUILD_DEPS_DIR}/temp for gmock." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        cp libg* ../lib 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed copy library files in ${EVOLVIX_BUILD_DEPS_DIR}/temp to ${EVOLVIX_BUILD_DEPS_DIR}/lib/ for gmock." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        cd ..

        rm -rf "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Could not delete ${EVOLVIX_BUILD_DEPS_DIR}/temp for gmock." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        cp -r "${Gmock_Version_Directory}/include/gmock" ./include/google/ 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed copy header files to ${EVOLVIX_BUILD_DEPS_DIR}/include/google/ for gmock." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        Print_Section_Divider
    fi
}


#################################################################################
function Check_IDAS(){

    local IDAS_Source_Root_Dir="${EVOLVIX_SOURCE_DEPS_DIR}/Free/sundials"

    #before we look for the sundials directory, make sure the directory where the sundials directory should be actually exists
    [ -d "${IDAS_Source_Root_Dir}" ] || { Display_Fatal_Error_Message "Could not find directory ${IDAS_Source_Root_Dir}" | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

    #find the right idas directory
    local IDAS_Current_Version_Dir=$(find "${IDAS_Source_Root_Dir}" -type d -name "idas-*" -maxdepth 1)

    [ -z "${IDAS_Current_Version_Dir}" ] && { Display_Fatal_Error_Message "Could not find the IDAS directory in ${IDAS_Source_Root_Dir}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

    Found_IDAS_Library=false

    if [ -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libsundials_idas.a" ] || [ -f "${EVOLVIX_BUILD_DEPS_DIR}/lib/libsundials_nvecserial.a" ]; then

        Found_IDAS_Library=true
    else
        Found_IDAS_Library=false
    fi

    if [ $Clean_Dependencies_Build_Dir == true ] || ! $Found_IDAS_Library; then

        mkdir -p "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create a temp build directory in ${EVOLVIX_BUILD_DEPS_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        cd "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Could not find the IDAS temp build directory in ${EVOLVIX_BUILD_DEPS_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        "${IDAS_Current_Version_Dir}/configure" "--prefix=${EVOLVIX_BUILD_DEPS_DIR}" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run ${IDAS_Current_Version_Dir}/configure." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        make install 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to run make install in ${EVOLVIX_BUILD_DEPS_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        rm -rf "${EVOLVIX_BUILD_DEPS_DIR}/temp" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to remove the IDAS temp build directory ${EVOLVIX_BUILD_DEPS_DIR}/temp." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }

        Print_Section_Divider
    fi
}



#################################################################################

function Move_Coordinator_External_Files(){


    # Move over the files necessary to run tests

    mkdir -p "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the Coordinator build directory in ${EVOLVIX_BUILD_COORDINATOR_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
    cp "${EVOLVIX_SOURCE_LIB_DIR}/Parser/Source/ANTLR/e.txt" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/"
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/Run_Multiple_Simulations.sh" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/"

    mkdir "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the Coordinator script directory in ${EVOLVIX_BUILD_COORDINATOR_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/scripts/TS_RScript.R" "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts"
    cp "${EVOLVIX_SOURCE_DIR}/Coordinator/Source/scripts/Run_and_Plot.sh"  "${EVOLVIX_BUILD_COORDINATOR_DIR}/Debug/scripts"
}



#################################################################################

function Run_CMake() {
	#set the default build type to debug
	if [ "$Build_Type" != "Release" ];
	then
		Build_Type="Debug"
	fi
	
	printf "%b" "The message 'CMake Warning: Manually-specified variables were not used by the project: CMAKE_BUILD_TYPE' is expected when the CMake generator is an IDE \(e.g. Xcode\).  The warning should not appear when generating makefiles.\n\n" >> "${EVOLVIX_BUILD_ERROR_LOG}"
	
	#already made the right directories and made sure that they exist

: <<'#COMMENT_SDM'
	#Run CMake for SSA_SDM
	printf "%b" "\nRunning CMake for SSA_SDM...\n"
	cd "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/SSA_SDM" 2>> "${EVOLVIX_BUILD_ERROR_LOG}"
	cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" "${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/SSA_SDM/Test" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Non_Fatal_Error_Message "CMake did not run properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; } 
#COMMENT_SDM

: <<'#COMMENT_DAE_IDAS'
  	#Run CMake for DAE_IDAS_Dense
  	printf "%b" "\nRunning CMake for DAE_IDAS_Dense...\n"
  	cd "${EVOLVIX_BUILD_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense" 2>> "${EVOLVIX_BUILD_ERROR_LOG}"
  	cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" "${EVOLVIX_SOURCE_LIB_DIR}/Model_Analyzer/DAE_IDAS_Dense/Test" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Non_Fatal_Error_Message "CMake did not run properly." | tee -a "$EVOLVIX_BUILD_ERROR_LOG"; }
#COMMENT_DAE_IDAS

#: <<'#COMMENT_INTERNAL_REP'
    #Run CMake for Interface_For_Input
  	printf "%b" "\nRunning CMake for Internal_Rep...\n"
  	cd "${EVOLVIX_BUILD_LIB_DIR}/Internal_Rep" 2>> "${EVOLVIX_BUILD_ERROR_LOG}"
  	cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" "${EVOLVIX_SOURCE_LIB_DIR}/Internal_Rep/Test" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Non_Fatal_Error_Message "CMake did not run properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; }
#COMMENT_INTERNAL_REP


: <<'#COMMENT_PARSER'
 	#Run CMake for Evolvix_Parser
 	printf "%b" "\nRunning CMake for Evolvix_Parser...\n"
 	cd "${EVOLVIX_BUILD_LIB_DIR}/Parser"
 	cmake -G "${Generator_Name}" -D CMAKE_BUILD_TYPE="${Build_Type}" "${EVOLVIX_SOURCE_LIB_DIR}/Parser/Tests" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Non_Fatal_Error_Message "CMake did not run properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; }
#COMMENT_PARSER

: <<'#COMMENT_TSM'
    #Run CMake for TimeSeries_Amounts_Manager
  	printf "%b" "\nRunning CMake for TimeSeries_Amounts_Manager...\n"
  	cd "${EVOLVIX_BUILD_LIB_DIR}/Query/TimeSeries_Amounts_Manager"
  	cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" "${EVOLVIX_SOURCE_LIB_DIR}/Query/TimeSeries_Amounts_Manager/Test" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Non_Fatal_Error_Message "CMake did not run properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; }
#COMMENT_TSM

#: <<'#COMMENT_WORKER'
     #Run CMake for Worker
     printf "%b" "\nRunning CMake for Worker...\n"
     mkdir "${EVOLVIX_BUILD_WORKERS_DIR}" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to create the Worker build directory ${EVOLVIX_BUILD_WORKERS_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
     cd "${EVOLVIX_BUILD_WORKERS_DIR}" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to cd into ${EVOLVIX_BUILD_WORKERS_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
     cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" "${EVOLVIX_SOURCE_DIR}/Worker/Test" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Non_Fatal_Error_Message "CMake did not run properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; }
#COMMENT_WORKER


#: <<'#COMMENT_COORDINATOR'
     #Run CMake for Coordinator
    printf "%b" "\nRunning CMake for Coordinator...\n"
    cd "${EVOLVIX_BUILD_COORDINATOR_DIR}" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Fatal_Error_Message "Failed to cd into ${EVOLVIX_BUILD_COORDINATOR_DIR}." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; exit 1; }
    cmake -G "$Generator_Name" -D CMAKE_BUILD_TYPE="$Build_Type" "${EVOLVIX_SOURCE_DIR}/Coordinator/Source" 2>> "${EVOLVIX_BUILD_ERROR_LOG}" || { Display_Non_Fatal_Error_Message "CMake did not run properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"; }

    Move_Coordinator_External_Files

#COMMENT_COORDINATOR

	Print_Section_Divider
}



#################################################################################

function Check_And_Build_Dependencies() {

    Check_Boost_Libs

    Check_muParser

    Check_IDAS

    Check_Protobuf

    Check_Gtest

    Check_Gmock

    Print_Section_Divider

}



#################################################################################

function Get_User_Options() {

    #check to see if the doc flag was set
    while getopts "dh" opt; do
        case $opt in
            d)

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

function Clean_Build_Dirs() {

    if $Clean_Evolvix_Build_Dir; then
        #clean just the Evolvix build folders
        rm -rf "${EVOLVIX_BUILD_DIR}" || Display_Non_Fatal_Error_Message "Could not delete the ${EVOLVIX_BUILD_DIR} folder.  This might prevent the script from working properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"
        rm -rf "${EVOLVIX_DOCUMENTATION}" || Display_Non_Fatal_Error_Message "Could not delete the ${EVOLVIX_DOCUMENTATION} folder.  This might prevent the script from working properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"
        rm -rf "${EVOLVIX_BUILD_ROOT_DIR}/CMakeFiles"
        rm -rf "${EVOLVIX_BUILD_ROOT_DIR}/CMakeScripts"
        rm -rf "${EVOLVIX_BUILD_ROOT_DIR}/Evolvix.xcodeproj"
        rm -f  "${EVOLVIX_BUILD_ROOT_DIR}/CMakeCache.txt"
        rm -f  "${EVOLVIX_BUILD_ROOT_DIR}/cmake_install.cmake"

    fi

    if $Clean_Dependencies_Build_Dir; then
        #clean just the Dependencies build folder
        rm -rf "$EVOLVIX_BUILD_DEPS_DIR" || Display_Non_Fatal_Error_Message "Could not delete the Dependencies Build folder.  This might prevent the script from working properly." | tee -a "${EVOLVIX_BUILD_ERROR_LOG}"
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
        "${EVOLVIX_BUILD_DEPS_DIR}"/bin/protoc -I="${pb_source}" --cpp_out="${pb_dest}" "${current_message}"
    done
 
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

        local Evolvix_Source_ANTLR_Dir="${EVOLVIX_SOURCE_LIB_DIR}/Parser/Source/ANTLR"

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

    Generate_Protocol_Buffer_Message_Code

    Generate_Evolvix_Cpp_Sources_From_ANTLR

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

Get_User_Options

Clean_Build_Dirs

Make_Build_Folders

Check_And_Build_Dependencies

Generate_Autogenerated_Code

Generate_Documentation

cd "${EVOLVIX_ROOT_DIR}/Build"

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





