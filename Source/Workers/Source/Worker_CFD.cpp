///
///  @file  Worker_CFD.cpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 06/15/2013  Authors and contributors as listed in the corresponding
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

#include "Evolvix_Headers/Workers/Worker_CFD.hpp"

namespace E = ::Evolvix;
namespace EIR = ::Evolvix::Internal_Rep;
namespace EMA = ::Evolvix::Model_Analyzer;
namespace ublas = boost::numeric::ublas;

E::Worker_CFD::Worker_CFD()
: Rel_Eps(0.02),
  RNG_ptr(Create_RNG()) {
//      try {
//          PO::options_description Desc("Allowed options");
//          Desc.add_options()
//          ("help,h", "Produce help message.")
//          ("quest,q", PO::value<std::string>(), "Set Evolvix quest path")
//          ("rtol", "Set the minimum relative tolerance of the estimates.")
//          ;
//          
//          PO::positional_options_description Pos_Opt_Desc;
//          Pos_Opt_Desc.add("quest", 1); //the "1" means max # of quests is 1
//          
//          PO::store(PO::command_line_parser(argc_vpar, argv_vpar)
//                    .options(Desc).positional(Pos_Opt_Desc).run(),
//                    Var_Map);
//          PO::notify(Var_Map);
//          
//          //return if "help" was chosen
//          if(Var_Map.count("help") || Var_Map.empty()) {
//              std::cout << std::endl
//              << "Worker_CFD [Quest_File] [options]"
//              << std::endl << std::endl
//              << Desc << std::endl;
//              return;
//          }
//          
//          if(Var_Map.count("quest")) {
//              std::cout << Var_Map["quest"].as<std::string>() << std::endl;
//          }
//      }
//      catch(std::exception& Ex_rpar) {
//          std::cerr << Ex_rpar.what() << std::endl;
//      }

}

std::shared_ptr<E::Random_Number_Generator> E::Worker_CFD::Create_RNG() const {
    std::shared_ptr<E::Random_Number_Generator> RNG_ptr =
    std::make_shared<E::Random_Number_Generator>();
    std::ifstream Dev_Random("/dev/urandom", std::ios::in|std::ios::binary);
    assert(! Dev_Random.fail());
    
    //read a 32 byte block
    int Block;
    Dev_Random.read((char*)&Block, sizeof(int));
    RNG_ptr->Seed(Block);
    return RNG_ptr;
}

E::Worker_CFD::~Worker_CFD() {}

void E::Worker::Start(const EIR::Interface_Output& IntRep_rpar) {
    E::Worker_CFD Worker_CFD_Instance;
    Worker_CFD_Instance.Start(IntRep_rpar);
}

void E::Worker_CFD::Start(const EIR::Interface_Output& IntRep_rpar) {
    ELOG(INFO) << "Starting the CFD Worker.";
    Load_Info_For_CFD();
    //Load_Experimental_Data(IntRep_rpar.Get_EIR__Part__ID_Maximal());

    Run_CFD(IntRep_rpar);
    
    //std::cout << "std dev: " << Standard_Dev_Target;
    //std::cout << "param  : " << Current_Vals_Unknown_Parameters[0];
    ELOG(INFO) << "CFD Worker finished.";
}

void E::Worker_CFD::Load_Info_For_CFD() {
    std::ifstream CFD_Info_File("Info_For_CFD.txt");
    if(! CFD_Info_File.is_open()) {
        throw Worker_Exception("Could not find Info_For_CFD.txt. Make sure \
                                the file is next to the CFD executable.");
    }
    
    std::string Line;
    std::getline(CFD_Info_File, Line);
    std::istringstream iss_Info(Line);
    iss_Info >> Std_Error_Target;
    assert(Std_Error_Target > 0);
    
    while(std::getline(CFD_Info_File, Line)) {
        E::Action_ID ID = std::numeric_limits<E::Action_ID>::signaling_NaN();
        double Param_Value = std::numeric_limits<double>::signaling_NaN();
        
        std::istringstream iss_Info(Line);
        iss_Info >> ID;
        iss_Info.ignore();
        iss_Info >> Param_Value;
        
        Current_Vals_Unknown_Parameters.push_back
            (
                std::make_pair<>(ID, Param_Value)
            );
    }
    
    std::ifstream Data_File("Data.txt");
    if(! Data_File.is_open()) {
        throw Worker_Exception("Could not find Data.txt. Make sure \
                               the file is next to the CFD executable.");
    }
    std::getline(Data_File, Line);
    std::istringstream iss_Data(Line);
    
    double Time;
    double Old_Time = 0;
    while(iss_Data >> Time) {
        if(Time <= Old_Time) {
            throw Worker_Exception("Times in Data.txt must be in increasing order.");
        }
        Times_To_Record.push_back(Time);
        Old_Time = Time;
        iss_Data.ignore(); //ignore the commas
    }
}

