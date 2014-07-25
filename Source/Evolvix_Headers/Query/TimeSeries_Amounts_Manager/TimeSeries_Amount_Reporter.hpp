///
///  @file  TimeSeries_Amount_Reporter.hpp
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

#ifndef TimeSeriesAmountsREPORTER_H
#define	TimeSeriesAmountsREPORTER_H


#include <math.h>
#include <cstring>
#include <string>
#include <queue>
#include <utility>
#include <vector>
#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/TimeSeries_Amounts_Manager.hpp"


namespace Evolvix {
    namespace Query {
        
    
    class TimeSeries_Amounts_Manager;

    template< typename FirstType, typename SecondType >
    struct PairComparator {
        bool operator()( const std::pair<FirstType, SecondType>& p1,
                        const std::pair<FirstType, SecondType>& p2 ) const {
            
            return p1.second > p2.second;
            }
    };
    /** @tparam PQ
     * @brief type def of PQ
     * @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
     * @sa TimeSeries_NoLimits_Reporter::TimePriority
     */
    typedef std::priority_queue< std::pair<int, double>, std::vector<std::pair<int, double> >, PairComparator<int, double> > PQ;
    /********************************************************************************

     * @brief TimeSeries NoLimits Reporter class.
     * @details TimeSeries_NoLimits_Reporter is the base class in the TimeSeries Amounts Reporter Object or TSR. For every Part of the system that is going to be observed a TSR is created. This class in particular contains the most general definition of a TSR, one that does not include parameters that observe anything related to Amounts. This reporter contain the following parameters:
            size_t Part_ID.
            size_t TS_ID.
            double Time_Start.
            double EndTime,
            int ChangesExceeding_Measure,
            double ChangesExceeding_Limit_1,
            double ChangesExceeding_Limit_2,
            double ReportingTime_Interval,
            std::string Record_Amounts_When_Crossing_Times.
        In case of having Fixed Times, Interval Times, a Time range of interest, or a combination of those; the TSR will adjust their parameters in order to coordinate with the TimeSeries_Amounts_Manager accordingly.
     * @sa TimeSeries_PartLimits_Reporter
     * @sa TimeSeries_Amounts_Manager
     */
    class TimeSeries_NoLimits_Reporter {

    public:
        /**------------------------------------------------------------------------------
         @details TimeSeries_NoLimits_Reporter Constructor details
         @param Part_ID_vpar of type size_t The Part Identifier
         @param TS_ID_vpar of type size_t TimeSeries ID
         @param Time_Start_vpar of type double Start Time
         @param EndTime_vpar of type double Stop Time
         @param ChangesExceeding_Measure_vpar of type int
         @param ChangesExceeding_Limit_1_vpar of type double
         @param ChangesExceeding_Limit_2_vpar of type double
         @param ReportingTime_Interval_vpar of type double
         @param Record_Amounts_When_Crossing_Times_vpar of type std::string
         @param TSM_rpar of type TimeSeries_Amounts_Manager&
         */
        TimeSeries_NoLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
                double Time_Start_vpar, double EndTime_vpar,
                int ChangesExceeding_Measure_vpar,
                double ChangesExceeding_Limit_1_vpar,
                double ChangesExceeding_Limit_2_vpar,
                bool RecordFlux_vpar,
                std::vector<double> Record_Amounts_When_Crossing_Times_vpar,
                size_t TSR_ID_vpar,
                TimeSeries_Amounts_Manager& TSM_rpar);    
        /**
         * Destructor.
         */
        virtual ~TimeSeries_NoLimits_Reporter();
        
        /**------------------------------------------------------------------------------
         @details Returns Part_ID
         @return Part_ID of type size_t Returns ID
         */
        size_t Get_Part_ID() const {return Part_ID;}
        
        /**------------------------------------------------------------------------------
         @details Returns TS_ID
         @return Part_ID of type size_t Returns TimeSeries ID
         */
        size_t Get_TS_ID() const {return TS_ID;}
            
