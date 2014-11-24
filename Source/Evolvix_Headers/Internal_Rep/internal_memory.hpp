//
//  parsertypes.hpp
//  TimeSeries
//
//  Created by Iratxo on 7/18/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef Evolvix_internal_memory_hpp
#define Evolvix_internal_memory_hpp

#include <deque>
#include <list>
#include <memory>
#include <set>
#include <unordered_map>

typedef std::string Propensity;
typedef std::string DifferentialEquation;
typedef std::size_t SymbolID;
typedef std::string SymbolName;
typedef std::size_t TS_ID;
typedef std::string TS_Name;
typedef std::pair<std::string, int> LawData;

struct Symbol {
    Symbol(){}
    
    Symbol(SymbolName name):
    name(name),
    calculated(true),
    value(0){}
                
    SymbolName  name;
    bool        calculated;
    double      value;
};

typedef std::shared_ptr<Symbol> Symbol_ptr;

struct SymbolComparator {
    bool operator() (const Symbol_ptr& lhs, const Symbol_ptr& rhs) const {
        return lhs->name < rhs->name;
    }
};

struct SymbolContainer {
    
    void insert(Symbol_ptr symbol){
        auto ret = symbols_by_name.insert(symbol);
        if(ret.second) symbols.push_back(*ret.first);
    }
    Symbol_ptr operator[](SymbolName name){ return at(name);}
    Symbol_ptr operator[](size_t index){ return symbols[index];}
    
    Symbol_ptr at(SymbolName name){
        auto symbol = std::make_shared<Symbol>(name);
        auto ret = symbols_by_name.insert(symbol);
        if(ret.second) symbols.push_back(*ret.first);
        
        return *ret.first;
    }
    
    bool   empty(){ return symbols.empty();}
    size_t size(){ return symbols.size();}
    
    std::vector<Symbol_ptr>::iterator begin(){ return symbols.begin();}
    std::vector<Symbol_ptr>::iterator end()  { return symbols.end();}
    
private:
    std::set<Symbol_ptr, SymbolComparator> symbols_by_name;
    std::vector<Symbol_ptr> symbols;
};

typedef std::shared_ptr<SymbolContainer> SymbolContainer_ptr;

struct Operation {
    
    struct Argument {
        Argument(Symbol_ptr symbol):
        symbols({symbol}){}
        
        Argument(double double_value):
        double_values({double_value}){}
        
        Argument(uint64_t integer_value):
        uinteger_values({integer_value}){}
        
        Argument(std::string name_value):
        name_values({name_value}){}
        
        Argument(std::vector<double> double_values):
        double_values(double_values){}
        
        Argument(std::vector<uint64_t> integer_values):
        uinteger_values(integer_values){}
        
        Argument(std::vector<std::string> name_values):
        name_values(name_values){}
        
        Argument(std::vector<Symbol_ptr> symbols):
        symbols(symbols){}
        
        
        bool        getBool()   { return uinteger_values[0];}
        std::string getString() { return name_values[0];}
        Symbol_ptr  getSymbol() { return symbols[0];}
        double      getDouble() { return double_values[0];}
        uint64_t    getUint()   { return uinteger_values[0];}
        
        std::vector<std::string> getStringList() { return name_values;}
        std::vector<Symbol_ptr>  getSymbolList() { return symbols;}
        std::vector<double>      getDoubleList() { return double_values;}
        std::vector<uint64_t>    getUintList()   { return uinteger_values;}
        
    private:
        std::vector<Symbol_ptr> symbols;
        std::vector<std::string> name_values;
        std::vector<double> double_values;
        std::vector<uint64_t> uinteger_values;
    };
    
    Operation(std::string name):
    name(name){}
    std::deque<Argument>::iterator begin() { return argument_list.begin();}
    std::deque<Argument>::iterator end() { return argument_list.end();}
    
    void clear(){ argument_list.clear();}
    size_t size(){ return argument_list.size();}
    
    Argument& operator[](size_t index){ return argument_list[index];}
    
    template<typename Type>
    void addArgument(Type value){
        argument_list.emplace_back(value);
    }
    
    void addSymbol(Symbol_ptr symbol){
        argument_list.emplace_back(symbol);
        mentioned_symbols.push_back(symbol);
    }
    