/*
void E::Worker_CFD::Load_Experimental_Data(E::Part_ID Max_ID_vpar) {
    std::ifstream Data_File("Data.txt");
    if(! Data_File.is_open()) {
        throw Worker_Exception("Could not find Data.txt. Make sure \
                               the file is next to the CFD executable.");
    }
    std::string Line;
    Experimental_Data = ublas::zero_matrix<double>(Max_ID_vpar,
                                                   Times_To_Record.size());
    std::getline(Data_File, Line); //discard line with time point info
    size_t ID_Index = 0;
    while(std::getline(Data_File, Line)) {
        std::istringstream iss_Data(Line);
        
        for(size_t Time_Index = 0;
            Time_Index < Times_To_Record.size();
            ++Time_Index) {
            iss_Data >> Experimental_Data(ID_Index, Time_Index);
            iss_Data.ignore(); //ignore the comma
        }
        ++ID_Index;
    }
}*/

void E::Worker_CFD::Run_CFD(const EIR::Interface_Output& IntRep_rpar) {
    CFD_Simulator.Initialize(IntRep_rpar);
    CFD_Simulator.Set_Random_Number_Generator(RNG_ptr);
    
    if(boost::filesystem::exists("Output")) {
        boost::filesystem::remove_all("Output");
    }
    
    boost::filesystem::create_directories("Output");
    chdir("Output");
        
    std::ofstream Derivs_File("Derivatives.txt");
    std::ofstream Means_File("Means.txt");
    
    Derivs_File << IntRep_rpar.Get_EIR__Part__ID_Maximal() << ", "
                << Times_To_Record.size() << ", "
                << Current_Vals_Unknown_Parameters.size() << std::endl;
    
    Means_File  << IntRep_rpar.Get_EIR__Part__ID_Maximal() << ", "
                << Times_To_Record.size() << ", " << std::endl;
    
    auto Time_it = Times_To_Record.begin();
    for(; Time_it != Times_To_Record.end() - 1; ++Time_it) {
        Derivs_File << *Time_it << ", ";
        Means_File  << *Time_it << ", ";
    }
    Derivs_File << *Time_it << std::endl << std::endl;
    Means_File  << *Time_it << std::endl << std::endl;
    
    Calculate_Means(IntRep_rpar);

    CFD_Simulator.Reset(IntRep_rpar);
    
    Calculate_Derivs(IntRep_rpar);
}

void E::Worker_CFD::Calculate_Derivs(const ::Evolvix::Internal_Rep::Interface_Output&
                                        IntRep_rpar) {
    for(auto Param_Pair : Current_Vals_Unknown_Parameters) {
        Deriv_Means =
        ublas::zero_matrix<double>(IntRep_rpar.Get_EIR__Part__ID_Maximal(),
                                   Times_To_Record.size());
        
        Deriv_Std_Errors =
        ublas::matrix<double>(IntRep_rpar.Get_EIR__Part__ID_Maximal(),
                              Times_To_Record.size());
        
        
        for(size_t i = 0; i < Deriv_Std_Errors.size1(); ++i) {
            for(size_t j = 0; j < Deriv_Std_Errors.size2(); ++j) {
                Deriv_Std_Errors(i,j) = std::numeric_limits<double>::infinity();
            }
        }
        
        assert(Deriv_Means.size1() == Deriv_Std_Errors.size1() &&
               Deriv_Means.size2() == Deriv_Std_Errors.size2());
        
        Set_Propensity_Functions(Param_Pair, IntRep_rpar, CFD_Simulator);
        
        double Abs_Eps = Param_Pair.second * Rel_Eps;
        Calculate_Deriv_Means_And_Std_Errors(IntRep_rpar, Abs_Eps);
        
        //std::cout << "Deriv means: " << Deriv_Means << std::endl;
        //std::cout << "Deriv std errors: " << Deriv_Std_Errors << std::endl << std::endl;
        
        Write_Deriv_Means_And_Std_Errors(Param_Pair.first);
    }
}

