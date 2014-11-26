///
///  @file  SystemInitializer.hpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 08/09/2014  Authors and contributors as listed in the corresponding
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

#ifndef EVOLVIX_SYSTEMINITIALIZER_H
#define	EVOLVIX_SYSTEMINITIALIZER_H

#ifndef _WIN32
#include <unistd.h>
#else
#include <WinSock2.h>
#include <Windows.h>
#endif

#include "Evolvix_Headers/Evolvix.hpp"
#include "Evolvix_Headers/System_Initializer/si_exception.hpp"
#include "Evolvix_Headers/commandline_ui.hpp"

namespace BFS = ::boost::filesystem;


////////////////////////////////////////////////////////////////////////////////
///  @brief   <#ToDo_brief_description#>
///  @details <#ToDo_detailed_description#>
///  @sa      <#ToDo_see_also_name#>
////////////////////////////////////////////////////////////////////////////////
namespace Evolvix {
    class SystemInitializer {
    public:
        
        SystemInitializer();                                ///<  @brief     The default constructor.  This generally shouldn't be used.
        SystemInitializer(int argc, char* argv[]);          ///<  @brief     The constructor that should most typically be used. Populates program options during construction.
		~SystemInitializer();                               ///<  @brief     Default destructor

        void Initialize_Options(int argc, char* argv[]);    ///<  @brief     Used to initialize if not done during construction
        void Execute_And_Monitor();                         ///<  @brief     Based on the configuration, run the appropriate functionality
        void Shutdown();                                    ///<  @brief     Default destructor

    protected:
        
        ::boost::program_options::options_description Opts_Desc;                ///<  @brief     Describes the non-positional command line options.
        ::boost::program_options::positional_options_description Pos_Opts_Desc; ///<  @brief     Describes the positional command line options.
        ::boost::program_options::variables_map Var_Map;                        ///<  @brief     Stores the command line options with their values.
        
private:
        void Define_Basic_Opts(int argc, char* argv[]);     ///<  @brief     Describe the command line options
        bool Help_Opt_Used() const;                         ///<  @brief     Determines if the help command was passed on the command line
        void Load_Configuration_Files();                    ///<  @brief     Pull in configuration settings from config files.
        BFS::path Application_File_Path;
    };
}
#endif	/* EVOLVIX_SYSTEMINITIALIZER_H */
