//
//  value.hpp
//  Unified
//
//  Created by Iratxo on 5/20/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_valuelimiter_hpp
#define TimeSeries_valuelimiter_hpp


template<typename Interpolator>
class ValueFix {
public:
    ValueFix(){}
    
    ValueFix(ValueSet fixed_values) :
    fixed_values(fixed_values){}
    
    ValueFix(Limits value_limits){
        if(value_limits.min != -INF) fixed_values.insert(value_limits.min);
        if(value_limits.max !=  INF) fixed_values.insert(value_limits.max);
    }
    
    void update(Datapoint input, DatapointQueue& output){
        if(!interpolator.setInput(input)){
            auto itlow = fixed_values.lower_bound(input.value);
            if(itlow != fixed_values.end() && input.value == *itlow){
                output.report(input);
            }
            return;
        }
        
        auto previous = interpolator.getPrevious().value;
        auto itlow = fixed_values.lower_bound(previous);
        auto itup = fixed_values.upper_bound(input.value);
        
        if(itlow != fixed_values.end() && previous == *itlow) return;

        if(previous > input.value){
            itlow = fixed_values.lower_bound(input.value);
            itup = fixed_values.upper_bound(previous);
        }
        
        for(;itlow != itup; itlow++){
            output.report(Datapoint(interpolator.interpolateTime(*itlow), *itlow));
        }
    }
    
protected:
    Interpolator interpolator;
    ValueSet fixed_values;
};

class ValueRange {
public:
    ValueRange(Limits limits):
    value_limits(limits) {}
    
    virtual void update(Datapoint input, DatapointQueue& output){
        if(value_limits.isInRange(input.value)) output.report(input);
    }
    
protected:
    Limits value_limits;
};

template<typename Interpolator>
class ValueLimiter : public ValueRange, public ValueFix<Interpolator> {
public:
    ValueLimiter(Limits value_limits) :
    ValueRange(value_limits),
    ValueFix<Interpolator>(value_limits){}
    
    void update(Datapoint input, DatapointQueue& output){
        ValueFix<Interpolator>::update(input,output);
        ValueRange::update(input,output);
    }
};

template<typename Interpolator>
class ValueGetter : protected ValueFix<Interpolator> {
public:
    ValueGetter(ValueSet values):
    ValueFix<Interpolator>(values){}
    
    virtual void update(Datapoint input, DatapointQueue& output){
        output.report(input);
        ValueFix<Interpolator>::update(input,output);
    }
};

template<typename Interpolator>
class ValueDiscretizer {
public:
    ValueDiscretizer(double interval_size):
    interval_size(interval_size),
    interval_value(-INF){}
    
    virtual void update(Datapoint input, DatapointQueue& output){
        if(interval_value == -INF){
            interval_value = input.value;
            output.report(input);
        }
        
        if(!interpolator.setInput(input)) return;

        auto delta = input.value - interval_value;
        if(interval_size <= fabs(delta)){
            if(delta < 0){
                while((interval_value - interval_size) >= input.value){
                    interval_value -= interval_size;
                    output.report(Datapoint(interpolator.interpolateTime(interval_value), interval_value));
                }
            } else {
                while((interval_value + interval_size) <= input.value){
                    interval_value += interval_size;
                    output.report(Datapoint(interpolator.interpolateTime(interval_value), interval_value));
                }
            }
        }
    }
    
private:
    double interval_size;
    double interval_value;
    Interpolator interpolator;
};

#endif
