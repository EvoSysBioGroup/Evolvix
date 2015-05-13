///
///  @file main.cpp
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

#include <iostream>
#include <string>

#include "interpreter.hpp"
#include "memory.hpp"
#include "parser.hpp"
#include "type_checker.hpp"

void dumpMemory(const Evolvix::SymbolTable&, const Evolvix::Memory* const);

int main() {
    Evolvix::Parser parser;
    Evolvix::SymbolTable symbolTable;
    Evolvix::TypeChecker typeChecker(symbolTable);
    Evolvix::Memory mem;
    Evolvix::Interpreter interpreter(mem, symbolTable);

    std::cout    << "  _______  ___      ___  ______    ___  ___      ___  __     ___  ___"
    << std::endl << " /\"     \"||\"  \\    /\"  |/    \" \\  |\"  ||\"  \\    /\"  ||\" \\   |\"  \\/\"  |"
    << std::endl << "(: ______) \\   \\  //  /// ____  \\ ||  | \\   \\  //  / ||  |   \\   \\  /"
    << std::endl << " \\/    |    \\\\  \\/. .//  /    ) :)|:  |  \\\\  \\/. ./  |:  |    \\\\  \\/"
    << std::endl << " // ___)_    \\.    //(: (____/ //  \\  |___\\.    //   |.  |    /\\.  \\"
    << std::endl << "(:      \"|    \\\\   /  \\        /  ( \\_|:  \\\\\\   /    /\\  |\\  /  \\   \\"
    << std::endl << " \\_______)     \\__/    \\\"_____/    \\_______)\\__/    (__\\_|_)|___/\\___|"
    << std::endl << std::endl <<std::endl;

    std::string command;
    std::cout << "> ";
    while (getline(std::cin, command)) {
        try {
            std::unique_ptr<Evolvix::AST> ast = parser.parse(command);
            typeChecker.accept(ast->getHead());
            interpreter.interpret(*ast);
            dumpMemory(symbolTable, &mem);
        } catch (std::runtime_error e) {
            std::cout << "The following error occured: " << std::endl << e.what();
        } catch (...) {
            std::cout << "An unknown error occured";
        }
        std::cout << std::endl << "> ";
    }
}

void dumpMemory(const Evolvix::SymbolTable& symTable,
                const Evolvix::Memory* const mem) {
    std::stringstream stream;
    size_t width = 10;
    stream << std::left;
    stream << std::setw(width) << "NAME" << " | "
           << std::setw(width) << "UID" << " | "
           << std::setw(width) << "VAL" << std::endl;
    for (const auto& pair : symTable) {
        std::string name = pair.first;
        const auto& symTableVal = pair.second;
        const auto& memVal = mem->get(symTableVal.getAddr());
        stream << std::setw(width) << name
               << " | "
               << std::setw(width) << symTableVal.getAddr()
               << " | "
               << std::setw(width) << memVal.toString() << std::endl;
    }
    std::cout << stream.str();
}

