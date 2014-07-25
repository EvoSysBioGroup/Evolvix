///
///  @file  TimeSeries_Amounts_Manager.hpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 6/21/13  Authors and contributors as listed in the corresponding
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

#ifndef TimeSeries_AmountS_MANAGER_H
#define	TimeSeries_AmountS_MANAGER_H

#include <vector>
#include <sstream>
#include <fstream>
#include <memory>
#include <queue>
#include <math.h>
#include <unordered_map>

#include "boost/shared_ptr.hpp"
#include "boost/heap/fibonacci_heap.hpp"

#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amount_Reporter.hpp"
#include "Evolvix_Headers/Model_Analyzer/Model_Analyzer.hpp"
#include "Evolvix_Headers/Internal_Rep.hpp"


namespace Evolvix {
    namespace Model_Analyzer {
        class Model_Analyzer;
    }
    namespace Internal_Rep {
            class Interface_Output_Output;
    }
    namespace Query {


    class TimeSeries_NoLimits_Reporter;
    template <class Arg1, class Arg2, class Result>
    struct TimeSeries_binary_function {
        typedef Arg1 first_argument_type;
        typedef Arg2 second_argument_type;
        typedef Result result_type;
    };

    /** @tparam TimeSeries_Sorting_Inactive
     * @brief Template for min-heap based on TimeSeries_Amount_Reporter::TSC_Min_Time.second
     */
    template <class T> struct TimeSeries_Sorting_Inactive : TimeSeries_binary_function <T,T,bool> {
        bool operator() (const T& x, const T& y) const
        { return (x->Get_TSC_Min_Time() > y->Get_TSC_Min_Time());}
    };

    /** @tparam TimeSeries_Sorting_Active
     * @brief Template for min-heap based on TimeSeries_Amount_Reporter::TSReport_Limit_Max_Time
     */
    template <class T> struct TimeSeries_Sorting_Active : TimeSeries_binary_function <T,T,bool> {
        bool operator() (const T& x, const T& y) const
        { return (x->Get_TSC_Max_Time() > y->Get_TSC_Max_Time());}
    };

    /** @typedef TSR_ptr
     * @brief boost::shared_ptr to a TimeSeries_NoLimits_Reporter
     */
    typedef boost::shared_ptr<TimeSeries_NoLimits_Reporter> TSR_ptr;

    /** @typedef TS_container
     * @brief boost::shared_ptr to std::ofstream File
     */
    typedef boost::shared_ptr<std::ofstream> TS_container;

    /** @typedef TSR_Inactive_heap
     * @brief Fibonacci min-heap container TSR_ptr sorted by TimeSeries_Amount_Reporter::TSC_Min_Time.second.
     * @sa TimeSeries_Sorting_Inactive
     */
    typedef boost::heap::fibonacci_heap< TSR_ptr,
    boost::heap::compare<TimeSeries_Sorting_Inactive<TSR_ptr> > > TSR_Inactive_heap;

    template< typename FirstType, typename SecondType >
    struct TimeMinComparator {
        bool operator()( const std::pair<FirstType, SecondType>& p1,
                        const std::pair<FirstType, SecondType>& p2 ) const {
            return p1.first > p2.first;
        }
    };

    /** @typedef TSR_Active_heap
     * @brief Fibonacci min-heap container of TSR_ptr sorted by TimeSeries_Amount_Reporter::TSReport_Limit_Max_Time.
     * @sa TimeSeries_Sorting_Active
     */
    typedef boost::heap::fibonacci_heap< TSR_ptr,
    boost::heap::compare<TimeSeries_Sorting_Active<TSR_ptr> > > TSR_Active_heap;

    /**
      @brief TimeSeries Amounts Manager class.
      @details This class manages the quantity of TimeSeries Reporters that will be needed to output
      the desired solution. Each TimeSeries Reporter is instantiated with specific settings, The output location is also defined.
      Time Series Manager relies on two Fibonacci min-heap data structures to store pointers to the TSRs (TimeSeries Reporters).
     * The TSRs in Inactive_heap are sorted by Time_Min, and the TSRs in Active_heap are sorted by Time_Max.
     * After initiation, TimeSeries Manager compares Time_Global_Current generated by the Model Analyzer with Time_Min of the TSR
     * that is at the top of the Inactive_heap. If Time_Min is smaller than Time_Global_Current, then the TSR is inserted in
     * the Active_heap, then popped from the Inactive_one. By deleting the TSR at the top, the next Time_Min that has the smallest value is moved to the top.
     * The process is repeated until Time_Min of a particular TSR is no longer smaller than Time_Global_Current.
     * After that, the same process is followed for the Active_heap, but Time_Max is compared to Time_Global_Current this time.
     * After sorting the Active TSRs, the code iterates through the Active_heap and reports all its Parts.
     * Each individual TSR is capable of discriminating the Amount that is presented depending on how was initialized.
     * If the TSR decides to record a Amount and a time, the TSR calls the Print_Result method and passes the a Amount with a time as parameters.
     * This values are written in a specific file that the user defined. When this is done, TSM is done for that iteration
     * and then gives control back to the Model_Analyzer for another iteration.
     * @sa TimeSeries_NoLimits_Reporter
     * @sa TimeSeries_PartLimits_Reporter
     */


