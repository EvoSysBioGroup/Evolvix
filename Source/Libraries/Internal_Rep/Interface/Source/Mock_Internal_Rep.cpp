/**
  File:  Mock_Internal_Rep.cpp
  Author(s): Iratxo <EMAIL>
  Created on 6/20/13
 ************************
  Copyright (c)  <YEAR> , University of Wisconsin System Board of Regents
  All rights reserved.
 ************************
  Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met:
  Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
  Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the documentation and/or other materials provided with the distribution.
  Neither the name of University of Wisconsin-Madison nor the names of its contributors may be used to endorse or promote products derived from this software without specific prior written permission.
  
  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 ************************
  ToDo: ''
 ************************
  Description: ''
 ************
 */

#include "Evolvix_Headers/Internal_Rep/Interface/Mock_Internal_Rep.hpp"

Mock_Internal_Rep::Mock_Internal_Rep(){
}

Mock_Internal_Rep::~Mock_Internal_Rep(){
}

void Mock_Internal_Rep::Task_input(
                     const size_t  Task_vpar,
                     const size_t  Task_ID_Maximal_vpar,
                     const bool    Task_bool_vpar,
                     const size_t  Model_Analyzer_ID_vpar
                     )
{
    Task = Task_vpar;
    Task_ID_Maximal = Task_ID_Maximal_vpar;
    Task_bool = Task_bool_vpar;
    Model_Analyzer_ID = Model_Analyzer_ID_vpar;
}


void Mock_Internal_Rep::TimeSeries_input(
                             const size_t Part_ID_vpar,
                             const std::string Part_Memo_ID_vpar,
                             const std::string Part_UserIndex_vpar,
                             const size_t TS_type_vpar,
                             const double StartTime_vpar,
                             const double EndTime_vpar,
                             const double LowerLimit_Value_vpar,
                             const double UpperLimit_Value_vpar,
                             const int ChangesExceeding_Measure_vpar,
                             const double ChangesExceeding_Limit_1_vpar,
                             const double ChangesExceeding_Limit_2_vpar,
                             const double ReportingTime_Interval_vpar,
                             const std::string Record_Counts_When_Crossing_Times_vpar,
                             const std::string Record_Times_When_Crossing_Counts_vpar,
                             const int File_Type_vpar,
                             const std::string File_Name_vpar
                             )
{
    TSM_input.push_back(TimeSeries_Index(
                                         Part_ID_vpar,
                                         Part_Memo_ID_vpar,
                                         Part_UserIndex_vpar,
                                         TS_type_vpar,
                                         StartTime_vpar,
                                         EndTime_vpar,
                                         LowerLimit_Value_vpar,
                                         UpperLimit_Value_vpar,
                                         ChangesExceeding_Measure_vpar,
                                         ChangesExceeding_Limit_1_vpar,
                                         ChangesExceeding_Limit_2_vpar,
                                         ReportingTime_Interval_vpar,
                                         Record_Counts_When_Crossing_Times_vpar,
                                         Record_Times_When_Crossing_Counts_vpar,
                                         File_Type_vpar,
                                         File_Name_vpar));
}



void Mock_Internal_Rep::DAE_Input_Index(
                                 size_t NumberOfParts_vpar,
                                 std::vector<double> Initial_Counts_vpar,
                                 std::vector<double> Absolute_Tolerance_vpar,
                                 double Relative_Tolerance_vpar,
                                 double Initial_Time_vpar,
                                 double Time_Stop_vpar,
                                 double InitialStepsize_vpar,
                                 std::vector<std::string> Memo_IDs_rpar,
                                 std::vector<std::string> muEquations_rpar
                                 )
{
    NumberOfParts = NumberOfParts_vpar;
    Initial_Counts = Initial_Counts_vpar;
    Absolute_Tolerance = Absolute_Tolerance_vpar;
    Relative_Tolerance = Relative_Tolerance_vpar;
    Initial_Time = Initial_Time_vpar;
    Time_Stop = Time_Stop_vpar;
    InitialStepsize = InitialStepsize_vpar;
    Memo_IDs = Memo_IDs_rpar;
    muEquations = muEquations_rpar;

}

void Mock_Internal_Rep::SDM_Input_Index(
                              size_t NumberOfParts_vpar,
                              size_t NumberOfActions_vpar,
                              std::vector<double> Initial_Counts_vpar,
                              double Initial_Time_vpar,
                              double Time_Stop_vpar,
                              std::vector<double> NetChange_vpar,
                              std::vector<int> PartsAffected_vpar,
                              std::vector<std::string> Memo_IDs_rpar,
                              std::vector<std::string> Propensityfunctions_rpar
                              )
{
    NumberOfParts = NumberOfParts_vpar;
    NumberOfActions = NumberOfActions_vpar;
    Initial_Counts = Initial_Counts_vpar;
    Initial_Time = Initial_Time_vpar;
    Time_Stop = Time_Stop_vpar;
    NetChange = NetChange_vpar;
    PartsAffected = PartsAffected_vpar;
    Memo_IDs = Memo_IDs_rpar;
    Propensityfunctions = Propensityfunctions_rpar;
    
}