void E::Worker_CFD::Set_Propensity_Functions(std::pair<E::Action_ID, double> Param_Pair_vpar,
                                             const EIR::Interface_Output& IntRep_rpar,
                                             EMA::CFD& CFD_rpar) {
    std::vector<std::pair<std::string, std::string>> All_Prop_Funcs;
    
    for(size_t ID = 0; ID < IntRep_rpar.Get_EIR__Action__ID_Maximal(); ++ID) {
        std::string Prop_Function =
            IntRep_rpar.Get_EIR__Action__PropensityFunction_MuParserString(ID);
        
        
        All_Prop_Funcs.push_back
            (
                std::make_pair<>(Prop_Function, Prop_Function)
            );
    }
    
    for(const auto Param_Pair : Current_Vals_Unknown_Parameters) {
        std::string Prop_Func = 
            Get_Propensity_Function_Not_Perturbed(Param_Pair.first,
                                                  Param_Pair.second,
                                                  IntRep_rpar);
        All_Prop_Funcs[Param_Pair.first] = std::make_pair<>(Prop_Func, Prop_Func);
    }
    
    All_Prop_Funcs[Param_Pair_vpar.first] =
        Get_Propensity_Function_Perturbed(Param_Pair_vpar.first,
                                          Param_Pair_vpar.second,
                                          IntRep_rpar);
    
    std::vector<std::string> Memo_IDs = IntRep_rpar.Get_EIR__Part_Memo_IDs();
    CFD_rpar.Set_All_Propensity_Functions(All_Prop_Funcs,
                                               Memo_IDs);
}


E::Worker_CFD::String_Pair_t E::Worker_CFD::Get_Propensity_Function_Perturbed(::Evolvix::Action_ID ID_vpar,
                                                                              double Param_Value_vpar,
                                                                              const EIR::Interface_Output& IntRep_rpar) {
    const EIR::Protobuf::Quest* Internal_Rep_ptr = IntRep_rpar.Internal_Rep_ptr;
    
    size_t Max_Index
    =
    Internal_Rep_ptr->
    action((int)ID_vpar).
    specific().
    does().
    parttransformation_exponentialwaitingtime_forward().
    part_consumed_size();
    
    double Rate_Constant_Low  = Param_Value_vpar * (1 - Rel_Eps/2);
    double Rate_Constant_High = Param_Value_vpar * (1 + Rel_Eps/2);
    
    std::stringstream Expr;
    Expr << 1;
    for(size_t i = 0; i < Max_Index; i++) {
        const Part_ID ID
        =
        Internal_Rep_ptr->
        action((int)ID_vpar).
        specific().
        does().
        parttransformation_exponentialwaitingtime_forward().
        part_consumed((int)i).
        part_id().
        current_id();
        
        const std::string Memo_ID
        =
        Internal_Rep_ptr->
        part((int)ID).
        general().
        is().
        identity().
        item_id().
        memo_id();
        
        const double Amount_Used
        =
        Internal_Rep_ptr->
        action((int)ID_vpar).
        specific().
        does().
        parttransformation_exponentialwaitingtime_forward().
        part_consumed((int)i).
        part_amount_change_size_static();
        
        if(Amount_Used > 1) {
            Expr << "*nCr(" << Memo_ID << "," << Amount_Used << ")";
        } else {
            Expr << "*" << Memo_ID;
        }
    }
    
    std::stringstream Expr_Low;
    std::stringstream Expr_High;
    Expr_Low  << Expr.str() << "*" << Rate_Constant_Low ;
    Expr_High << Expr.str() << "*" << Rate_Constant_High ;
    
    return std::make_pair<>(Expr_High.str(), Expr_Low.str());
}

