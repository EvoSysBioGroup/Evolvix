//
//  process_space.hpp
//  TimeSeries
//
//  Created by Iratxo on 7/29/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_process_hpp
#define TimeSeries_process_hpp


struct Line {
    
    Line(Block_ptr block):
    block_thread({block}),
    back_block(block){}
    
    void addOperation(Block_ptr block){
        setOutput(block);
        block_thread.push_back(block);
        back_block = block_thread.back();
    }
    
    void setControl(Block_ptr block){
        setOutput(block);
        back_block = block;
    }
    
    void setOutput(Block_ptr block){ back_block->blocks.push_back(block);}
    
    void execute(){
        for(auto& block : block_thread) block->evaluate();
    }
    
private:
    std::vector<Block_ptr> block_thread;
    Block_ptr back_block;
};

typedef std::shared_ptr<Line> Line_ptr;

struct Query {
    Query(TS_Name ts_name, std::string process_type):
    ts_name(ts_name),
    process_type(process_type){}
    
    TS_Name ts_name;
    std::string process_type;
    
    void execute(const std::vector<Symbol_ptr>& symbols){
        for(auto symbol : symbols){
            auto thread = threads.find(symbol);
            if(thread != threads.end()) thread->second->execute();
        }
    }
    
    void execute(){
        for(auto& execthread : execution_order){
            execthread->execute();
        }
    }
    
    void insertHead(std::vector<Symbol_ptr> symbol_inputs, std::shared_ptr<double> simulation_time){
        for(auto& symbol_input : symbol_inputs){
            threads[symbol_input] = std::make_shared<Line>(std::make_shared<HeadBlock>(symbol_input, simulation_time));
            execution_order.push_back(threads[symbol_input]);
        }
    }
    
    void insertTail(std::vector<Symbol_ptr> symbol_outputs){
        for(auto& symbol_output : symbol_outputs){
            getLine(symbol_output)->addOperation(std::make_shared<TerminalBlock>(ts_name, symbol_output));
        }
    }
    
    template<typename Type, typename... Args>
    void insertOperation(Symbol_ptr symbol_input, Args... args){
        getLine(symbol_input)->addOperation(std::make_shared<OperationBlock<Type, Args...>>(symbol_input, args...));
    }
    
    template<typename Type, typename... Args>
    void insertOperation(Symbol_ptr symbol_output, Symbol_ptr& symbol_input, Args... args){
        auto new_block = std::make_shared<OperationBlock<Type, Args...>>(symbol_output, args...);
        getLine(symbol_input)->setOutput(new_block);
        threads[symbol_output] = std::make_shared<Line>(new_block);
        execution_order.push_back(threads[symbol_output]);
    }
    
    template<typename Type>
    void insertIntegralOperation(Symbol_ptr symbol_output, Symbol_ptr& symbol_input){
        auto new_block = std::make_shared<OperationBlock<Type>>(symbol_output);
        getLine(symbol_input)->setOutput(new_block);
        threads[symbol_output] = std::make_shared<Line>(new_block);
        execution_order.push_back(threads[symbol_output]);
    }
    
    template<typename Type, typename... Args>
    void insertMultiInputOperation(Symbol_ptr symbol_output, std::vector<Symbol_ptr> symbol_inputs,  Args... args){
        auto new_block = std::make_shared<OperationMultiInputBlock<Type, Args...>>(symbol_output, symbol_inputs.size(), args...);
        for(auto& symbol_input : symbol_inputs) getLine(symbol_input)->setOutput(new_block);
        threads[symbol_output] = std::make_shared<Line>(new_block);
        execution_order.push_back(threads[symbol_output]);
    }
    
    template<typename Type, typename... Args>
    void insertAllOperation(Args... args){
        for(auto& thread : threads) insertOperation<Type, Args...>(thread.first, args...);
    }
    
    template<typename Type, typename... Args>
    void insertSyncOperation(Args... args){
        std::vector<Symbol_ptr> current_symbols;
        for(auto& thread : threads) current_symbols.push_back(thread.first);
        auto new_block = std::make_shared<OperationSyncBlock<Type, Args...>>(current_symbols, args...);
        
        addControl(new_block);
    }
    
private:
    
    Line_ptr getLine(Symbol_ptr symbol){
        auto line = threads.find(symbol);
        if(line == threads.end()) callIOError(symbol->name);
        return line->second;
    }
    
    void callIOError(SymbolName symbol){
        throw std::invalid_argument("INVALID INPUT: \"" + symbol + "\" does not exist or is not initialized");
    }
    std::unordered_map<Symbol_ptr, Line_ptr> threads;
    
    std::vector<Line_ptr> controls;
    std::vector<Line_ptr> execution_order;

    void addControl(Block_ptr control_block){
        auto control_thread  = std::make_shared<Line>(control_block);
        controls.push_back(control_thread);
        execution_order.push_back(controls.back());
        
        for(auto& thread : threads){
            thread.second->setControl(control_block);
            auto distributor_block = std::make_shared<DistributorBlock>(thread.first);
            control_thread->setOutput(distributor_block);
            thread.second = std::make_shared<Line>(distributor_block);
            execution_order.push_back(thread.second);
        }
    }
};

typedef std::shared_ptr<Query> Query_ptr;


#endif