    void addSymbol(std::set<Symbol_ptr> symbols){
        std::vector<Symbol_ptr> vec_symbols;
        vec_symbols.insert(vec_symbols.end(), symbols.begin(), symbols.end());
        
        argument_list.emplace_back(vec_symbols);
        mentioned_symbols.insert(mentioned_symbols.end(), symbols.begin(), symbols.end());
    }
    std::string name;
    
    std::vector<Symbol_ptr> getMentioned(){ return mentioned_symbols;}
private:
    std::deque<Argument> argument_list;
    std::vector<Symbol_ptr> mentioned_symbols;
    
};

struct TimeSeriesQuery {
    TimeSeriesQuery():
    ts_id(0),
    ts_name(""){}
    
    TS_ID ts_id;
    TS_Name ts_name;
    std::string process_type;
    
    void addToReport(Symbol_ptr report){ reported_symbols.push_back(report);}
    
    void addToMentioned(std::vector<Symbol_ptr> mentions){
        for(auto& mention : mentions){
            if(std::find(reported_symbols.begin(), reported_symbols.end(), mention) == reported_symbols.end()){
                mentioned_symbols.push_back(mention);
            }
        }
    }
    
    void addOperation(Operation operation){ operations.push_back(operation);}
    
    std::vector<Symbol_ptr>& getReportedIDs(){ return reported_symbols;}
    std::vector<Operation>& getOperations(){ return operations;}
    
    std::vector<Symbol_ptr>  getModelInputs(){
        std::vector<Symbol_ptr> model_inputs;
        for(auto& reported : reported_symbols){
            if(!reported->calculated) model_inputs.push_back(reported);
        }
        for(auto mentioned : mentioned_symbols){
            if(!mentioned->calculated) model_inputs.push_back(mentioned);
        }
        return model_inputs;
    }
    
private:
    std::vector<Symbol_ptr> reported_symbols;
    std::vector<Symbol_ptr> mentioned_symbols;
    std::vector<Operation> operations;
};

typedef std::shared_ptr<TimeSeriesQuery> TimeSeriesQuery_ptr;

struct Quantity {
    Quantity(): quantity(0){}
    void operator +=(int quantity){ this->quantity += quantity;}
    int quantity;
};

struct Action {
    std::unordered_map<Symbol_ptr, Quantity> lhs_parts;
    std::unordered_map<Symbol_ptr, Quantity> rhs_parts;
    
    SymbolName  name;
    bool        reversible;
    std::string rate_expression;
};

typedef std::shared_ptr<Action> Action_ptr;

struct Model {
    SymbolName name;
    
    SymbolContainer getParts(){
        SymbolContainer model_parts;
        for(auto& symbol : actions_by_part){
            model_parts.insert(symbol.first);
        }
        return model_parts;
    }
    
    std::set<Action_ptr>& getActions(){ return actions;}
    
    std::set<Action_ptr>& getActionsOfPart(Symbol_ptr symbol){
        return actions_by_part[symbol];
    }
    
    SymbolContainer& getPartsOfAction(Action_ptr action){
        return parts_by_action[action];
    }
    
    void addPart(Symbol_ptr part){ actions_by_part[part];}
    
    void addAction(Action_ptr action){ actions.insert(action);}
    
    void linkPartAction(Symbol_ptr part, Action_ptr action){
        actions_by_part[part].insert(action);
        parts_by_action[action].insert(part);
    }

    std::set<Action_ptr> actions;
    std::unordered_map<Symbol_ptr, std::set<Action_ptr>> actions_by_part;
    std::unordered_map<Action_ptr, SymbolContainer> parts_by_action;
};

typedef std::shared_ptr<Model> Model_ptr;

struct Simulator {
    SymbolName name;
    
    double stop_time;
    double start_time;
    std::deque<std::string> options;
};

typedef std::shared_ptr<Simulator> Simulator_ptr;

struct Task {
    SymbolName name;
    
    Simulator_ptr simulator;
    Model_ptr model;
    std::list<TimeSeriesQuery_ptr> queries;
};

typedef std::shared_ptr<Task> Task_ptr;

#endif
