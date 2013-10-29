///
///  @file  Worker_CFD.hpp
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

#ifndef WORKER_CFD_hpp
#define	WORKER_CFD_hpp

#include "Evolvix_Headers/Workers/Worker.hpp"
#include "Evolvix_Headers/Model_Analyzer/CFD/CFD.hpp"
#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amounts_Manager.hpp"

#include <boost/numeric/ublas/matrix.hpp>
#include <boost/numeric/ublas/io.hpp>

#include <fstream>

namespace Evolvix {
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Runs the Coupled Finite difference method.
    ///  @details Estimates expected values of Part amounts and the partial
    ///           derivatives of the expected values with respect to the rate
    ///           constants.
    ////////////////////////////////////////////////////////////////////////////////
    class Worker_CFD : public Worker {
    public:
        Worker_CFD();
        virtual ~Worker_CFD();
        
        /// \todo Change this code once the Internal_Rep class exists
        /// \todo add documentation
        void Start(const Evolvix::Internal_Rep::Interface_Output& IntRep_rpar);
    
    private:
        typedef std::pair<std::string, std::string> String_Pair_t;
        typedef std::pair<
                        boost::numeric::ublas::matrix<double>,
                        boost::numeric::ublas::matrix<double>
                > Matrix_Pair_t;
        typedef std::shared_ptr<::Evolvix::Random_Number_Generator> RNG_t;
        
        //boost::numeric::ublas::matrix<double> Experimental_Data;
        
        boost::numeric::ublas::matrix<double> Deriv_Means;
        
        boost::numeric::ublas::matrix<double> Deriv_Std_Errors;
        
        boost::numeric::ublas::matrix<double> Means;
        
        boost::numeric::ublas::matrix<double> Means_Std_Errors;
        
        ::Evolvix::Model_Analyzer::CFD CFD_Simulator;
        
        double Std_Error_Target;
        
        std::vector<
            std::pair<::Evolvix::Action_ID, double>>
            Current_Vals_Unknown_Parameters;
        
        double Rel_Eps;
        
        std::vector<double> Times_To_Record;
        
        std::shared_ptr<::Evolvix::Random_Number_Generator> RNG_ptr;
        
        RNG_t Create_RNG() const;
        
        void Load_Info_For_CFD();
        
        //void Load_Experimental_Data(::Evolvix::Part_ID Max_ID_vpar);
        
        void Run_CFD(const ::Evolvix::Internal_Rep::Interface_Output&
                     IntRep_rpar);
        
        void Get_Means(const ::Evolvix::Internal_Rep::Interface_Output&
                       IntRep_rpar);
        
        void Calculate_Derivs(const ::Evolvix::Internal_Rep::Interface_Output&
                                IntRep_rpar);
        
        void Set_Propensity_Functions(std::pair<::Evolvix::Action_ID, double> Param_Pair_vpar,
                                      const ::Evolvix::Internal_Rep::Interface_Output& IntRep_rpar,
                                      ::Evolvix::Model_Analyzer::CFD& CFD_rpar);
        
        void Set_Propensity_Functions(const ::Evolvix::Internal_Rep::Interface_Output& IntRep_rpar,
                                      ::Evolvix::Model_Analyzer::CFD& CFD_rpar);
        
        String_Pair_t Get_Propensity_Function_Perturbed(::Evolvix::Action_ID ID_vpar,
                                                            double Param_Value_vpar,
                                                            const ::Evolvix::Internal_Rep::Interface_Output&
                                                            IntRep_rpar);
        
        std::string Get_Propensity_Function_Not_Perturbed(::Evolvix::Action_ID ID_vpar,
                                                          double Param_Value_vpar,
                                                          const ::Evolvix::Internal_Rep::Interface_Output&
                                                            IntRep_rpar);
        
        void Calculate_Deriv_Means_And_Std_Errors(const ::Evolvix::Internal_Rep::Interface_Output&
                                                    IntRep_rpar,
                                                  double Abs_Eps);
        
        void Calculate_Means_And_Std_Errors(const ::Evolvix::Internal_Rep::Interface_Output&
                                                IntRep_rpar);
        
        void Write_Deriv_Means_And_Std_Errors(::Evolvix::Action_ID ID_vpar) const;
        
        void Calculate_Means(const ::Evolvix::Internal_Rep::Interface_Output&
                                IntRep_rpar);
        
        void Write_Matrix_To_File(std::ofstream& File_rpar,
                                  const boost::numeric::ublas::matrix<double>& Mat_rpar) const;
        
    };
}
#endif	/* WORKER_CFD_hpp */