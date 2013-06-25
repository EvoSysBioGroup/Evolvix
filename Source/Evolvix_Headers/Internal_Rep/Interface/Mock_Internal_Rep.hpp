/**
  File:  Mock_Internal_Rep.hpp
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





#ifndef MOCK_H
#define MOCK_H

#include <vector>
#include <string>

struct  TimeSeries_Index;

class Mock_Internal_Rep {
public:
    
    Mock_Internal_Rep();
    ~Mock_Internal_Rep();
    ////////////////////////////////////////////////
    //
    // Task Inputs
    size_t  Task;
    size_t  Task_ID_Maximal;
    bool    Task_bool;
    size_t  Model_Analyzer_ID;
    
    void Task_input(
                    const size_t  Task_vpar,
                    const size_t  Task_ID_Maximal_vpar,
                    const bool    Task_bool_vpar,
                    const size_t  Model_Analyzer_ID_vpar
                    );
    ////////////////////////////////////////////////
    

    ////////////////////////////////////////////////
    //
    // Common Inputs
    size_t NumberOfParts;                // number of equations
    std::vector<double> Initial_Counts;      // initial y components
    double Initial_Time;                     // Initial Time
    double Time_Stop;                        // Stop Time
    std::vector<std::string> Memo_IDs;
    ////////////////////////////////////////////////

    ////////////////////////////////////////////////
    //
    // DAE inputs
    double InitialStepsize;                  // Initial Stepsize
    std::vector<std::string> muEquations;
    std::vector<double> Absolute_Tolerance;  // absolute Tolerance
    double Relative_Tolerance;               // scalar relative tolerance
    
    void DAE_Input_Index(
                         size_t NumberOfParts_vpar,
                         std::vector<double> Initial_Counts_vpar,
                         std::vector<double> Absolute_Tolerance_vpar,
                         double Relative_Tolerance_vpar,
                         double Initial_Time_vpar,
                         double Time_Stop_vpar,
                         double InitialStepsize_vpar,
                         std::vector<std::string> Memo_IDs_rpar,
                         std::vector<std::string> muEquations_rpar
                         );
    ////////////////////////////////////////////////
    
    ////////////////////////////////////////////////
    //
    // SDM inputs
    size_t NumberOfActions;
    std::vector<std::string> Propensityfunctions;
    std::vector<double> NetChange;
    std::vector<int> PartsAffected;
    
    void SDM_Input_Index(
                         size_t NumberOfParts_vpar,
                         size_t NumberOfActions_vpar,
                         std::vector<double> Initial_Counts_vpar,
                         double Initial_Time_vpar,
                         double Time_Stop_vpar,
                         std::vector<double> NetChange_vpar,
                         std::vector<int> PartsAffected_vpar,
                         std::vector<std::string> Memo_IDs_rpar,
                         std::vector<std::string> Propensityfunctions_rpar
                         );
    
    ////////////////////////////////////////////////
    //
    // TSM inputs
        std::vector<TimeSeries_Index> TSM_input;
    
    void TimeSeries_input(
                          const size_t Part_ID_vpar,
                          const std::string Part_UserName_vpar,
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
                          );
    ////////////////////////////////////////////////    

};

struct  TimeSeries_Index {
    size_t Part_ID;
    std::string Part_Memo_ID;
    std::string Part_UserIndex;
    size_t TS_type;
    double StartTime;
    double EndTime;
    double LowerLimit_Value;
    double UpperLimit_Value;
    int ChangesExceeding_Measure;
    double ChangesExceeding_Limit_1;
    double ChangesExceeding_Limit_2;
    double ReportingTime_Interval;
    std::string Record_Counts_When_Crossing_Times;
    std::string Record_Times_When_Crossing_Counts;
    int File_Type;
    std::string File_Name;
    
    TimeSeries_Index(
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
    :
    Part_ID (Part_ID_vpar),
    Part_Memo_ID (Part_Memo_ID_vpar),
    Part_UserIndex(Part_UserIndex_vpar),
    TS_type (TS_type_vpar),
    StartTime (StartTime_vpar),
    EndTime (EndTime_vpar),
    LowerLimit_Value (LowerLimit_Value_vpar),
    UpperLimit_Value (UpperLimit_Value_vpar),
    ChangesExceeding_Measure (ChangesExceeding_Measure_vpar),
    ChangesExceeding_Limit_1 (ChangesExceeding_Limit_1_vpar),
    ChangesExceeding_Limit_2 (ChangesExceeding_Limit_2_vpar),
    ReportingTime_Interval (ReportingTime_Interval_vpar),
    Record_Counts_When_Crossing_Times (Record_Counts_When_Crossing_Times_vpar),
    Record_Times_When_Crossing_Counts (Record_Times_When_Crossing_Counts_vpar),
    File_Type (File_Type_vpar),
    File_Name (File_Name_vpar)
    {
    }

};
#endif