//
//  time.h
//  Unified
//
//  Created by Iratxo on 5/20/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_timelimiter_hpp
#define TimeSeries_timelimiter_hpp

#include "TimeSeries_Observer/operations/interpolators.hpp"


template<typename Interpolator>
class TimeFix {
public:
    TimeFix(){}
    
    TimeFix(TimeQueue times):
    times(times){}
    
    TimeFix(Limits time_limits){
        if(time_limits.min != -INF) times.push(time_limits.min);
        if(time_limits.max !=  INF) times.push(time_limits.max);
    }
    
    virtual void update(Datapoint input, DatapointQueue& output){
        if(times.empty() || !interpolator.setInput(input)) return;
        
        while(times.top() <= input.time){
            output.report(Datapoint(times.top(), interpolator.interpolateValue(times.top())));
            if(!updateTime()) break;
        }
    }
    
protected:
    virtual bool updateTime(){
        times.pop();
        return !times.empty();
    }
    
    Interpolator interpolator;
    TimeQueue times;
};

class TimeRange {
public:
    TimeRange(Limits limits):
    time_limits(limits) {}
    
    virtual void update(Datapoint input, DatapointQueue& output){
        if(time_limits.isInRange(input.time)) {
            output.report(input);
        }
    }
protected:
    Limits time_limits;
};

template<typename Interpolator>
class TimeLimiter : protected TimeRange, protected TimeFix<Interpolator> {
public:
    
    TimeLimiter(Limits time_limits) :
    TimeRange(time_limits),
    TimeFix<Interpolator>(time_limits)
    {}
    
    virtual void update(Datapoint input, DatapointQueue& output){
        TimeFix<Interpolator>::update(input,output);
        TimeRange::update(input,output);
    }
};

template<typename Interpolator>
class TimeGetter : protected TimeFix<Interpolator> {
public:
    TimeGetter(TimeQueue times):
    TimeFix<Interpolator>(times){}
    
    virtual void update(Datapoint input, DatapointQueue& output){
        output.report(input);
        TimeFix<Interpolator>::update(input,output);
    }
};

template<typename Interpolator>
class TimeDiscretizer : protected TimeFix<Interpolator> {
public:
    TimeDiscretizer(double interval_size):
    TimeFix<Interpolator>(),
    interval_time(-INF),
    interval_size(interval_size){}
    
    void update(Datapoint input, DatapointQueue& output){
        if(interval_time == -INF){
            output.report(Datapoint(input));
            interval_time = input.time;
            interval_time += interval_size;
            this->times.push(interval_time);
        }
        
        if(!this->interpolator.setInput(input)) return;
        
        while(this->times.top() <= input.time){
            output.report(Datapoint(this->times.top(), this->interpolator.interpolateValue(this->times.top())));
            if(!updateTime()) break;
        }
    }
    
protected:
    virtual bool updateTime(){
        this->times.pop();
        interval_time += interval_size;
        this->times.push(interval_time);
        
        return !this->times.empty();
    }
    double interval_time;
    double interval_size;
};


#endif
