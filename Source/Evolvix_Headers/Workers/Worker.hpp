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

#include <Evolvix_Headers/Internal_Rep.hpp>
#include <Evolvix_Headers/Logger.hpp>
#include <Evolvix_Headers/Workers/Worker_Exception.hpp>
#include <Evolvix_Headers/Workers/Model_Change.hpp>

#include <fstream>
#include <sstream>
#include <type_traits>
#include <assert.h>
#include <utility>
#include <map>

#include <boost/program_options.hpp>
#include <boost/filesystem.hpp>
#include <boost/lexical_cast.hpp>

namespace Evolvix {
class Worker {
public:
    Worker();
    
    virtual ~Worker();

    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Initializes and runs the Worker.
    ///  @details   Loads the quest and command line options, then calls Worker::Run().
    ///
    virtual int Initialize_And_Run(int argc, char* argv[]);
    
protected:
    ///  @brief     Stores the command line options with their values.
    ::boost::program_options::variables_map Var_Map;
    
    ///  @brief     Describes the non-positional command line options.
    ::boost::program_options::options_description Opts_Desc;
    
    ///  @brief     Describes the positional command line options.
    ::boost::program_options::positional_options_description Pos_Opts_Desc;
    
    ///  @brief     Internal representation containing the Quest info.
    ::Evolvix::Internal_Rep::Interface_Output Int_Rep;
    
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
    ///  @brief     Sets the extra command line options.
    ///  @throws    std::exception if the command line options are invalid.
    ///
    virtual void Define_Extra_Opts(int argc, char* argv[]);
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @return    True if the --help option was used. False otherwise.
    ///
    virtual bool Help_Opt_Used() const;
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Loads the quest specified by Quest_Path.
    ///  @details   If no path is specified via the command line, the Quest_Path
    ///             is set to Default_Quest.Evolvix.epb.
    ///  @throws    Worker_Exception if the Quest is not successfuly loaded.
    ///
    virtual void Load_Quest();
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @return    std::string containing the Quest_Path
    ///  @throws    Worker_Exception if the Quest_Path is invalid.
    ///
    std::string Get_Quest_Path();
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Applies changes to the model, which are specified via the
    ///             command line or the Evolvix_Config.txt file.
    ///  @throws    Worker_Exception if an invalid Model_Change is found.
    ///
    void Apply_Model_Changes();
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Applies changes to the model, which are specified via the
    ///             command line or the Evolvix_Config.txt file.
    ///  @throws    Worker_Exception if an invalid Model_Change is found.
    ///
    void Warn_If_Duplicates(const std::vector<Model_Change>& Changes_rpar) const;
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Runs the Worker.
    ///  @details   Implemented by subclasses of the Worker class.
    ///  @throws    Worker_Exception
    ///
    virtual void Run();
};
}

////////////////////////////////////////////////////////////////////////////////
///  @brief     Runs a Worker and gives it an Evolvix Quest file.
///  @param     String which points to an Evolvix Quest file.
///  @return    0 if successful, 1 if not successful
///
int main(int argc, char* argv[]);
/*!!!!!!!!!!!!
 
Subclasses' main functions should look like
 
int main(int argc, char* argv[]) {
   WORKER_TYPE myWorker(argc, argv);
   myWorker.Initialize_And_Run();
}
 
!!!!!!!!!!!!!!*/


#endif	/* WORKER_H */