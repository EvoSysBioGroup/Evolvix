/* 
 * File:   TimeSeriesReporter.h
 * Author: Iratxo Flores Lorca
 *
 * Created on July 10, 2012, 10:04 PM
 */

#ifndef TIMESERIESCOUNTREPORTER_H
#define	TIMESERIESCOUNTREPORTER_H


#include <math.h>
#include <cstring>
#include <string>
#include <queue>
#include <utility>
#include <vector>
#include "Evolvix_Headers/Tools/TimeSeriesFilters/TimeSeries_Counts_Manager/TimeSeries_Counts_Manager.h"

class TimeSeries_Counts_Manager;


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

/**
 * @brief TimeSeries NoLimits Reporter class.
 * @details TimeSeries_NoLimits_Reporter is the base class in the TimeSeries Counts Reporter Object or TSR. For every part of the system that is going to be observed a TSR is created. This class in particular contains the most general definition of a TSR, one that does not include parameters that observe anything related to Counts. This reporter contain the following parameters:
        size_t Part_ID.
        size_t TS_ID.
        double StartTime.
        double EndTime,
        int ChangesExceeding_Measure,
        double ChangesExceeding_Limit_1,
        double ChangesExceeding_Limit_2,
        double ReportingTime_Interval,
        std::string Record_Counts_When_Crossing_Times.
    In case of having Fixed Times, Interval Times, a Time range of interest, or a combination of those; the TSR will adjust their parameters in order to coordinate with the TimeSeries_Counts_Manager accordingly.
 * @sa TimeSeries_PartLimits_Reporter
 * @sa TimeSeries_Counts_Manager
 */
class TimeSeries_NoLimits_Reporter {

public:
    /**
     * Parent Constructor.
     */
    TimeSeries_NoLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
            double StartTime_vpar, double EndTime_vpar,
            int ChangesExceeding_Measure_vpar, double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
            double ReportingTime_Interval_vpar,
            std::string Record_Counts_When_Crossing_Times_vpar,
            TimeSeries_Counts_Manager& TSM_rpar);    
    /**
     * Destructor.
     */
    virtual ~TimeSeries_NoLimits_Reporter();
    
    /** Returns Part_ID.
     @return Part_ID of type size_t
     @sa TimeSeries_NoLimits_Reporter::Part_ID
     */
    size_t Get_Part_ID() const {return Part_ID;}
    
    /** Returns TS_ID.
     @return TS_ID of type size_t
     @sa TimeSeries_NoLimits_Reporter::TS_ID
     */
    size_t Get_TS_ID() const {return TS_ID;}
    
    /** Determines if the count should be reported according to user Delta measurements.
     @param Time_Global_Current_rpar of type double&
     @sa TimeSeries_NoLimits_Reporter::Within_Delta()
     @sa TimeSeries_NoLimits_Reporter::TS_Report_Observation()
     */
    virtual void Report_Count(const double& Time_Global_Current_rpar);
    
    /** Queries for a count interpolation according to a specific TSC_Min_Time.
     @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
     */
    virtual void Time_Activity() ;
    
    /** Returns TSC_Min_Time.
     @return TSC_Min_Time of type double
     @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
     */
    const double Get_TSC_Min_Time() const { return TSC_Min_Time.second;}
    
    /** Returns TSC_Max_Time.
     @return TSC_Max_Time of type double
     @sa TimeSeries_NoLimits_Reporter::TSC_Max_Time
     */
    const double Get_TSC_Max_Time() const { return TSC_Max_Time;}

    /** Returns TSC_Min_Time.
     @return TSC_Min_Time of type int
     @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
     */
    const int Get_TSC_Min_Time_type() const { return TSC_Min_Time.first ;}
    
    /** If IntervalTime is true, then this method updates every step the IntervalTime by pushing a std::pair Interval_time to the TimePriority
     @sa TimeSeries_NoLimits_Reporter::Interval_time
     @sa TimeSeries_NoLimits_Reporter::TimePriority
     */
    inline void Update_Interval();
    
    /** Returns true if it performed an update. This update is done when a change of limits occur. If there is nothing else to change then a False is returned
     @return type bool;
     @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
     @sa TimeSeries_NoLimits_Reporter::Update_Interval()
     */
    bool Update_TSC();
  
    
