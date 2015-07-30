//
//  interpreter.hpp
//  Unified
//
//  Created by Iratxo on 5/23/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef Unified_interpreter_hpp
#define Unified_interpreter_hpp

#include "TimeSeries_Observer/components/auxiliary.hpp"
#include "TimeSeries_Observer/components/source.hpp"
#include "TimeSeries_Observer/components/drain.hpp"
#include "TimeSeries_Observer/components/blocks.hpp"
#include "TimeSeries_Observer/components/query.hpp"

#include "TimeSeries_Observer/operations/excluders.hpp"
#include "TimeSeries_Observer/operations/timelimiter.hpp"
#include "TimeSeries_Observer/operations/valuelimiter.hpp"
#include "TimeSeries_Observer/operations/transformers.hpp"
#include "TimeSeries_Observer/operations/arithmetic.hpp"
#include "TimeSeries_Observer/operations/excluders.hpp"
    
struct QueryParser {
    
    QueryParser(std::shared_ptr<double> simulation_time):
    simulation_time(simulation_time){
        defineOperationArgs();
        defineTimeLimiterArgs();
        definteValueLimiterArgs();
        defineExcluderArgs();
    }

    Query_ptr build(TimeSeriesQuery_ptr& instruction){
        try {
        createProcess(instruction);
        addHeads(instruction->getModelInputs());
        addOperations(instruction->getOperations());
        addTails(instruction->getReportedIDs());
        return current_process;
            
        } catch (std::logic_error e){
            throw std::logic_error(fail(e.what()));
        }
    }
    
private:

    enum ReportLimits {
        exclude_limits = 0,
        include_limits = 1
    };
    std::shared_ptr<double> simulation_time;
    Query_ptr current_process;
    std::string process_type;
    
    void createProcess(TimeSeriesQuery_ptr& query){
        current_process = std::make_shared<Query>(query->ts_name, query->process_type);
        process_type = query->process_type;
    }
    
    void addHeads(std::vector<Symbol_ptr> model_inputs){
        current_process->insertHead(model_inputs, simulation_time);
    }

    void addTails(std::vector<Symbol_ptr>& output_ids){
        try {
            current_process->insertTail(output_ids);
        } catch(std::logic_error e) {
            std::stringstream msg;
            msg << "Failure at parsing \"Report\": " << std::endl;
            msg << "\t\t\"";
            auto i = output_ids.size();
            for(auto symbol : output_ids){
                i--;
                msg << symbol->name;
                if(i != 0) msg << ", ";
            }
            msg << "\"" << std::endl << "\t\t" << e.what() << std::endl;
            
            throw std::logic_error(msg.str());
        }
    }
    
    void addOperations(std::vector<Operation>& operations){

        for(auto operation : operations){
            try {
                operation_function_syntax[operation.name](operation);
            } catch(std::logic_error e) {
                std::stringstream msg;
                msg << "Failure at Operation \"" << operation.name << "\"" << std::endl;
                msg << e.what() << std::endl;
                throw std::logic_error(msg.str());
            }
            
        }
        process_type.clear();
    }
    
    void Calculate(Operation& operation){
        auto output_symbol = operation[0].getSymbol();
        auto input_symbols = operation[1].getSymbolList();
        auto expression    = operation[2].getString();

        mu::Parser muexpression;
        muexpression.SetExpr(expression);
        
        current_process->insertMultiInputOperation<Arithmetic>(output_symbol, input_symbols, muexpression);
    }
    
    void LimitTime(Operation& operation){
        auto type_of_limit     = operation[0].getString();
        auto limit_values      = operation[1].getDoubleList();
        auto include_limits    = operation[2].getUint();
        auto interpolator_type = operation[3].getString();
        
        time_limiter_syntax[type_of_limit][include_limits](limit_values);
    }
    
    void LimitValue(Operation& operation){
        auto type_of_limit     = operation[0].getString();
        auto limit_values      = operation[1].getDoubleList();
        auto include_limits    = operation[2].getBool();
        auto interpolator_type = operation[3].getString();
        
        value_limiter_syntax[type_of_limit][include_limits](limit_values);
    }
    
    template<typename LimiterType, typename LimitType>
    void insertLimiter(std::vector<double> limit_values){
        current_process->insertAllOperation<LimiterType>(LimitType(limit_values));
    }

    template<typename LimiterType, typename LimitType>
    void insertRange(std::vector<double> limit_values){
        current_process->insertAllOperation<LimiterType>(LimitType(limit_values));
    }
    
