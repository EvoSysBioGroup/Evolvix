///
///  @file parser.cpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 6/26/13  Authors and contributors as listed in the corresponding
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

#include "parser.hpp"

using namespace EvolvixANTLR;

Evolvix::Parser::Parser() {}

Evolvix::Parser::~Parser() {}

std::unique_ptr<AST> Evolvix::Parser::parse(const std::string& source) {
    EvolvixLexer::InputStreamType input((ANTLR_UINT8*)source.c_str(),
                                        ANTLR_ENC_8BIT,
                                        source.size(),
                                        nullptr);
    EvolvixLexer lexer(&input);
    if (lexer.getNumberOfSyntaxErrors() > 0) {
        throw std::runtime_error("Parsing failed.");
    }

    EvolvixParser::TokenStreamType token_stream(ANTLR_SIZE_HINT,
                                                lexer.get_tokSource());
    EvolvixParser parser(&token_stream);
    AST* ast;
    try {
        ast = parser.quest();
    } catch (std::runtime_error e) {
        std::stringstream stream;
        stream << "Parsing failed. Details:" << std::endl << '\t' << e.what();
        throw std::runtime_error(stream.str().c_str());
    }
    if (parser.getNumberOfSyntaxErrors() > 0 || ast == nullptr) {
        throw std::runtime_error("Parsing failed.");
    }

    return std::unique_ptr<AST>(ast);
}