protected:
     /** A vector container with a priority_queue adaptor containing pairs of type (int,double) the "int" contains the type of Time_Min_Limit is using (Fixed Time, Minimum range Time, and Interval Time) the "double" contains the Time value. The priority_queue sorts the pair by its Time values with the smallest value at the top. It uses the "int" to identify the Limit the class is dealing and peform the adequate operations for the specific type.
     * @ var TimePriority
     * @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
     * @sa TimeSeries_NoLimits_Reporter::TimePriority
     */
    PQ TimePriority;
    
    /** True if the TSR is within range of interest, false if not
     * @var TimeSeries_NoLimits_Reporter::Active_Part_Reporting
     */
    bool Active_Part_Reporting;
    
    /** True if its the TSR has Fixed Counts, false if not
     * @var TimeSeries_NoLimits_Reporter::FixedCount
     */
    bool FixedCount;

    /** True if its the TSR is set with IntervalTimes instead of a range of interest.
     * @var TimeSeries_NoLimits_Reporter::IntervalTime
     */
    bool IntervalTime;
   
    /** Reference to the TimeSeries_Counts_Manager.
     * @var TimeSeries_NoLimits_Reporter::TSM_ref
     */
    TimeSeries_Counts_Manager* TSM_ref;
    
    /** Stores the Part_ID value
     * @var TimeSeries_NoLimits_Reporter::Part_ID
     */
    size_t Part_ID;
    
    /** Stores the TS_ID value
     * @var TimeSeries_NoLimits_Reporter::TS_ID
     */
    size_t TS_ID;
    
    /** Its the type of Delta that is going to be used before reporting
     * Type 0 = Relative
     * Type 1 = Absolute
     * Type 2 = Error of Magnitude
     * @var TimeSeries_NoLimits_Reporter::TS_ID
     * @sa TimeSeries_NoLimits_Reporter::Delta_type
     */
    int Delta_type;
    
    /** Stores the Delta_Count value
     * @var TimeSeries_NoLimits_Reporter::Delta_Count
     */
    double Delta_Count;
    
    /** Stores the size of the Time Interval
     * @var TimeSeries_NoLimits_Reporter::ReportingTime_Interval
     */
    double ReportingTime_Interval;
    
    /** Stores the current count value.
     * @var TimeSeries_NoLimits_Reporter::PartCounter_LastTimeStep
     */
    double PartCounter_Current;
    
    /** Stores the count value of the last time step.
     @sa TimeSeries_NoLimits_Reporter::PartCounter_Current
     */
    double PartCounter_LastTimeStep;
    
    /** Stores the Minimum Time limit value (double) with its type (int). This pairs are contained in a priority queue that sorts values by its smallest at the top. Access to each values are obtained by calling TSC_Min_Time.second or value, and TSC_Min_Time.first for type.
     * Type 0 = Range of Interest minimum time value
     * Type 1 = Interval Time
     * Type 2 = Fixed Time
     @sa TimeSeries_NoLimits_Reporter::TimePriority
     @sa TimeSeries_NoLimits_Reporter::Interval_time
     */
    std::pair<int, double> TSC_Min_Time;
    
    /** Stores the Maximum Time limit value
     * @var TimeSeries_NoLimits_Reporter::TSC_Max_Time
     */
    double TSC_Max_Time;
    
    /** This type of pair is always = 2 and goes into the priority queue as well. The reason why they need to be independent is because TSR needs to update the Interval_time to on every step, regardless if it gets reported or not.
     * @var TimeSeries_NoLimits_Reporter::Interval_time
     */
    std::pair<int, double> Interval_time;
    
    /** This function takes a Time and Count and reports it to the TimeSeries_Counts_Manager. This is the output that gets produced after discriminating the data
     * @param ReportTime_vpar of type double
     * @param ReportCount_vpar of type double
     */
    inline void TS_Report_Observation(double ReportTime_vpar, double ReportCount_vpar);
    
    /** This function determines if the Counts should be reported according to the Delta the user specified. Returns true if the count should be reported and false if not.
     *      @sa TimeSeries_NoLimits_Reporter::Report_Count()
     */
    inline bool Within_Delta(); 
};