    class TimeSeries_Amounts_Manager {
    public:
        
        /**
         * Constructor.
         */
        TimeSeries_Amounts_Manager();
        
        /**
         * Destructor.
         */
        ~TimeSeries_Amounts_Manager();
        
        /** Initialization.
         * This function creates and specifies the TimeSeries Reporters that are required, it also create the files where the output is going to be printed.
         * @param Model_rpar of type ModelAnalyzer_abstract&
         * @param TS_rpar of type TS_set
         * @sa TimeSeries_Amounts_Manager::TS_Input
         */
        void Initialize(const Internal_Rep::Interface_Output &TS_rpar);
        
        /** Report_Requested_Amounts.
         * Manages the TSRs and also reports the Time_Global_Current to those Active TSRs that need it.
         * @param Time_Global_Current_rpar of type double&
         */
        void Report_Requested_Amounts(const double& Time_Global_Current_rpar);
        
        /**
         * Used by TSRs to get data.
         * Parameter = 0 : calls Model_Analyzer::Get_Part_Amount()
         * Parameter = 1 : calls Model_Analyzer::Get_Part_Amount_PreviousTimeStep()
         * Parameter = 2 : calls Model_Analyzer::Get_Interpolated_Time()
         * Parameter = 3 : calls Model_Analyzer::Get_Interpolated_Amount()
         *
         * @param Part_ID_vpar
         * @param Fixed_Value_vpar
         * @param Data_Type_vpar
         * @return Interpolated value by the Model_Analyzer
         */
        double Get_Interpolated_Data(const size_t Part_ID_vpar, const double Fixed_Value_vpar,
                                     unsigned char Data_Type_vpar) const;
        
        /** Queries the Model_Analyzer for a specific Part_Amount determined by a Part_ID.
         @param Part_ID_vpar of type size_t
         @return Part_Amount of type double
         */
        double Get_Part_Amount(const size_t Part_ID_vpar);
        
        /** Queries the Model_Analyzer for a specific Part_Amount_PreviousTimeStep determined by a Part_ID.
         @param Part_ID_vpar of type size_t
         @return Part_Amount_PreviousTimeStep of type double
         */
        double Get_Part_Amount_PreviousTimeStep(const size_t Part_ID_vpar);
        
        /** Queries the Model_Analyzer for an interpolated Time Value determined by a Part_ID and a Amount.
         @param Part_ID_vpar of type size_t
         @param Part_Amount_vpar of type double
         @return Interpolated Time of type double
         */
        double Get_Interpolated_Time(const size_t Part_ID_vpar, double Part_Amount_vpar);
        
        /** Queries the Model_Analyzer for an interpolated Amount determined by a Part_ID and a Time Value.
         @param Part_ID_vpar of type size_t
         @param Time_vpar of type double
         @return Interpolated Time of type double
         */
        double Get_Interpolated_Amount(const size_t Part_ID_vpar, double Time_vpar);
        
        /** Returns the LastTimeStep.
         @return Time_LastTimeStep of type double
         */
        double Get_LastTimeStep(){ return Time_LastTimeStep;}
        
        /**
         * Print_Result.
         * Prints a result to a file by a TSR. TSRs call this function to print a datapoint after processing.
         * @param TS_ID_vpar of type unit64_t
         * @param ReportTime_rpar of type double&
         * @param ReportAmount_rpar of type double&
         * @sa TimeSeries_NoLimits_Reporter
         */
        void Print_Result(size_t TS_ID_vpar, size_t TSR_ID_vpar, double& ReportTime_rpar, double& ReportAmount_rpar);
        
        /**
         * Reference to the ModelAnalyzer_abstract.
         * @var TimeSeries_Amounts_Manager::Model_ref
         */
        Model_Analyzer::Model_Analyzer* Model_ref;
        
    private:
        
        /**
         * @var TimeSeries_Amounts_Manager::LastTimeStep
         */
        
        double Time_LastTimeStep;
        
        
        /**
         * TS_container of boost::shared_ptr pointers to file.
         * @var TimeSeries_Amounts_Manager::TS_Files
         */
        std::unordered_map< size_t, TS_container> TS_Files;
        
        /**
         * Fibonacci min-heap container sorted by TimeSeries_Amount_Reporter::TSC_Min_Time.second
         * @var TimeSeries_Amounts_Manager::TSR_Time_Inactive_heap
         */
        TSR_Inactive_heap TSR_Time_Inactive_heap;
        
        /**
         * Fibonacci min-heap container sorted by double TimeSeries_Amount_Reporter::TSReport_Limit_Max_Time
         * @var TimeSeries_Amounts_Manager::TSR_Time_Active_heap
         */
        TSR_Active_heap TSR_Time_Active_heap;
        
        /**
         * Names the file
         * @param TS_ID_vpar
         * @param Part_ID_vpar
         * @return The name of the file
         */
        std::string Name_File(size_t TS_ID_vpar, bool Flux, bool PhaseDiagram,  std::string Part_UserName_vpar);
        std::vector<std::pair<size_t, std::pair< size_t, size_t > > >TSR_PhaseDiagrams;
        std::vector<std::pair<bool, int> > WaitforNext;
        std::vector<double> PD_val;
    };
}}
#endif	/* TimeSeries_AmountS_MANAGER_H */

