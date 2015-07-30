//
//  processor.h
//  TimeSeries
//
//  Created by Iratxo on 7/26/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_cppapi_h
#define TimeSeries_cppapi_h

#include "TimeSeries_Observer/apis/instruction.hpp"
#include "muParser/muParser.h"

namespace tag {
    struct Calculate{};
    struct Limit{};
    struct Exclude{};
    struct Derive{};
    struct Integrate{};
    struct Discretize{};
    struct Get{};
}

Operation Operate(SymbolContainer_ptr symbol_memory,
                  tag::Calculate,
                  std::string output_name,
                  std::string expression){
    
    mu::Parser muexpression;
    muexpression.SetExpr(expression);
    mu::varmap_type used_variables = muexpression.GetUsedVar();
    
    auto output_symbol = symbol_memory->at(output_name);
    
    std::vector<Symbol_ptr> input_symbols;
    for (auto& used_var : used_variables){
        auto input_symbol = symbol_memory->at(used_var.first);
        input_symbols.push_back(input_symbol);
    }
    
    Operation operation("Calculate");
    operation.addArgument(output_symbol);
    operation.addArgument(input_symbols);
    operation.addArgument(expression);
    return operation;
}

Operation Operate(SymbolContainer_ptr symbol_memory,
                  tag::Derive,
                  std::string output_name,
                  std::string input_name,
                  uint64_t order,
                  uint64_t queue_size){
    
    auto output_symbol = symbol_memory->at(output_name);
    auto input_symbol = symbol_memory->at(input_name);
    
    Operation operation("Derive");
    operation.addArgument(output_symbol);
    operation.addArgument(input_symbol);
    operation.addArgument(order);
    operation.addArgument(queue_size);
    return operation;
}

Operation Operate(SymbolContainer_ptr symbol_memory,
                  tag::Derive,
                  uint64_t order,
                  uint64_t queue_size){
    
    Operation operation("Derive");
    operation.addArgument("DeriveAll");
    operation.addArgument("DeriveAll");
    operation.addArgument(order);
    operation.addArgument(queue_size);
    return operation;
}

Operation Operate(SymbolContainer_ptr symbol_memory,
                  tag::Integrate,
                  std::string output_name,
                  std::string input_name,
                  std::string integrate_type){
    
    auto output_symbol = symbol_memory->at(output_name);
    auto input_symbol = symbol_memory->at(input_name);
    
    Operation operation("Integrate");
    operation.addArgument(output_symbol);
    operation.addArgument(input_symbol);
    operation.addArgument(integrate_type);
    return operation;
}

Operation Operate(SymbolContainer_ptr symbol_memory,
                  tag::Integrate,
                  std::string integrate_type){
    
    Operation operation("Integrate");
    operation.addArgument("IntegrateAll");
    operation.addArgument("IntegrateAll");
    operation.addArgument(integrate_type);
    return operation;
}

Operation Operate(SymbolContainer_ptr symbol_memory,
                  tag::Exclude,
                  std::string excluder_type,
                  double      tolerance_value){
    
    Operation operation("Exclude");
    operation.addArgument(excluder_type);
    operation.addArgument(tolerance_value);
    return operation;
}

Operation Operate(SymbolContainer_ptr symbol_memory,
                  tag::Limit,
                  std::string axis,
                  std::string type_of_limit,
                  std::vector<double> float64list,
                  uint64_t    include_limits,
                  std::string interpolator_type){
    
    Operation operation(axis);
    
    operation.addArgument(type_of_limit);
    operation.addArgument(float64list);
    operation.addArgument(include_limits);
    operation.addArgument(interpolator_type);
    return operation;
}

Operation Operate(SymbolContainer_ptr symbol_memory,
                  tag::Discretize,
                  std::string axis,
                  double      interval,
                  std::string interpolator_type){
    
    Operation operation(axis);
    operation.addArgument(interval);
    operation.addArgument(interpolator_type);
    return operation;
}

Operation Operate(SymbolContainer_ptr symbol_memory,
                  tag::Get,
                  std::string axis,
                  std::vector<double> float64list,
                  std::string interpolator_type){
    
    Operation operation(axis);
    operation.addArgument(float64list);
    operation.addArgument(interpolator_type);
    return operation;
}

class CppInstructionParser {
public:
    
    CppInstructionParser() :
    current(nullptr){}
    
    TimeSeriesQuery_ptr getInstruction(){ return std::move(current); }
    
    void defineTimeSeries(TS_Name ts_name, std::string process_type){
        current = std::make_shared<TimeSeriesQuery>();
        current->ts_name = ts_name;
        current->process_type = process_type;
    }
    
    void addToReports(SymbolName name, bool calc){
        auto symbol = symbol_memory->at(name);
        symbol->calculated = calc;
        current->addToReport(symbol);
    }
    template<typename... Args>
    void addToOperations(Args... args){
        Operation operation = Operate(symbol_memory, args...);
        current->addToMentioned(operation.getMentioned());
        current->addOperation(operation);
    }
    
    TimeSeriesQuery_ptr current;
    SymbolContainer_ptr symbol_memory;
};

#endif