    void Derive(Operation& operation){
        auto   output_symbol = operation[0].getSymbol();
        auto   input_symbol  = operation[1].getSymbol();
        size_t order         = operation[2].getUint();
        size_t queue_size    = operation[3].getUint();
        
        if(output_symbol->name == "DeriveAll"){
            current_process->insertAllOperation<Derivative>(order, queue_size);
        } else if(output_symbol != input_symbol){
            current_process->insertOperation<Derivative, size_t, size_t>(output_symbol, input_symbol, order, queue_size);
        } else {
            current_process->insertOperation<Derivative>(output_symbol, order, queue_size);
        }
    }
    
    void Integrate(Operation& operation){
        auto output_symbol   = operation[0].getSymbol();
        auto input_symbol    = operation[1].getSymbol();
        auto integrate_type  = operation[2].getString();
        
        if(output_symbol->name == "IntegrateAll"){
            if(integrate_type == "Discrete"){
                current_process->insertAllOperation<IntegralDiscrete>();
            } else {
                current_process->insertAllOperation<IntegralContinuous>();
            }
        } else if(output_symbol != input_symbol){
            if(integrate_type == "Discrete"){
                current_process->insertIntegralOperation<IntegralDiscrete>(output_symbol, input_symbol);
            } else {
                current_process->insertIntegralOperation<IntegralContinuous>( output_symbol,input_symbol);
            }
        } else {
            if(integrate_type == "Discrete"){
                current_process->insertOperation<IntegralDiscrete>(output_symbol);
            } else {
                current_process->insertOperation<IntegralContinuous>(output_symbol);
            }
        }
    }
            
    void Exclude(Operation& operation){
        auto excluder_type   = operation[0].getString();
        auto tolerance_value = operation[1].getDouble();
        try {
            excluder_syntax[excluder_type](tolerance_value);
        } catch(std::exception e){
            
            throw std::logic_error("\t\t Excluder \"" + excluder_type + "\" is invalid or does not exist");
        }
    }
    
    template<typename ExcluderType>
    void insertExcluder(double tolerance_value){
        
        if(process_type == "Simultaneously"){
            current_process->insertSyncOperation<ExcluderType>(tolerance_value);
            return;
        } // Independently
        current_process->insertAllOperation<ExcluderType>(tolerance_value);
    }
    
    template<typename DiscretizerType>
    void Discretize(Operation& operation){
        auto interval          = operation[0].getDouble();
        auto interpolator_type = operation[1].getString();
        
        current_process->insertAllOperation<DiscretizerType>(interval);
    }
    
    template<typename Getter, typename Input>
    void Get(Operation& operation){
        auto fixed_values      = operation[0].getDoubleList();
        auto interpolator_type = operation[1].getString();
        
        current_process->insertAllOperation<Getter>(Fixed<Input>(fixed_values));
    }
    
    std::string fail(std::string detail_failure){
        std::stringstream full_error;
        full_error << "TSO PROCESSOR ERROR: " << std::endl;
        full_error << "\t" << "TimeSeries Query \"" << current_process->ts_name << "\" of type \"" << current_process->process_type << "\" is invalid:" << std::endl;
        full_error << "\t\t" << detail_failure << std::endl;
        return full_error.str();
    }
    
    void defineOperationArgs(){
        operation_function_syntax["Calculate"]       = [this](Operation& exp){ Calculate(exp);};
        operation_function_syntax["LimitTime"]       = [this](Operation& exp){ LimitTime(exp);};
        operation_function_syntax["LimitValue"]      = [this](Operation& exp){ LimitValue(exp);};
        operation_function_syntax["Exclude"]         = [this](Operation& exp){ Exclude(exp);};
        operation_function_syntax["Derive"]          = [this](Operation& exp){ Derive(exp);};
        operation_function_syntax["Integrate"]       = [this](Operation& exp){ Integrate(exp);};
        operation_function_syntax["DiscretizeTime"]  = [this](Operation& exp){ Discretize<TimeDiscretizer<InterpolatorContinuous>>(exp);};
        operation_function_syntax["DiscretizeValue"] = [this](Operation& exp){ Discretize<ValueDiscretizer<InterpolatorContinuous>>(exp);};
        operation_function_syntax["GetTime"]         = [this](Operation& exp){ Get<TimeGetter<InterpolatorContinuous>, TimeQueue>(exp);};
        operation_function_syntax["GetValue"]        = [this](Operation& exp){ Get<ValueGetter<InterpolatorContinuous>, ValueSet>(exp);};
    }
    
