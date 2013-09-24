///
///  @file  CFD_Action.hpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 9/23/13  Authors and contributors as listed in the corresponding 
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

#ifndef CFD_Action_hpp
#define CFD_Action_hpp

#include <Evolvix_Headers/Model_Analyzer/CFD/CFD_Part.hpp>
#include <Evolvix_Headers/Model_Analyzer/CFD/Poisson_Process.hpp>
#include <Evolvix_Headers/Tool/Propensity_Function_Utils.hpp>
#include <Evolvix_Headers/Tool/nCr.hpp>
#include <Evolvix_Headers/Tool/Random_Number_Generator.hpp>

#include <muParser/muParser.h>
#include <boost/lexical_cast.hpp>

#include <vector>
#include <utility>

namespace Evolvix {
namespace Model_Analyzer {
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Stores information about a CFD_Action.
    ////////////////////////////////////////////////////////////////////////////////
    class CFD_Action {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor
        ///
        CFD_Action();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Nondefault constructor.
        ///  @param     Action_ID is used to set the CFD_Action's ID.
        ///
        CFD_Action(const Action_ID,
                   std::shared_ptr
                        <::Evolvix::Random_Number_Generator>
                        RNG_ptr_vpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Destructor
        ///
        ~CFD_Action();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Resets the Action to its initial state at the start of
        ///             the simulation.
        ///
        void Reset(double Current_Time_vpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Time to the next firing of the CFD_Action's three d processes.
        ///
        double Get_Next_Event_Time() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Action_ID        ///
        Action_ID Get_ID() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Executes the CFD_Action.
        ///  @details   Changes the amounts of the Parts consumed or produced by this CFD_Action.
        ///
        void Execute();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Updates the propensities of the CFD_Action.
        ///  @details   The propensities are determined by evaluation the
        ///             CFD_Action's propensity functions.
        ///
        void Update_Event_Times(double Current_Global_Time_vpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     CFD_Part* is added to Affected_Parts; for the 1st simulation
        ///  @param     CFD_Part* is added to Affected_Parts; for the 2nd simulation
        ///
        void Add_Affected_Part(CFD_Part* const Part_1_ptr_vpar,
                               CFD_Part* const Part_2_ptr_vpar,
                               const double Stoich_vpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @return    Part_ID for each of the parts affected by the CFD_Action.
        ///
        std::vector<Part_ID> Get_Affected_Parts() const;
        
        const std::pair<::mu::Parser, ::mu::Parser> Get_Propensity_Functions() const;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @param     mu::Parser object for the first propensity function
        ///  @param     mu::Parser object for the second propensity function
        ///
        void Set_Propensity_Functions(const std::string Func_1_rpar,
                                      const std::string Func_2_rpar,
                                     
                                     std::vector<
                                        std::pair<CFD_Part, CFD_Part>
                                        >& Parts_rpar,
                                     
                                     const std::vector<
                                        std::string
                                        >& Memo_IDs_rpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Matches the variables in a muParser expression to the corresponding Parts'
        ///             amounts.
        ///  @details   Assumes that the two propensity functions use the same variables.
        ///  @param     std::vector<std::pair<CFD_Part, CFD_Part>>, which is all the Parts in the model.
        ///  @param     std::vector<std::string> contains all of the Memo_IDs
        ///             sorted by their corresponding Part_IDs.
        ///
        void Link_Variables_To_Amounts(std::vector<
                                            std::pair<CFD_Part, CFD_Part>
                                       >& Parts_rpar,
                                       
                                       const std::vector<
                                            std::string
                                       >& Memo_IDs_rpar);
        
    private:
        Action_ID ID; ///< Unique identifier of the CFD_Action
        
        ///  @brief     Indicates which Parts are produced/consumed by the
        ///             CFD_Action, and also stores the stoichiometry.
        ///  @details   The tuples are ordered by Part_ID. The 1st and second
        ///             parts within the tuple correspond to the 1st and 2nd
        ///             Poisson processes.
        std::vector<std::tuple<CFD_Part*, CFD_Part*, double>> Affected_Parts;
        
        std::pair<::mu::Parser, ::mu::Parser> Propensity_Functions;
        
        ///  @brief     First entry is a Poisson process with the min
        ///             propensity of the two propensity functions. The second
        ///             entry is a Poisson process with a propensity of the
        ///             first propensity function minus the min. The third entry
        ///             is the Poisson process with a propensity of the second
        ///             propensity function minus the min.
        std::tuple<Poisson_Process,
                   Poisson_Process,
                   Poisson_Process> Poisson_Processes;
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Update the amounts of the parts.
        ///  @param     std::initializer_list<uint32> that tells the function
        ///             which parts' amounts need to be updated.
        ///
        void Update_Amounts_Of_Parts(std::initializer_list
                                        <::Evolvix::uint32>
                                        List_vpar);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Evaluates a propensity function.
        ///  @param     mu::Parser that is used to evaluated the propensity,
        ///  @return    double that is the propensity
        ///  @exception Worker_Exception Thrown if the propensity can't be evaluated
        ///             or if the propensity is negative, infinite, or NaN.
        ///
        double Evaluate_Propensity(::mu::Parser& Propensity_Func_rpar) const;
    };
}}

#endif