        /**------------------------------------------------------------------------------
         @details Determines if the Amount should be reported according to user Delta measurements
         @param Time_Global_Current_rpar of type double&
         @sa TimeSeries_NoLimits_Reporter::Within_Delta()
         @sa TimeSeries_NoLimits_Reporter::TS_Report_Observation()
         */
        virtual void Report_Amount(const double& Time_Global_Current_rpar);
        
        /** 
         @details Queries for a Amount interpolation according to a specific TSC_Min_Time.
         @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
         */
        virtual void Time_Activity() ;
        
        /** 
         @details Returns TSC_Min_Time.
         @return TSC_Min_Time of type double
         @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
         */
        const double Get_TSC_Min_Time() const { return TSC_Min_Time.second;}
        
        /** 
         @details Returns TSC_Max_Time
         @return TSC_Max_Time of type double
         @sa TimeSeries_NoLimits_Reporter::TSC_Max_Time
         */
        const double Get_TSC_Max_Time() const { return TSC_Max_Time;}

        /** 
         @details Returns TSC_Min_Time.
         @return TSC_Min_Time of type int
         @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
         */
        const int Get_TSC_Min_Time_type() const { return TSC_Min_Time.first ;}
        
        const bool Get_TSC_FixedAmount() const { return FixedAmount; }
        /** 
         @details If IntervalTime is true, then this method updates every step the IntervalTime by pushing a std::pair Interval_time to the TimePriority
         @sa TimeSeries_NoLimits_Reporter::Interval_time
         @sa TimeSeries_NoLimits_Reporter::TimePriority
         */
        inline void Update_Interval();
        
        /** 
         @details Returns true if it performed an update. This update is done when a change of limits occur. If there is nothing else to change then a False is returned
         @return type bool;
         @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
         @sa TimeSeries_NoLimits_Reporter::Update_Interval()
         */
        bool Update_TSC();
      
        
    protected:
         /** 
          @details A vector container with a priority_queue adaptor containing pairs of type (int,double) the "int" contains the type of Time_Min_Limit is using (Fixed Time, Minimum range Time, and Interval Time) the "double" contains the Time value. The priority_queue sorts the pair by its Time values with the smallest value at the top. It uses the "int" to identify the Limit the class is dealing and peform the adequate operations for the specific type.
          @var TimePriority
          @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
          @sa TimeSeries_NoLimits_Reporter::TimePriority
         */
        PQ TimePriority;
        
        /** 
         @details True if the TSR is within range of interest, false if not
         @var TimeSeries_NoLimits_Reporter::Active_Part_Reporting
         */
        bool Active_Part_Reporting;
        
        /** 
         @details True if its the TSR has Fixed Amounts, false if not
         @var TimeSeries_NoLimits_Reporter::FixedAmount
         */
        bool FixedAmount;

        /** 
         @details True if its the TSR is set with IntervalTimes instead of a range of interest.
         @var TimeSeries_NoLimits_Reporter::IntervalTime
         */
        bool IntervalTime;
       
        /** 
         @details Reference to the TimeSeries_Amounts_Manager.
         @var TimeSeries_NoLimits_Reporter::TSM_ref
         */
        TimeSeries_Amounts_Manager* TSM_ref;
        
        /** 
         @details Stores the Part_ID value
         @var TimeSeries_NoLimits_Reporter::Part_ID
         */
        size_t Part_ID;
        
        /** 
         @details Stores the TS_ID value
         @var TimeSeries_NoLimits_Reporter::TS_ID
         */
        size_t TS_ID;
        
        /** 
         @details Its the type of Delta that is going to be used before reporting
         Type 0 = Relative
         Type 1 = Absolute
         Type 2 = Error of Magnitude
         @var TimeSeries_NoLimits_Reporter::TS_ID
         @sa TimeSeries_NoLimits_Reporter::Delta_type
         */
        int Delta_type;
        