    void defineTimeLimiterArgs(){
        time_limiter_syntax["Start"][exclude_limits] = [this](std::vector<double> vec){insertRange<TimeRange, Min>(vec);};
        time_limiter_syntax["Stop"] [exclude_limits] = [this](std::vector<double> vec){insertRange<TimeRange, Max>(vec);};
        time_limiter_syntax["Range"][exclude_limits] = [this](std::vector<double> vec){insertRange<TimeRange, Limits>(vec);};
        time_limiter_syntax["Fixed"][include_limits] = [this](std::vector<double> vec){insertLimiter<TimeFix<InterpolatorContinuous>, Fixed<TimeQueue>>(vec);};
        time_limiter_syntax["Start"][include_limits] = [this](std::vector<double> vec){insertLimiter<TimeLimiter<InterpolatorContinuous>, Min>(vec);};
        time_limiter_syntax["Stop"] [include_limits] = [this](std::vector<double> vec){insertLimiter<TimeLimiter<InterpolatorContinuous>, Max>(vec);};
        time_limiter_syntax["Range"][include_limits] = [this](std::vector<double> vec){insertLimiter<TimeLimiter<InterpolatorContinuous>, Limits>(vec);};
    }
    
    void definteValueLimiterArgs(){
        value_limiter_syntax["Above"][exclude_limits] = [this](std::vector<double> vec){insertRange<ValueRange, Min>(vec);};
        value_limiter_syntax["Below"][exclude_limits] = [this](std::vector<double> vec){insertRange<ValueRange, Max>(vec);};
        value_limiter_syntax["Range"][exclude_limits] = [this](std::vector<double> vec){insertRange<ValueRange, Limits>(vec);};
        value_limiter_syntax["Fixed"][include_limits] = [this](std::vector<double> vec){insertLimiter<ValueFix<InterpolatorContinuous>, Fixed<ValueSet>>(vec);};
        value_limiter_syntax["Above"][include_limits] = [this](std::vector<double> vec){insertLimiter<ValueLimiter<InterpolatorContinuous>, Min>(vec);};
        value_limiter_syntax["Below"][include_limits] = [this](std::vector<double> vec){insertLimiter<ValueLimiter<InterpolatorContinuous>, Max>(vec);};
        value_limiter_syntax["Range"][include_limits] = [this](std::vector<double> vec){insertLimiter<ValueLimiter<InterpolatorContinuous>, Limits>(vec);};
    }
    
    void defineExcluderArgs(){
        excluder_syntax["Absolute"]                   = [this](double tol){ insertExcluder<ZeroOrderPredictor<Absolute>>(tol);};
        excluder_syntax["Relative"]                   = [this](double tol){ insertExcluder<ZeroOrderPredictor<Relative>>(tol);};
        excluder_syntax["Magnitudinal"]               = [this](double tol){ insertExcluder<ZeroOrderPredictor<Magnitudinal>>(tol);};
        excluder_syntax["FirstOrderPredictor_Abs"]    = [this](double tol){ insertExcluder<FirstOrderPredictor<Absolute>>(tol);};
		excluder_syntax["FirstOrderPredictor_Rel"]    = [this](double tol){ insertExcluder<FirstOrderPredictor<Relative>>(tol); };
		excluder_syntax["FirstOrderPredictor_Mag"]    = [this](double tol){ insertExcluder<FirstOrderPredictor<Magnitudinal>>(tol); };
		excluder_syntax["FirstOrderInterpolator_Abs"] = [this](double tol){ insertExcluder<FirstOrderInterpolator<Absolute>>(tol); };
		excluder_syntax["FirstOrderInterpolator_Rel"] = [this](double tol){ insertExcluder<FirstOrderInterpolator<Relative>>(tol);};
		excluder_syntax["FirstOrderInterpolator_Mag"] = [this](double tol){ insertExcluder<FirstOrderInterpolator<Magnitudinal>>(tol);};
	}

    
    std::map<std::string, std::map<bool, std::function<void(std::vector<double>)>>> time_limiter_syntax;
    std::map<std::string, std::map<bool, std::function<void(std::vector<double>)>>> value_limiter_syntax;
    std::map<std::string, std::function<void(double)>> excluder_syntax;
    
    std::map<std::string, std::function<void(Operation&)>> operation_function_syntax;
};

#endif
