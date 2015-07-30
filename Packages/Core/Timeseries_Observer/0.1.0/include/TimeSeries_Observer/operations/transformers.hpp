//
//  transformers.hpp
//  Unified
//
//  Created by Iratxo on 5/7/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef Unified_converters_hpp
#define Unified_converters_hpp



class ForwardDifference {
public:
    ForwardDifference(size_t queue_size):
    queue_size(queue_size),
    value_sum(0),
    time_sum(0),
    squared_time_sum(0),
    product_sum(0){}
    
    bool calculate(Datapoint &input){
        if(queue.empty()) previous.time = input.time;
        queue.push(input);
        
        value_sum += input.value;
        time_sum += input.time;
        squared_time_sum += pow(input.time,2);
        product_sum += input.time*input.value;
        
        if(queue.size() > queue_size){
            value_sum -= queue.front().value;
            time_sum -= queue.front().time;
            squared_time_sum -= queue.front().time*queue.front().time;
            product_sum -= queue.front().time*queue.front().value;
            queue.pop();
        }
        if(queue.size() == 1) return false;
    
        //input.time = queue.back().time + (queue.front().time - queue.back().time)/2;
        input.value = (product_sum - (time_sum*value_sum)/queue.size())/(squared_time_sum -(pow(time_sum,2)/queue.size()));
        return true;
    }
    
private:
    
    std::queue<Datapoint> queue;
    size_t queue_size;
    double value_sum;
    double time_sum;
    double squared_time_sum;
    double product_sum;
    Datapoint previous;
};


class Derivative {
public:
    Derivative(size_t order, size_t queue_size){
        while(order != 0){
            differences.emplace_back(queue_size);
            order--;
        }
    }
    
    void update(Datapoint input, DatapointQueue& output){
        for(auto& difference : differences){
            if(difference.calculate(input)) output.report(input);
        }
    }
private:
    std::vector<ForwardDifference> differences;
};

class IntegralDiscrete {
public:
    IntegralDiscrete():
    integral(0),
    previous({-1,-1}){}
    
    void update(Datapoint input, DatapointQueue& output){
        if(previous.time == -1){
            previous = input;
            return;
        }
        integral += integrate(input);
        previous = input;
        output.report(Datapoint(input.time, integral));
    }
    
protected:
    virtual double integrate(Datapoint input) {
        return previous.value*(input.time - previous.time);
    }
    
    double integral;
    Datapoint previous;
};

class IntegralContinuous : public IntegralDiscrete {
public:
    virtual double integrate(Datapoint input) {
        auto b = ((input.time - previous.time)*(input.value - previous.value))/2;
        return previous.value*(input.time - previous.time) + b;
    }
};

#endif
