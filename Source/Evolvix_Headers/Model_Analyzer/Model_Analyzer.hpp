///
///  @file  Model_Analyzer.hpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 6/20/13  Authors and contributors as listed in the corresponding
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
///  @brief     Model_Analyzer is the base class of all Model Analyzers (e.g. SDM).
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#ifndef model_analyzer_hpp
#define model_analyzer_hpp

#include <Evolvix_Headers/internal_rep.hpp>
#include "Evolvix_Headers/Tool/transformer.hpp"
#include "Evolvix_Headers/Tool/lexical_cast.hpp"
#include "Evolvix_Headers/Tool/nCr.hpp"

#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/timeseries_values_observer.hpp"


namespace Evolvix {
    namespace Analyzers {
        class ModelAnalyzer {
        public:
            /** The destructors of the specific results generators are not expected to do anything besides perform the normal clean-up duties of a destructor (e.g. releasing memory).  Most of the
             clean-up work should be done by the Finalize() method.  If there is any memory that needs to be released, the destructor should take responsibility for it, because Finalize()
             may not necessarily be called if any errors arise.
             @sa Model_Analyzer::Finalize()
             */
            virtual void initialize(Task_ptr) = 0;
            
            /** Start() is the major method of a results generator.  Besides doing the main work of a results generator, it should also support some other functionalities.  The caller should be able to
             pause the method by setting PauseFlag, which Start() routinely checks.  If Start() sees that PauseFlag has been set, then it immediately calls PrepareForPause().  After
             PrepareForPause() completes, Start() returns and hands control back to the method that called it.  After pausing Start(), the caller should be able to resume analysis from
             where it left off.  Start() is not expected to "clean up" after it finishes, because that is the job of Finalize().
             @param EvolvixTSO&
             */
            virtual void start(Evolvix::Query::EvolvixTSO&) = 0;
        };
        
        typedef std::shared_ptr<ModelAnalyzer> ModelAnalyzer_ptr;
    }
}

    #endif
