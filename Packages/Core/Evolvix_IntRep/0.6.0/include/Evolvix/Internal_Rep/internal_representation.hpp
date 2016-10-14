///
///  @file  InternalRep::Interface_Output::Interface_Output.hpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 2013-06-17  Authors and contributors as listed in the corresponding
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

#ifndef Evolvix_internal_representation_hpp
#define Evolvix_internal_representation_hpp

#include "internal_memory.hpp"
#include "tso_interpreter.hpp"
#include "model_interpreter.hpp"
#include "simulator_interpreter.hpp"

namespace Evolvix {
    namespace Internal_Rep {
        
        struct InternalRepresentation {
            InternalRepresentation():
            symbol_memory(std::make_shared<SymbolContainer>()),
            tso_interpreter(symbol_memory),
            model_interpreter(symbol_memory){}
            
            void loadInstructions(const Protobuf::ExpressionListMemory_Message& memory){
                for(auto expressionlist : memory.expressionlist()){
                    switch(expressionlist.calling_convention()){
                        case Protobuf::EEMCC_Worker_Query:
                            for(auto expression : expressionlist.expressions()){
                                tso_interpreter.parse(expression);
                            }
                            break;
                        case Protobuf::EEMCC_Worker_Model:
                            for(auto expression : expressionlist.expressions()){
                                model_interpreter.parse(expression);
                            }
                            break;
                        case Protobuf::EEMCC_Worker_Simulator:
                            for(auto expression : expressionlist.expressions()){
                                sim_interpreter.parse(expression);
                            }
                            break;
                        default:
                            std::cout << "This Expression is not a valid Evolvix Calling Convention as determined by loadInstructions(const Protobuf::ExpressionListMemory_Message& memory) " << std::endl;
                    }
                }
            }
            
            Task_ptr getTask(){
                auto task       = std::make_shared<Task>();
                task->simulator = sim_interpreter.getSimulator();
                task->model     = model_interpreter.getModel();
                task->queries   = tso_interpreter.getQueries();
                return task;
            }
        
        private:
            SymbolContainer_ptr symbol_memory;
        
            TSOInterpreter       tso_interpreter;
            ModelInterpreter     model_interpreter;
            SimulatorInterpreter sim_interpreter;
            
            void debugParseExpression(Expression& msg){
                std::cout << "====================="  << std::endl;
                std::cout << "Parsing Expression : "  << std::endl;
                std::cout << msg.DebugString() << std::endl;
            }
        };
    }
}


#endif	/* new_interface_output_hpp */


