/// 
///  @file  Lex_Cast.hpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/29/13  Authors and contributors as listed in the corresponding 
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
///  @brief     none
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#ifndef Tool_Lex_Cast_hpp
#define Tool_Lex_Cast_hpp

#include "Evolvix_Headers/Evolvix.hpp"
#include "boost/lexical_cast.hpp"
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

namespace Evolvix {

    namespace Tool {
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief   Small utility header to perform lexical casts using boost
        ////////////////////////////////////////////////////////////////////////////////
        
        template<typename Type>
        inline std::vector<Type> castToVector(const std::string& str){
            std::vector<Type> vector;
            
            std::istringstream streamer(str);
            std::string token;
            
            while(std::getline(streamer, token, ',')){
                size_t index = token.find_first_of(" \n\r\t");
                
                while (index != std::string::npos){
                    token.erase(index, index+1);
                    index = token.find_first_of(" \n\r\t");
                }
                if(!token.empty()) vector.push_back(boost::lexical_cast<Type>(token));
            }
            return vector;
        }
        
        template<typename Type>
        inline Type cast(const std::string& str){ return boost::lexical_cast<Type>(str);}
    }
}
#endif
