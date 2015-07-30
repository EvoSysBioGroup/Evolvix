//
//  interpolators.hpp
//  Unified
//
//  Created by Iratxo on 5/7/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_interpolators_hpp
#define TimeSeries_interpolators_hpp


    
class InterpolatorContinuous {
public:
    InterpolatorContinuous() :
    current_index(0)
    {
        outputs.emplace_back(-1,-1);
        outputs.emplace_back(-1,-1);
    }
    
    Datapoint getCurrent(){return outputs[current_index];}
    Datapoint getPrevious(){return outputs[!current_index];}
    
    double interpolateTime(double value){
        return interpolate(value,
                           outputs[current_index].value, outputs[!current_index].value,
                           outputs[current_index].time, outputs[!current_index].time);
    }
    
    double interpolateValue(double time){
        return interpolate(time,
                           outputs[current_index].time,outputs[!current_index].time,
                           outputs[current_index].value, outputs[!current_index].value);
    }
    
    bool setInput(Datapoint input){
        current_index = !current_index;
        outputs[current_index] = input;
        return (outputs[!current_index].time != -1) ? true : false;
    }
    
private:
    std::vector<Datapoint> outputs;
    bool current_index;
    
    double interpolate(double knownlimit_a,
                       double nextpoint_a, double lastpoint_a,
                       double nextpoint_b, double lastpoint_b) {
        return (((knownlimit_a - lastpoint_a)*(nextpoint_b - lastpoint_b))
                / (nextpoint_a - lastpoint_a))
        + lastpoint_b;
    }
};



#endif
