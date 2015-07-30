//
//  TS_Tolerance.h
//  TimeSeries
//
//  Created by Iratxo on 3/20/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_Excluders_h
#define TimeSeries_Excluders_h


struct Absolute {
    Absolute(){}
    
    Absolute(double tolerance_parameter):
    tolerance_parameter(tolerance_parameter){}
    
    bool isNovel(const Datapoint& current, const Datapoint& previous) {
        return tolerance_parameter <= fabs(previous.value - current.value);
    }
private:
    double tolerance_parameter;
};

struct Relative {
    Relative(){}
    
    Relative(double tolerance_parameter):
    tolerance_parameter(tolerance_parameter){}
    
    bool isNovel(const Datapoint& current, const Datapoint& previous) {
        if(current.value == 0 && previous.value == 0) return false;
        return previous.value == 0 || tolerance_parameter/100 <= fabs(previous.value - current.value)/fabs(previous.value);
    }
private:
    double tolerance_parameter;
};

struct Magnitudinal {
    Magnitudinal(){}

    Magnitudinal(double tolerance_parameter):
    tolerance_parameter(tolerance_parameter){}
    
    bool isNovel(const Datapoint& current, const Datapoint& previous) {
        if(current.value == 0 && previous.value == 0) return false;
        return previous.value == 0 || current.value/previous.value <= 0 || tolerance_parameter <= fabs(log10(current.value/previous.value));
    }
private:
    double tolerance_parameter;
};

template<typename Tolerance>
struct ZeroOrderPredictor {
    
    ZeroOrderPredictor(){}
    
    ZeroOrderPredictor(double tolerance_parameter):
    tolerance(tolerance_parameter){}
    
    void update(Datapoint input, DatapointQueue& output) {
        if(!basepoint.isInitialized()){
            basepoint = input;
            output.report(input);
            return;
        }
        if(tolerance.isNovel(input, basepoint)){
            output.report(input);
            basepoint = input;
        }
    }
    
    void forceUpdate(Datapoint input, DatapointQueue& output) {
        output.report(input);
        basepoint = input;
    }
private:
    Tolerance tolerance;
    Datapoint basepoint;
};

template<typename Tolerance>
struct FirstOrderPredictor {
    
    FirstOrderPredictor(){}
    
    FirstOrderPredictor(double tolerance_parameter):
    tolerance(tolerance_parameter){}
    
    void update(Datapoint input, DatapointQueue& output){
        if(predictors.size() < 2) {
            predictors.push_back(input);
            output.report(input);
            return;
        }
        
        if(tolerance.isNovel(extrapolate(input), input)){
            output.report(input);
            predictors[0] = predictors[1];
            predictors[1] = input;
        }
    }
    
    void forceUpdate(Datapoint input, DatapointQueue& output) {
        output.report(input);
        predictors[0] = predictors[1];
        predictors[1] = input;
    }
    
private:
    Datapoint extrapolate(Datapoint current) {
        current.value = predictors[0].value + ((current.time - predictors[0].time)/(predictors[1].time - predictors[0].time))*(predictors[1].value - predictors[0].value);
        return current;
    }
    
    Tolerance tolerance;
    std::vector<Datapoint> predictors;
};

template<typename Tolerance>
struct FirstOrderInterpolator {
    // TODO: WARNING, the clear() command in vector is too slow for use with Stochastic Simulations, needs optimization.
    
    FirstOrderInterpolator(){}
    
    FirstOrderInterpolator(double tolerance_parameter):
    tolerance(tolerance_parameter){}
    
    void update(Datapoint input, DatapointQueue& output) {
        if(!basepoint.isInitialized()){
            basepoint = input;
            output.report(input);
            return;
        }
        
        for(size_t i = 0; i < values.size(); i++){
            auto datapoint = Datapoint(times[i], values[i]);
            if(tolerance.isNovel(interpolate(datapoint, input), datapoint)){

                datapoint.time  = times.back();
                datapoint.value = values.back();
                
                output.report(datapoint);
                basepoint = datapoint;
                
                clearFittedPoints();
                fitDatapoint(input);

                return;
            }
        }
        fitDatapoint(input);
    }
    
    void forceUpdate(Datapoint input, DatapointQueue& output) {
        auto datapoint = Datapoint(times.back(), values.back());
        output.report(datapoint);
        basepoint = datapoint;
        
        clearFittedPoints();
        fitDatapoint(input);
    }
    
private:
    
    void fitDatapoint(Datapoint& input){
        if(predictors.size() < 2) {
            predictors.push_back(input);
        }
        else if(tolerance.isNovel(extrapolate(input), input)){
            predictors[0] = predictors[1];
            predictors[1] = input;
            
            times.push_back(input.time);
            values.push_back(input.value);
        }
    }
    
    void clearFittedPoints(){  //swap() instead of clear() is used because swap is O(1) and clear is O(n)
        std::vector<double> empty_times;
        std::vector<double> empty_values;
        
        std::swap(times, empty_times);
        std::swap(values,empty_values);
    }
    
    Datapoint interpolate(Datapoint tested, Datapoint& current) {
        tested.value = basepoint.value + ((tested.time - basepoint.time)*(current.value - basepoint.value))/(current.time - basepoint.time);
        return tested;
    }
    
    Datapoint extrapolate(Datapoint current) {
        current.value = predictors[0].value + ((current.time - predictors[0].time)/(predictors[1].time - predictors[0].time))*(predictors[1].value - predictors[0].value);
        return current;
    }
    
    Tolerance tolerance;
    Datapoint basepoint;
    std::vector<double> values;
    std::vector<double> times;
    
    std::vector<Datapoint> predictors;
};


#endif
