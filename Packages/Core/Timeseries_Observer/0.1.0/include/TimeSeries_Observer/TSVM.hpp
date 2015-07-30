//
//  observer.hpp
//  TimeSeries_Observer
//
//  Created by Iratxo on 5/7/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_Observer_hpp
#define TimeSeries_Observer_hpp

#include <tuple>
#include <sstream>
#include <vector>
#include <list>
#include <iostream>
#include <queue>
#include <map>
#include <unordered_map>
#include <set>
#include <cfloat>
#include <algorithm>
#include <cmath>
#include <stack>

#include "TimeSeries_Observer/interpreter/processor.hpp"

namespace TimeSeriesObserver {
    class Observer {
    public:
        Observer():
        simulation_time(std::make_shared<double>(-1)),
        processor(simulation_time){}
        
        template<typename DrainType>
        void setDrainClass(DrainType& input_values){
            drain_static = std::make_shared<DrainClass<DrainType>>(input_values);
        }
        
        void report(const double& time){
            *simulation_time = time;
            for(auto& process : process_queries) process->execute();
        }

        void reportWithHint(const double& time, const std::vector<Symbol_ptr>& symbols){
            *simulation_time = time;
            for(auto& process : process_queries){
                if(process->process_type == "Simultaneously"){
                    process->execute();
                } else {
                    process->execute(symbols);
                }
            }
        }
        
        void insertQuery(TimeSeriesQuery_ptr query){
            process_queries.push_back(processor.build(query));
        }
        
    private:
        std::shared_ptr<double> simulation_time;
        
        std::vector<Query_ptr> process_queries;
        QueryParser processor;
    };
}
#endif