        /** 
         @details Stores the Delta_Amount value
         @var Delta_Amount
         */
        double Delta_Amount;

        /**
         @details Stores the Delta_Amount_2 value
         @var Delta_Amount_2
         */
        double Delta_Amount_2;
        
        /** 
         @details Stores the size of the Time Interval
         @var TimeSeries_NoLimits_Reporter::ReportingTime_Interval
         */
        double ReportingTime_Interval;
        
        /** 
         @details Stores the current Amount value.
         @var TimeSeries_NoLimits_Reporter::PartAmount_LastTimeStep
         */
        double PartAmount_Current;
        
        /** 
         @details Stores the Amount value of the last time step.
         @sa TimeSeries_NoLimits_Reporter::PartAmount_Current
         */
        double PartAmount_LastTimeStep;
        
        /** 
         @details Stores the Minimum Time limit value (double) with its type (int). This pairs are contained in a priority queue that sorts values by its smallest at the top. Access to each values are obtained by calling TSC_Min_Time.second or value, and TSC_Min_Time.first for type.
         * Type 0 = Range of Interest minimum time value
         * Type 1 = Interval Time
         * Type 2 = Fixed Time
         @sa TimeSeries_NoLimits_Reporter::TimePriority
         @sa TimeSeries_NoLimits_Reporter::Interval_time
         */
        std::pair<int, double> TSC_Min_Time;
        
        /** 
         @details Stores the Maximum Time limit value
         @var TimeSeries_NoLimits_Reporter::TSC_Max_Time
         */
        double TSC_Max_Time;
        
        /** 
         @details This type of pair is always = 2 and goes into the priority queue as well. The reason why they need to be independent is because TSR needs to update the Interval_time to on every step, regardless if it gets reported or not.
         @var TimeSeries_NoLimits_Reporter::Interval_time
         */
        std::pair<int, double> Interval_time;
        
        /** 
         @details This function takes a Time and Amount and reports it to the TimeSeries_Amounts_Manager. This is the output that gets produced after discriminating the data
         @param ReportTime_vpar of type double
         @param ReportAmount_vpar of type double
         */
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     ToDo_brief_description
        ///  @details   ToDo_detailed_description
        ///  @param ReportAmount_vpar of type double
        ///  @param ReportAmount_vpar of type double
        ///  @return    ToDo_return_parameter ToDo_Comments
        ///  @exception ToDo_exception_name ToDo_Comments
        ///  @sa        ToDo_See_Also_reference
        ///
        inline void TS_Report_Observation(double ReportTime_vpar, double ReportAmount_vpar);
        
        /** 
         @details This function determines if the Amounts should be reported according to the Delta (Accuracy specified by the User) the user specified. Returns true if the Amount should be reported and false if not.
         @sa TimeSeries_NoLimits_Reporter::Report_Amount()
         */
        inline bool CurrentTimeStepIsInteresting(double Current_vpar, double LastTimeStep_vpar);
        
        bool RecordFlux;
        double Current_Flux;
        double Previous_Flux;
        
        int StackSize;
        std::queue<double> AmountsStack;
        std::queue<std::pair<double,double> > Stack;
        double AmountSum;
        double TimeSum;
        double SquaredTimeSum;
        double ProductSum;
        size_t TSR_ID;

    };

    /** 
     * @brief TimeSeries PartLimits Reporterclass.
     * @details TimeSeries_PartLimits_Reporter is the inherited class of TimeSeries_NoLimits_Reporter. The extension is due to including the following Amount related Parameters into consideration:
            double LowerLimit_Value_vpar,
            double UpperLimit_Value_vpar,
            std::string Record_Times_When_Crossing_Amounts,
     These parameters are unique to this class and the rest are passed to the Parent class.
     */
    class TimeSeries_PartLimits_Reporter : public TimeSeries_NoLimits_Reporter {
    public:
        