void E::Worker_CFD::Calculate_Deriv_Means_And_Std_Errors(const ::Evolvix::Internal_Rep::Interface_Output&
                                                         IntRep_rpar,
                                                         double Abs_Eps) {
    ublas::matrix<double> Squared_Diffs =
    ublas::zero_matrix<double>(IntRep_rpar.Get_EIR__Part__ID_Maximal(),
                               Times_To_Record.size());
    
    double Std_Error_Max = std::numeric_limits<double>::infinity();
    double Min_Runs = 10;
    double Total_Runs = 0;
    
    while(Std_Error_Max > Std_Error_Target || Total_Runs < Min_Runs) {
        ublas::matrix<double> Current_Data(IntRep_rpar.Get_EIR__Part__ID_Maximal(),
                                           Times_To_Record.size());
        CFD_Simulator.Reset(IntRep_rpar);
        //CFD_Simulator.Print_Propensity_Functions();
        
        size_t Time_Point_Index = 0;
        for(auto Time_Point : Times_To_Record) {
            while(true) {
                if(CFD_Simulator.Get_Time_Of_Next_Event() > Time_Point) {
                    for(size_t i = 0; i < Current_Data.size1(); ++i) {
                        std::pair<double, double> Amounts;
                        Amounts = CFD_Simulator.Get_Part_Amounts(i);
                        Current_Data(i, Time_Point_Index) =
                        (Amounts.first - Amounts.second) / Abs_Eps;
                        
                        //                        Current_Data(i, Time_Point_Index) =
                        //                            (
                        //                             (Amounts.first - Experimental_Data(i, Time_Point_Index)) *
                        //                             (Amounts.first - Experimental_Data(i, Time_Point_Index)) -
                        //
                        //                             (Amounts.second - Experimental_Data(i, Time_Point_Index)) *
                        //                             (Amounts.second - Experimental_Data(i, Time_Point_Index))
                        //                            )
                        //                            / Abs_Eps;
                        
                        //                        Current_Data(i, Time_Point_Index) =
                        //                            (Amounts.first - Experimental_Data(i, Time_Point_Index) -
                        //                             Amounts.second - Experimental_Data(i, Time_Point_Index)) / Abs_Eps;
                    }
                    //std::cout << "Current data: " << Current_Data << std::endl;
                    ++Time_Point_Index;
                    break; //go to next time point
                } else {
                    CFD_Simulator.Step_Forward_In_Time();
                }
            }
        }
        //check if std dev of differences is less than target std dev for all times
        ++Total_Runs;
        //recalculate Deriv_Means and Deriv_Std_Errors
        Std_Error_Max = 0;
        
        //std::cout << Current_Data << std::endl;
        //std::cout << Deriv_Means << std::endl;
        //std::cout << Deriv_Std_Errors << std::endl << std::endl;
        
        for(size_t i = 0; i < Current_Data.size1(); ++i) {
            for(size_t j = 0; j < Current_Data.size2(); ++j) {
                double Temp1 = Current_Data(i,j) - Deriv_Means(i,j);
                
                Deriv_Means(i,j) = Deriv_Means(i,j) + (Current_Data(i,j)
                                                       - Deriv_Means(i,j)) / Total_Runs;
                
                double Temp2 = Current_Data(i,j) - Deriv_Means(i,j);
                
                Squared_Diffs(i, j) = Squared_Diffs(i, j) + Temp1 * Temp2;
                
                if(Total_Runs > 1) {
                    Deriv_Std_Errors(i,j) = sqrt(Squared_Diffs(i, j) / (Total_Runs-1));
                    Deriv_Std_Errors(i,j) = Deriv_Std_Errors(i,j) / sqrt(Total_Runs);
                } else {
                    Deriv_Std_Errors(i,j) = std::numeric_limits<double>::infinity();
                }
                
                if(Deriv_Std_Errors(i,j) > Std_Error_Max) {
                    if(Deriv_Means(i,j) != 0) {
                        Std_Error_Max = Deriv_Std_Errors(i,j) / fabs(Deriv_Means(i,j));
                    }
                }
            }
        }
        
    }
}