/** 
 * @brief TimeSeries PartLimits Reporterclass.
 * @details TimeSeries_PartLimits_Reporter is the inherited class of TimeSeries_NoLimits_Reporter. The extension is due to including the following Count related Parameters into consideration:
        double LowerLimit_Value_vpar,
        double UpperLimit_Value_vpar,
        std::string Record_Times_When_Crossing_Counts,
 These parameters are unique to this class and the rest are passed to the Parent class.
 */
class TimeSeries_PartLimits_Reporter : public TimeSeries_NoLimits_Reporter {
public:
    
    /**
     * Destructor.
     */
    virtual ~TimeSeries_PartLimits_Reporter();
    
    /**
     * Child Constructor.
     */
    TimeSeries_PartLimits_Reporter(size_t Part_ID_vpar, size_t TS_ID_vpar,
        double StartTime_vpar, double EndTime_vpar,
        double LowerLimit_Value_vpar, double UpperLimit_Value_vpar,
        int ChangesExceeding_Measure_vpar, double ChangesExceeding_Limit_1_vpar, double ChangesExceeding_Limit_2_vpar,
        double ReportingTime_Interval_vpar,
        std::string Record_Counts_When_Crossing_Times_vpar,
        std::string Record_Times_When_Crossing_Counts,
        TimeSeries_Counts_Manager& TSM_rpar);
    
    /** Overides The parent function Report_Count(). It Determines if the count should be reported according to a Delta and also according the Lower and Upper Limit Values.
     @param Time_Global_Current_rpar of type double&
     @sa TimeSeries_NoLimits_Reporter::Within_Delta()
     @sa TimeSeries_NoLimits_Reporter::TS_Report_Observation()
     @sa TimeSeries_NoLimits_Reporter::Report_Count()
     */
    void Report_Count(const double& Time_Global_Current_rpar);
    
    /** Overides The parent function Time_Activity(). Determines what type of Time limits are currently settled and acts accordingly. The purpose of this is not to confuse Fixed Times or Intervals with Minimum Time for ranges of interest. After determining the type it calls the Parent function
     @sa TimeSeries_NoLimits_Reporter::TSC_Min_Time
     @sa TimeSeries_NoLimits_Reporter::Time_Activity()
     */
    void Time_Activity();
protected:
    /** Stores in a vector the Fixed counts
     * @var TimeSeries_PartLimits_Reporter::CountPriority
     */
    std::vector<double> CountPriority;
    
    /** Stores the minimum Count limit value for the range of interest
     * @var TimeSeries_PartLimits_Reporter::TSC_Min_Count
     */
    double TSC_Min_Count;
    
    /** Stores the maximum Count limit value for the range of interest
     * @var TimeSeries_PartLimits_Reporter::TSC_Max_Count
     */
    double TSC_Max_Count;
    
    /** Determines what count Limit it crossed and queries the Manager to obtain the adequate interpolations
     * @param TSReport_Limit_a of type double
     * @param TSReport_Limit_b of type double
     * @param active of type bool
     * @sa TimeSeries_PartLimits_Reporter::Is_Within_Limits()
     */
    void Observing_Count(double TSReport_Limit_a, double TSReport_Limit_b, bool active);
    
    /** Determines if the Test Value is within limits
     * @param Limit_Min_vpar of type double
     * @param Limit_Max_vpar of type double
     * @param Test_Value_vpar of type double
     */
    inline bool Is_Within_Limits(double Limit_Min_vpar, double Limit_Max_vpar, double Test_Value_vpar);
   
};

#endif	/* TIMESERIESCOUNTREPORTER_H */

