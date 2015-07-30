//
//  blocks.hpp
//  TimeSeries
//
//  Created by Iratxo on 8/1/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_blocks_hpp
#define TimeSeries_blocks_hpp


    enum ReturnType {
        done,
        success
    };
    
    class Block {
    public:
        Block(Symbol_ptr symbol):
        symbol(symbol){}
        
        virtual void apply(Symbol_ptr, Datapoint) = 0;
        virtual ReturnType evaluate() = 0;
        
        std::vector<std::shared_ptr<Block>> blocks;
        Symbol_ptr symbol;
    };
    
    typedef std::shared_ptr<Block> Block_ptr;
    
    class HeadBlock : public Block {
    public:
        HeadBlock(Symbol_ptr symbol, std::shared_ptr<double> time):
        Block(symbol),
        time(time){}
        
    private:
        void apply(Symbol_ptr, Datapoint){}

        ReturnType evaluate(){
            Datapoint datapoint(*time, symbol->value);
            if(blocks.empty()) return done;
            
            for(auto& block : blocks){
                block->apply(symbol, datapoint);
            }
            return success;
        }
        
        std::shared_ptr<double> time;
    };
    
    class TerminalBlock : public Block {
    public:
        TerminalBlock(TS_Name ts_name, Symbol_ptr symbol):
        Block(symbol),
        ts_name(ts_name){}
        
    private:
        void apply(Symbol_ptr, Datapoint datapoint){
            input.report(datapoint);
        }
        
        ReturnType evaluate(){
            while(!input.isEmpty()){
                drain_static->report(ts_name, symbol, input.printNext());
            }
            return done;
        }
        
        TS_Name        ts_name;
        DatapointQueue input;
    };
    
    template<typename Operation, typename... Args>
    class OperationBlock : public Block {
    public:
        OperationBlock(Symbol_ptr symbol, Args... args):
        Block(symbol),
        operation(args...){}
        
    private:
        void apply(Symbol_ptr, Datapoint datapoint){
            input.report(datapoint);}
        
        ReturnType evaluate(){
            while(!input.isEmpty()){
                operation.update(input.printNext(), output);
            }
            if(output.isEmpty()) return done;
            
            while(!output.isEmpty()){
                auto datapoint = output.printNext();
                for(auto& block : blocks){
                    block->apply(symbol, datapoint);
                }
            }
            return blocks.empty() ? done : success;
        }
        
        DatapointQueue input;
        DatapointQueue output;
        Operation  operation;
    };
    
    template<typename Operation, typename... Args>
    class OperationMultiInputBlock : public Block {
    public:
        OperationMultiInputBlock(Symbol_ptr symbol, size_t number_of_inputs, Args... args):
        Block(symbol),
        operation(args...),
        number_of_inputs(number_of_inputs){}
    private:
        void apply(Symbol_ptr symbol, Datapoint datapoint){
            input_hub[symbol].report(datapoint);
        }
        
        ReturnType evaluate(){
            if(input_hub.size() != number_of_inputs) return done;
            
            while(!input_hub.isEmpty()){
                MappedDatapoints symbol_map(input_hub.getNextDatapoints());
                operation.update(symbol_map, output);
            }
            if(output.isEmpty()) return done;

            while(!output.isEmpty()){
                auto datapoint = output.printNext();
                for(auto& block : blocks){
                    block->apply(symbol, datapoint);
                }
            }
            
            return blocks.empty() ? done : success;
        }
    
        Operation      operation;
        size_t         number_of_inputs;
        DatapointQueue output;
        DatapointHub   input_hub;
    };

    template<typename Operation, typename... Args>
    class OperationSyncBlock : public Block {
    public:
        OperationSyncBlock(std::vector<Symbol_ptr> symbols, Args... args):
        Block(nullptr),
        sync_blocks(symbols, args...){
            output_index = sync_blocks.getOutputIndex();
        }
        
    private:
        void apply(Symbol_ptr symbol, Datapoint datapoint){
            sync_blocks[symbol].report(datapoint);
        }
        
        ReturnType evaluate(){
            if(!sync_blocks.isReady()){
                sync_blocks.clearInputs();
                return done;
            }
            
            while(sync_blocks.isReady()) sync_blocks.updateBlocks();
        
            while(!sync_blocks.isOutputEmpty()){
                for(auto& index : output_index){
                    blocks[index.second]->apply(index.first, sync_blocks[index.first].printNext());
                }
            }
            return success;
        }
        
        SyncHub<Operation, Args...> sync_blocks;
        std::vector<std::pair<Symbol_ptr, size_t>> output_index;
    };
    
    class DistributorBlock : public Block {
    public:
        DistributorBlock(Symbol_ptr symbol_name):
        Block(symbol_name){}
    private:
        void apply(Symbol_ptr, Datapoint datapoint){
            input.report(datapoint);
        }
        
        ReturnType evaluate(){
            if(blocks.empty()) return done;
            while(!input.isEmpty()){
                auto datapoint = input.printNext();
                for(auto& block : blocks) block->apply(symbol, datapoint);
            }
            return success;
        }
        DatapointQueue input;
    };

#endif