void E::Worker_CFD::Write_Deriv_Means_And_Std_Errors(E::Action_ID ID_vpar) const {
    std::ofstream Derivs_File("Derivatives.txt", std::ios::out | std::ios::app);
    Write_Matrix_To_File(Derivs_File, Deriv_Means);
    Write_Matrix_To_File(Derivs_File, Deriv_Std_Errors);
}

void E::Worker_CFD::Calculate_Means(const ::Evolvix::Internal_Rep::Interface_Output&
                                        IntRep_rpar) {
    Means = ublas::zero_matrix<double>(IntRep_rpar.Get_EIR__Part__ID_Maximal(),
                                       Times_To_Record.size());
    
    Means_Std_Errors = ublas::matrix<double>(IntRep_rpar.Get_EIR__Part__ID_Maximal(),
                                             Times_To_Record.size());
    
    for(size_t i = 0; i < Deriv_Std_Errors.size1(); ++i) {
        for(size_t j = 0; j < Deriv_Std_Errors.size2(); ++j) {
            Deriv_Std_Errors(i,j) = std::numeric_limits<double>::infinity();
        }
    }
    
    assert(Deriv_Means.size1() == Deriv_Std_Errors.size1() &&
           Deriv_Means.size2() == Deriv_Std_Errors.size2());
    
    Set_Propensity_Functions(IntRep_rpar, CFD_Simulator);
    
    Calculate_Means_And_Std_Errors(IntRep_rpar);
    
    //std::cout << "Means: " << Means << std::endl;
    //std::cout << "Means std errors: " << Means_Std_Errors << std::endl << std::endl;
    
    std::ofstream Means_File("Means.txt", std::ios::out | std::ios::app);
    Write_Matrix_To_File(Means_File, Means);
    Write_Matrix_To_File(Means_File, Means_Std_Errors);
}

void E::Worker_CFD::Set_Propensity_Functions(const EIR::Interface_Output& IntRep_rpar,
                                             EMA::CFD& CFD_rpar) {
    std::vector<std::pair<std::string, std::string>> All_Prop_Funcs;
    
    for(size_t ID = 0; ID < IntRep_rpar.Get_EIR__Action__ID_Maximal(); ++ID) {
        std::string Prop_Function =
        IntRep_rpar.Get_EIR__Action__PropensityFunction_MuParserString(ID);
        
        All_Prop_Funcs.push_back
            (
                std::make_pair<>(Prop_Function, Prop_Function)
            );
    }
    
    for(auto Param_Pair : Current_Vals_Unknown_Parameters) {
        std::string Prop_Func = Get_Propensity_Function_Not_Perturbed(Param_Pair.first,
                                                                      Param_Pair.second,
                                                                      IntRep_rpar);
        All_Prop_Funcs[Param_Pair.first] = std::make_pair<>(Prop_Func, Prop_Func);
    }
    
    std::vector<std::string> Memo_IDs = IntRep_rpar.Get_EIR__Part_Memo_IDs();
    CFD_rpar.Set_All_Propensity_Functions(All_Prop_Funcs,
                                          Memo_IDs);
}

std::string E::Worker_CFD::Get_Propensity_Function_Not_Perturbed(::Evolvix::Action_ID ID_vpar,
                                                                 double Param_Value_vpar,
                                                                 const EIR::Interface_Output& IntRep_rpar) {
    const EIR::Protobuf::Quest* Internal_Rep_ptr = IntRep_rpar.Internal_Rep_ptr;
    
    size_t Max_Index
    =
    Internal_Rep_ptr->
    action((int)ID_vpar).
    specific().
    does().
    parttransformation_exponentialwaitingtime_forward().
    part_consumed_size();
    
    std::stringstream Expr;
    Expr << Param_Value_vpar;
    for(size_t i = 0; i < Max_Index; i++) {
        const Part_ID ID
        =
        Internal_Rep_ptr->
        action((int)ID_vpar).
        specific().
        does().
        parttransformation_exponentialwaitingtime_forward().
        part_consumed((int)i).
        part_id().
        current_id();
        
        const std::string Memo_ID
        =
        Internal_Rep_ptr->
        part((int)ID).
        general().
        is().
        identity().
        item_id().
        memo_id();
        
        const double Amount_Used
        =
        Internal_Rep_ptr->
        action((int)ID_vpar).
        specific().
        does().
        parttransformation_exponentialwaitingtime_forward().
        part_consumed((int)i).
        part_amount_change_size_static();
        
        if(Amount_Used > 1) {
            Expr << Param_Value_vpar << "*nCr(" << Memo_ID << "," << Amount_Used << ")";
        } else {
            Expr << "*" << Memo_ID;
        }
    }
    return Expr.str();
}

