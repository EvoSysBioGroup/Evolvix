//
//  TSVM.h
//  TimeSeries
//
//  Created by Iratxo on 7/19/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef Evolvix_tso_interpreter_h
#define Evolvix_tso_interpreter_h

#include "muParser/muParser.h"

namespace tool = Evolvix::Tool;

namespace Evolvix {
    namespace Internal_Rep {
        class TSOInterpreter {
        public:
            
            TSOInterpreter(SymbolContainer_ptr symbol_memory):
            symbol_memory(symbol_memory),
            current(nullptr){
                defineMainFunctions();
                defineOperations();
            }
            
            void parse(Expression& proto_message){
                std::string main_command = proto_message.fragments(0).text();
                try {
                    main_functions[main_command](proto_message);
                
                } catch(std::exception& e) {
                    throw std::logic_error(produceErrorMsg(e.what(), proto_message));
                }
            }
        
            std::list<TimeSeriesQuery_ptr> getQueries(){ return queries;}
        private:
            void defineTimeSeries(Expression& msg){
                auto name = msg.fragments(1).text();
                if(name == "unnamed") name = name + "_" + std::to_string(queries.size());
                
                for(auto& query : queries){
                    if(query->ts_name == name) throw(std::logic_error("TimeSeries Query \"" + name + "\" already exists "));
                }
                current = std::make_shared<TimeSeriesQuery>();
                current->ts_name = name;
                
                queries.push_back(current);
            }
            
            void defineProcessType(Expression& msg){
                current->process_type = msg.fragments(1).text();
            }
                        
            void addToReports(Expression& msg){
                auto names = tool::castToVector<std::string>(msg.fragments(1).text());
                for(auto& name : names){
                    current->addToReport(symbol_memory->at(name));
                }
            }
            
            void addToOperation(Expression& msg){
                std::string operation_name = msg.fragments(1).text();
                Operation operation(operation_name);
                operations[operation_name](msg, operation);
                current->addToMentioned(operation.getMentioned());
                current->addOperation(operation);
            }
            
            void Calculate(Expression& msg, Operation& operation){
                std::string output_name = msg.fragments(2).text();
                std::string expression  = msg.fragments(3).text();
                
                mu::Parser muexpression;
                muexpression.SetExpr(expression);
                mu::varmap_type used_variables = muexpression.GetUsedVar();
                
                auto output_symbol = symbol_memory->at(output_name);
                
                std::set<Symbol_ptr> input_symbols;
                for(auto& used_var : used_variables){
                    auto input_symbol = symbol_memory->at(used_var.first);
                    input_symbols.insert(input_symbol);
                }
                operation.addSymbol(output_symbol);
                operation.addSymbol(input_symbols);
                operation.addArgument(expression);
            }
            
            void Limit(Expression& msg, Operation& operation){
                std::string type_of_limit     = msg.fragments(2).text();
                auto        float64_vector    = tool::castToVector<double>(msg.fragments(3).text());
                uint64_t    include_limits    = tool::cast<uint64_t>(msg.fragments(4).text());
                std::string interpolator_type = msg.fragments(5).text();
                
                operation.addArgument(type_of_limit);
                operation.addArgument(float64_vector);
                operation.addArgument(include_limits);
                operation.addArgument(interpolator_type);
            }
            
            void Derive(Expression& msg, Operation& operation){
                std::string output_name = msg.fragments(2).text();
                std::string input_name  = msg.fragments(3).text();
                uint64_t    order       = tool::cast<uint64_t>(msg.fragments(4).text());
                uint64_t    queue_size  = tool::cast<uint64_t>(msg.fragments(5).text());
                
                operation.addSymbol(symbol_memory->at(output_name));
                operation.addSymbol(symbol_memory->at(input_name));
                operation.addArgument(order);
                operation.addArgument(queue_size);
            }
            
            void Integrate(Expression& msg, Operation& operation){
                std::string output_name    = msg.fragments(2).text();
                std::string input_name     = msg.fragments(3).text();
                std::string integrate_type = msg.fragments(4).text();
                
                operation.addSymbol(symbol_memory->at(output_name));
                operation.addSymbol(symbol_memory->at(input_name));
                operation.addArgument(integrate_type);
            }
            
            void Exclude(Expression& msg, Operation& operation){
                std::string excluder_type   = msg.fragments(2).text();
                double      tolerance_value = tool::cast<double>(msg.fragments(3).text());
                
                operation.addArgument(excluder_type);
                operation.addArgument(tolerance_value);
            }
            
            void Discretize(Expression& msg, Operation& operation){
                double      interval          = tool::cast<double>(msg.fragments(2).text());
                std::string interpolator_type = msg.fragments(3).text();
                
                operation.addArgument(interval);
                operation.addArgument(interpolator_type);
            }
            
            void Get(Expression& msg, Operation& operation){
                auto        float64list       = tool::castToVector<double>(msg.fragments(2).text());
                std::string interpolator_type = msg.fragments(3).text();
                
                operation.addArgument(float64list);
                operation.addArgument(interpolator_type);
            }
            
            SymbolContainer_ptr symbol_memory;
            TimeSeriesQuery_ptr current;
            std::list<TimeSeriesQuery_ptr> queries;
            
            void defineMainFunctions(){
                main_functions["defineTimeSeries"]  = [this](Expression& msg){ defineTimeSeries(msg);};
                main_functions["defineProcessType"] = [this](Expression& msg){ defineProcessType(msg);};
                main_functions["addToReports"]      = [this](Expression& msg){ addToReports(msg);};
                main_functions["addToOperation"]    = [this](Expression& msg){ addToOperation(msg);};
            }
            
            void defineOperations(){
                operations["Calculate"]         = [this](Expression& msg, Operation& operation){ Calculate(msg, operation);};
                operations["LimitTime"]         = [this](Expression& msg, Operation& operation){ Limit(msg, operation);};
                operations["LimitValue"]        = [this](Expression& msg, Operation& operation){ Limit(msg, operation);};
                operations["Exclude"]           = [this](Expression& msg, Operation& operation){ Exclude(msg, operation);};
                operations["Derive"]            = [this](Expression& msg, Operation& operation){ Derive(msg, operation);};
                operations["Integrate"]         = [this](Expression& msg, Operation& operation){ Integrate(msg, operation);};
                operations["DiscretizeTime"]    = [this](Expression& msg, Operation& operation){ Discretize(msg, operation);};
                operations["DiscretizeValue"]   = [this](Expression& msg, Operation& operation){ Discretize(msg, operation);};
                operations["GetTime"]           = [this](Expression& msg, Operation& operation){ Get(msg, operation);};
                operations["GetValue"]          = [this](Expression& msg, Operation& operation){ Get(msg, operation);};
            }
            
            std::string produceErrorMsg(std::string detail_error, Expression& msg){
                std::stringstream error;
                error << "TSO INTERPRETER ERROR:" << std::endl;
                error << "Query : " << "\"" << current->ts_name << "\" of type \"" << current->process_type << "\": " << std::endl;
                error << detail_error << std::endl;
                error << "At Call : \"";
                int i = msg.fragments_size();
                for(auto& frag : msg.fragments()){
                    i--;
                    error << frag.text();
                    if(i == msg.fragments_size()-1){
                        error << "(";
                    } else if(i == 0){
                        error << ")";
                    } else {
                        error << ",";
                    }
                }
                error << "\" is invalid" << std::endl;
                return error.str();
            }
            
            std::map<std::string, std::function<void(Expression&, Operation&)>> operations;
            std::map<std::string, std::function<void(Expression&)>> main_functions;
        };
    }
}

#endif 
