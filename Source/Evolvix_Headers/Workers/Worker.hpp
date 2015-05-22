///
///  @file  Worker.hpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 06/18/2013  Authors and contributors as listed in the corresponding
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
///  @todo      none
///  @bug       none
////////////////////////////////////////////////////////////////////////////////
///  @brief     Worker is a base class for the general Evolvix Worker.
///  @details   A Worker requires a Quest file and then runs some analysis.
///             To use this class, create a specific Worker that inherits from
///             this class, then write main() and Run() functions.
////////////////////////////////////////////////////////////////////////////////

#ifndef WORKER_H
#define	WORKER_H

#include <Evolvix_Headers/Workers/Worker_Exception.hpp>
#include <Evolvix_Headers/Workers/Model_Change.hpp>

#include "Evolvix_Headers/Version.hpp"
#include <Evolvix_Headers/Logger.hpp>
#include <Evolvix_Headers/Internal_Rep.hpp>

#include <fstream>
#include <sstream>
#include <type_traits>
#include <assert.h>
#include <utility>
#include <map>
#include <boost/program_options.hpp>
#include <boost/filesystem.hpp>

namespace Evolvix {
class Worker {
public:
    Worker();
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Initializes and runs the Worker.
    ///  @details   Loads the quest and command line options, then calls Worker::Run().
    ///
    virtual int execute(int argc, char* argv[]);
    
protected:
    ///  @brief     Stores the command line options with their values.
    ::boost::program_options::variables_map variables_map;
    
    ///  @brief     Describes the non-positional command line options.
    ::boost::program_options::options_description Opts_Desc;
    
    ///  @brief     Describes the positional command line options.
    ::boost::program_options::positional_options_description Pos_Opts_Desc;
    
    ///  @brief     Internal representation containing the Quest info.
    ::Evolvix::Internal_Rep::InternalRepresentation  internal_representation;
    
    ///  @brief     Flag for not actually running the analyzer
    bool mock_run;

private:
    typedef std::vector<Model_Change> Changes_vec_t;
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Sets all of the command line options.
    ///  @throws    Worker_Exception
    ///
    void Set_Opts(int argc, char* argv[]);
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Sets the basic command line options.
    ///  @throws    std::exception if the command line options are invalid.
    ///
    void Define_Basic_Opts(int argc, char* argv[]);
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @return    True if the --help option was used. False otherwise.
    ///
    virtual bool Help_Opt_Used() const {
        return variables_map.count("Help") > 0; //returns true if --Help option used
    }
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @return    True if the --Mock_Run option was used. False otherwise.
    ///
    bool Mock_Opt_Used() const {
        return variables_map.count("Mock_Run") > 0; //returns true if --Mock_Run option used
    }
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Loads the quest specified by Quest_Path.
    ///  @details   If no path is specified via the command line, the Quest_Path
    ///             is set to Default_Quest.Evolvix.epb.
    ///  @throws    Worker_Exception if the Quest is not successfuly loaded.
    ///
    void loadQuest();
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @return    std::string containing the Quest_Path
    ///  @throws    Worker_Exception if the Quest_Path is invalid.
    ///
    std::string getQuestPath();
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Applies changes to the model, which are specified via the
    ///             command line or the Evolvix_Config.txt file.
    ///  @throws    Worker_Exception if an invalid Model_Change is found.
    ///
    void Apply_Model_Changes();
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Checks to see if there are multiple requested changes
    ///             for a single parameter and just gives warning if yes.
    ///
    void Warn_If_Duplicates(const std::vector<Model_Change>& Changes_rpar) const;

    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Checks if any unknown parameters were introduced on the
    ///             command line for model changes and gives warning if yes.
    ///
    void Warn_If_New_Parameters(const std::vector<Model_Change>& Changes_rpar);
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Runs the Worker.
    ///  @details   Implemented by subclasses of the Worker class.
    ///  @throws    Worker_Exception
    ///
    virtual void run();
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Read an Evolvix quest file in
    ///  @throws    Evolvix::Worker_Exception if the read operation fails.
    ///
    Internal_Rep::Protobuf::Quest* openQuestProtobufFile(std::string quest_path){
        auto quest_proto = new Internal_Rep::Protobuf::Quest;
        std::ifstream quest_stream(quest_path.c_str(), std::ios::in | std::ios::binary);
        if(!quest_proto->ParseFromIstream(&quest_stream)) {
            throw Worker_Exception("Failed to parse Quest file in the Worker.");
        }
        return quest_proto;
    }
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Prints the help message.
    ///
    void Print_Help_Message()
    {
        std::stringstream Detailed_Version_String;
        Detailed_Version_String << std::endl << "This is the Evolvix Worker version " << EVOLVIX_VERSION_DISPLAY;
        if (EVOLVIX_VERSION_MERGE != EVOLVIX_PUBLIC_RELEASE_MERGE_VALUE) {
            Detailed_Version_String << std::endl << std::endl;
            Detailed_Version_String << "  Based most recently on commit: " << EVOLVIX_GIT_SHA1_RECENT << std::endl;
            Detailed_Version_String << "  While working on branch:       " << EVOLVIX_GIT_BRANCH_RECENT << std::endl;
            Detailed_Version_String << "  This binary was compiled by:   " << EVOLVIX_GIT_USER_NAME;
        }
        
        std::cout << Detailed_Version_String.str() << std::endl << std::endl;
        
        std::cout << "Usage:  Worker_MultiWorker [Quest_File] [options]"
        << std::endl << std::endl
        << Opts_Desc << std::endl;
    }
};
}

////////////////////////////////////////////////////////////////////////////////
///  @brief     Runs a Worker and gives it an Evolvix Quest file.
///  @param     String which points to an Evolvix Quest file.
///  @return    0 if successful, 1 if not successful
///
int main(int argc, char* argv[]);


#endif	/* WORKER_H */
