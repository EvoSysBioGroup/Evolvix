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
///  @todo      <#ToDo_here#>
///  @bug       <#ToDo_here#>
////////////////////////////////////////////////////////////////////////////////
///  @brief     <#ToDo_brief_description#>
///  @details   <#ToDo_detailed_description#>
////////////////////////////////////////////////////////////////////////////////

#ifndef WORKER_H
#define	WORKER_H

#include <Evolvix_Headers/Internal_Rep.hpp>
#include <Evolvix_Headers/Logger.hpp>
#include <Evolvix_Headers/Workers/Worker_Exception.hpp>

#include <fstream>
#include <sstream>

#include <boost/program_options.hpp>
#include <boost/filesystem.hpp>

namespace Evolvix {
class Worker {
public:
    Worker();
    
    Worker(int argc, char* argv[]);
    
    virtual ~Worker();
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @return    True if the --help option was used. False otherwise.
    ///
    bool Help_Opt_Used() const;
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Loads the quest specified by Quest_Path.
    ///  @details   The Quest_Path is set to Default_Quest.Evolvix.epb is no
    ///             path is specified via the command line.
    ///  @throws    Worker_Exception if the Quest is not successfuly loaded.
    ///
    void Load_Quest();
    
    /// \todo Change when Internal_Rep class exists.
    /// \todo write documentation
    void Start(const Evolvix::Internal_Rep::Interface_Output& IntRep_rpar);

private:
    ::boost::program_options::variables_map Var_Map;
    
    ::boost::program_options::options_description Opts_Desc;
    
    ::boost::program_options::positional_options_description Pos_Opts_Desc;
    
    std::string Quest_Path;
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Processes the command line options.
    ///  @return    boost::program_options::variables_map containing the option data.
    ///
    void Set_Opts(int argc, char* argv[]);
    
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     Sets the Quest_Path, which is based on the command line options.
    ///  @details   The Quest_Path is set to Default_Quest.Evolvix.epb is no
    ///             path is specified via the command line.
    ///  @throws    Worker_Exception if the Quest_Path is invalid.
    ///
    void Set_Quest_Path();

};
}

////////////////////////////////////////////////////////////////////////////////
///  @brief     Runs a Worker and gives it an Evolvix Quest file.
///  @param     String which points to an Evolvix Quest file.
///  @return    0 if successful, 1 if not successful
///
int main(int argc, char* argv[]);

#endif	/* WORKER_H */