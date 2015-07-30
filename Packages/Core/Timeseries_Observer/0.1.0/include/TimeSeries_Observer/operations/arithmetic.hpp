//
//  arithmetic.hpp
//  TimeSeries
//
//  Created by Iratxo on 8/1/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_arithmetic_hpp
#define TimeSeries_arithmetic_hpp


#include "muParser/muParser.h"


    struct Arithmetic {
        Arithmetic(mu::Parser muexpression):
        muexpression(muexpression){
            mu::varmap_type used_variables = this->muexpression.GetUsedVar();
            for(auto& used_var : used_variables) {
                this->muexpression.DefineVar(used_var.first, &input_values[used_var.first]);
            }
        }
        
        void update(MappedDatapoints mapped_inputs, DatapointQueue& output){
            auto current = mapped_inputs.begin()->second;
            Datapoint datapoint;
            for(auto input : mapped_inputs){
                datapoint = input.second;
                
                if(!equalTime(datapoint, current)){
                    std::cout << "INVALID operation: Time does not match: " << datapoint.time << " != " << current.time << std::endl;
                    return;
                }
                
                input_values[input.first->name] = datapoint.value;
            }
            
            try {
                datapoint.value = muexpression.Eval();
                output.report(datapoint);
            } catch(mu::Parser::exception_type &e) {
                std::cout << e.GetMsg() << std::endl;
                return;
            }
        }
        
    private:
        std::map<SymbolName, double> input_values;
        mu::Parser muexpression;
    };

#endif
