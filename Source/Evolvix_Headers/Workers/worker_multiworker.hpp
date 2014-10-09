///
///  @file  Worker_DAE_IDAS_Dense.hpp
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

#ifndef WORKER_DAE_IDAS_DENSE_H
#define	WORKER_DAE_IDAS_DENSE_H

#include "Evolvix_Headers/Workers/worker.hpp"
#include "Evolvix_Headers/Model_Analyzer/DAE_IDAS_Dense/dae_idas_dense.hpp"
#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/ssa_sdm.hpp"

namespace Evolvix {
    
    struct multiWorker : public Worker {
        
        multiWorker(){
            analyzers["DAE_IDAS"] = &multiWorker::createAnalyzer<Analyzers::DAE_IDAS_Dense>;
            analyzers["SSA_SDM"]  = &multiWorker::createAnalyzer<Analyzers::SSA_SDM>;
        //    analyzers["SSA_NRM"]  = &ModelInterpreter::createAnalyzer<Analyzers::SSA_NRM>;
        //    analyzers["CFD"]      = &ModelInterpreter::createAnalyzer<Analyzers::CFD>;
        }
        
        template<typename Analyzer>
        Analyzers::ModelAnalyzer_ptr createAnalyzer(){ return std::make_shared<Analyzer>();}
        
        void run() {
            
            auto task = internal_representation.getTask();
            auto analyzer = analyzers[task->simulator->name](*this);
            
            Query::EvolvixTSO tso;
            
            std::cout << "Initializing the DAE_IDAS_Dense Worker" << std::endl << std::endl;
            ELOG(INFO) << "Initializing the DAE_IDAS_Dense Worker";
            analyzer->initialize(task);
            tso.initialize(task);

            std::cout << "Starting the DAE_IDAS_Dense Worker" << std::endl << std::endl;
            ELOG(INFO) << "Starting the DAE_IDAS_Dense Worker.";
            analyzer->start(tso);
            
            std::cout << "Writing Output Files" << std::endl << std::endl;
            ELOG(INFO) << "Writing Output Files.";
            tso.dumpToDisk();
            
            ELOG(INFO) << "DAE_IDAS_Dense Worker finished.";
        }

        std::map<std::string, std::function<Analyzers::ModelAnalyzer_ptr(multiWorker&)>> analyzers;
    };
}
#endif	/* WORKER_DAE_IDAS_DENSE_H */