        /**
         * Destructor.
         */
        virtual ~TimeSeries_PartLimits_Reporter();
        
        /**------------------------------------------------------------------------------
         @details TimeSeries_NoLimits_Reporter Constructor details
         @param Part_ID_vpar of type size_t The Part Identifier
         @param TS_ID_vpar of type size_t TimeSeries ID
         @param Time_Start_vpar of type double Start Time
         @param EndTime_vpar of type double Stop Time
         @param LowerLimit_Value_vpar of type double
         @param UpperLimit_Value_vpar of type double
         @param ChangesExceeding_Measure_vpar of type int
         @param ChangesExceeding_Limit_1_vpar of type double
         @param ChangesExceeding_Limit_2_vpar of type double
         @param ReportingTime_Interval_vpar of type double
         @param Record_Amounts_When_Crossing_Times_vpar of type std::string
         @param Record_Times_When_Crossing_Amounts of type std::string
         @param TSM_rpar of type TimeSeries_Amounts_Manager&
         */
        TimeSeries_PartLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
            double Time_Start_vpar, double EndTime_vpar,
            double LowerLimit_Value_vpar, double UpperLimit_Value_vpar,
            bool RecordFlux_vpar, int ChangesExceeding_Measure_vpar,
            double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
            std::vector<double> Record_Amounts_When_Crossing_Times_vpar,
            std::vector<double> Record_Times_When_Crossing_Amounts,
            size_t TSR_ID_vpar,
            TimeSeries_Amounts_Manager& TSM_rpar);
        
        /**
         @details Overides The parent function Report_Amount(). It Determines if the Amount should be reported according to a Delta and also according the Lower and Upper Limit Values.
         @param Time_Global_Current_rpar of type double&
         @sa TimeSeries_NoLimits_Reporter::Within_Delta()
         @sa TimeSeries_NoLimits_Reporter::TS_Report_Observation()
         @sa TimeSeries_NoLimits_Reporter::Report_Amount()
         */
        void Report_Amount(const double& Time_Global_Current_rpar);
        
        /**
         @details Overides The parent function Time_Activity(). Determines what type of Time limits are currently settled and acts accordingly. The purpose of this is not to confuse Fixed Times or Intervals with Minimum Time for ranges of interest. After determining the type it calls the Parent function
         @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
         @sa TimeSeries_NoLimits_Reporter::Time_Activity()
         */
        void Time_Activity();
    protected:
        /**
         @details Stores in a vector the Fixed Amounts
         * @var TimeSeries_PartLimits_Reporter::AmountPriority
         */
        std::vector<double> AmountPriority;
        
        /**
         @details Stores the minimum Amount limit value for the range of interest
         * @var TimeSeries_PartLimits_Reporter::TSC_Min_Amount
         */
        double TSC_Min_Amount;
        
        /**
         @details Stores the maximum Amount limit value for the range of interest
         * @var TimeSeries_PartLimits_Reporter::TSC_Max_Amount
         */
        double TSC_Max_Amount;
        
        /**
         @details Determines what Amount Limit it crossed and queries the Manager to obtain the adequate interpolations
         * @param TSReport_Limit_a of type double
         * @param TSReport_Limit_b of type double
         * @param active of type bool
         * @sa TimeSeries_PartLimits_Reporter::Is_Within_Limits()
         */
        void Observing_Amount(double TSReport_Limit_a, double TSReport_Limit_b, bool active);
        
        /** 
         @details Determines if the Test Value is within limits
         * @param Limit_Min_vpar of type double
         * @param Limit_Max_vpar of type double
         * @param Test_Value_vpar of type double
         */
        inline bool Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar);
        
        double EstimateFlux(double PartAmount_vpar, double Time_vpar);
        double CalculateFlux(double PartAmount_vpar, double Time_vpar);
        double Time_Current;
    };
}}

#endif	/* TimeSeriesAmountsREPORTER_H */