void E::Worker_CFD::Calculate_Means_And_Std_Errors(const ::Evolvix::Internal_Rep::Interface_Output&
                                                   IntRep_rpar) {
    ublas::matrix<double> Squared_Diffs =
    ublas::zero_matrix<double>(IntRep_rpar.Get_EIR__Part__ID_Maximal(),
                               Times_To_Record.size());
    
    double Std_Error_Max = std::numeric_limits<double>::infinity();
    double Min_Runs = 100;
    double Total_Runs = 0;
    
    while(Std_Error_Max > Std_Error_Target || Total_Runs < Min_Runs) {
        ublas::matrix<double> Current_Data(IntRep_rpar.Get_EIR__Part__ID_Maximal(),
                                           Times_To_Record.size());
        CFD_Simulator.Reset(IntRep_rpar);
        //CFD_Simulator.Print_Propensity_Functions();
        
        size_t Time_Point_Index = 0;
        for(auto Time_Point : Times_To_Record) {
            while(true) {
                if(CFD_Simulator.Get_Time_Of_Next_Event() > Time_Point) {
                    for(size_t i = 0; i < Current_Data.size1(); ++i) {
                        std::pair<double, double> Amounts;
                        Amounts = CFD_Simulator.Get_Part_Amounts(i);
                        //                        Current_Data(i, Time_Point_Index) =
                        //                            (Amounts.first - Experimental_Data(i, Time_Point_Index)) *
                        //                            (Amounts.second - Experimental_Data(i, Time_Point_Index));
                        
                        Current_Data(i, Time_Point_Index) = Amounts.first;
                    }
                    //std::cout << "Current data: " << Current_Data << std::endl;
                    ++Time_Point_Index;
                    break; //go to next time point
                } else {
                    CFD_Simulator.Step_Forward_In_Time();
                }
            }
        }
        ++Total_Runs;
        Std_Error_Max = 0;
        
        for(size_t i = 0; i < Current_Data.size1(); ++i) {
            for(size_t j = 0; j < Current_Data.size2(); ++j) {
                double Temp1 = Current_Data(i,j) - Means(i,j);
                
                Means(i,j) = Means(i,j) + (Current_Data(i,j)
                                           - Means(i,j)) / Total_Runs;
                
                double Temp2 = Current_Data(i,j) - Means(i,j);
                
                Squared_Diffs(i, j) = Squared_Diffs(i, j) + Temp1 * Temp2;
                
                if(Total_Runs > 1) {
                    Means_Std_Errors(i,j) = sqrt(Squared_Diffs(i, j) / (Total_Runs-1));
                    Means_Std_Errors(i,j) = Means_Std_Errors(i,j) / sqrt(Total_Runs);
                } else {
                    Means_Std_Errors(i,j) = std::numeric_limits<double>::infinity();
                }
                
                if(Means_Std_Errors(i,j) / fabs(Means(i,j)) > Std_Error_Max) {
                    if(Means(i,j) != 0) {
                        Std_Error_Max = Means_Std_Errors(i,j) / fabs(Means(i,j));
                    }
                }
            }
        }
    }
}

void E::Worker_CFD::Write_Matrix_To_File(std::ofstream& File_rpar,
                                         const ublas::matrix<double>& Mat_rpar) const {
    for(size_t i = 0; i < Mat_rpar.size1(); ++i) {
        for(size_t j = 0; j < Mat_rpar.size2() - 1; ++j) {
            File_rpar << Mat_rpar(i, j) << ", ";
        }
        File_rpar << Mat_rpar(i, Mat_rpar.size2() - 1) << std::endl;
    }
    File_rpar << std::endl;
}


