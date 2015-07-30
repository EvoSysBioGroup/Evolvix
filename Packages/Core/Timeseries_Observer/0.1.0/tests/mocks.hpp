//
//  mocks.hpp
//  Unified
//
//  Created by Iratxo on 6/18/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef Unified_mocks_hpp
#define Unified_mocks_hpp

#include <fstream>

class MockSource {
public:
	MockSource(Symbol_ptr datapoint, DatapointQueue input) :
		time(std::make_shared<double>(-1)),
		input(input),
		datapoint(datapoint)
	{
		datapoint->value = input.peekNext().value;
	}
    
	std::shared_ptr<double> getTime(){
		*time = input.peekNext().time;
		return time;
	}
	void next(){ 
		if (!input.isEmpty()){
			auto dp = input.printNext();
			datapoint->value = dp.value;
			*time = dp.time;
		}
	}

    bool stop(){ return input.isEmpty();}
private:
	std::shared_ptr<double> time;
    DatapointQueue input;
	Symbol_ptr datapoint;
};

class MockSourceHub : public Source {
public:
    MockSourceHub(DatapointHub data):
    data(data),
    index(-1) {
        setModelInputs();
        
        auto transfer = this->data[memory["One"]];
        while(!transfer.isEmpty()) times.push_back(transfer.printNext().time);
    }
    
    double getValue(Symbol_ptr symbol){ return data[symbol].printNext().value;}
    
    double getTime(){ return times[index];}
    
    bool stop(){
        index++;
        return data.isEmpty();
    }
private:
    void setModelInputs(){
        memory["One"]->calculated   = false;
        memory["Two"]->calculated   = false;
        memory["Three"]->calculated = false;
    }
    
    DatapointHub data;
    std::vector<double> times;
    size_t index;
};

class MockDrain : public Drain {
public:
    
    MockDrain(DatapointHub& output):
    data(&output){}
    
    void report(TS_Name&    ts_name,
                Symbol_ptr  symbol,
                Datapoint   input){
        (*data)[symbol].report(input);
    }
    
    
private:
    DatapointHub* data;
};

class Dummy {
public:
    void update(Datapoint input, DatapointQueue& output){
        output.report(input);
    }
    
    void update(MappedDatapoints mapped_inputs, DatapointQueue& output){
        Datapoint datapoint(0,0);
        for(auto mapped_input : mapped_inputs){
            datapoint.time   = mapped_input.second.time;
            datapoint.value += mapped_input.second.value;
        }
        
        output.report(datapoint);
    }
    
    void forceUpdate(Datapoint input, DatapointQueue& output){}
};

class Accumulator {
public:
    Accumulator(size_t acc_number):
    counter(0),
    acc_number(acc_number){}
    
    void update(Datapoint input, DatapointQueue& output){
        data_queue.report(input);
        if(counter == acc_number){
            while(!data_queue.isEmpty()){
                output.report(data_queue.printNext());
            }
            counter = 0;
        } else {
            counter++;
        }
    }

    void forceUpdate(Datapoint input, DatapointQueue& output){}
    DatapointQueue data_queue;
    size_t counter;
    size_t acc_number;
};

struct TestBlock : Block {
    TestBlock(DatapointQueue& output):
    Block(nullptr),
    output(&output){}
    void apply(Symbol_ptr, Datapoint datapoint){ output->report(datapoint);}
    ReturnType evaluate(){return done;}
    DatapointQueue* output;
};

struct Deliverer {
    
    Deliverer(){}
    
    void report(TS_Name ts_name,
                Symbol_ptr symbol,
                double time,
                double value){
        outputs[ts_name][symbol].report(Datapoint(time, value));
    }
    
    void createFiles(){
        for(auto& ts : outputs){
            TS_Name ts_name = ts.first;
            for(auto& symbol : ts.second){
                SymbolName symbol_name = symbol.first->name;
                auto dataqueue = symbol.second;
                
                std::string filename;
                filename = "TS_" + ts_name + "_" + symbol_name + ".txt";
                std::fstream doc(filename, std::fstream::out);
                doc << "Time" << "\t" << "Value" << std::endl;
                
                while(!dataqueue.isEmpty()) doc << dataqueue.printNext() << std::endl;
                doc.close();
            }
        }
    }
    
    DatapointQueue getDatapoints(TS_Name ts_name, Symbol_ptr symbol){
        return outputs[ts_name][symbol];
    }
    
    std::map<TS_Name, std::map<Symbol_ptr, DatapointQueue>> outputs;
};

struct Simulator {
    Simulator():
    time(0),
    distribution(0.0,15){
        setModelInputs();
		functions[memory["constant"]]= [this](size_t time){ return constantGenerator(time);};
		functions[memory["linear"]]	 = [this](size_t time){ return linearGenerator(time);};
		functions[memory["square"]] = [this](size_t time){ return  squareGenerator(time); };
		functions[memory["sin"]] = [this](size_t time){ return  sinGenerator(time); };
		functions[memory["exp"]] = [this](size_t time){ return  exponentialGenerator(time); };
		functions[memory["random"]] = [this](size_t time){ return  randomGenerator(time); };
		functions[memory["random2"]] = [this](size_t time){ return randomGenerator2(time); };
    }
    
    void next(){ time++;}
    
    double getValue(Symbol_ptr& symbol){ return functions[symbol](time);}
    double getTime(){ return time;}
    
    size_t time;
private:
    void setModelInputs(){
        memory["constant"]->calculated = false;
        memory["linear"]->calculated   = false;
        memory["square"]->calculated   = false;
        memory["sin"]->calculated      = false;
        memory["exp"]->calculated      = false;
        memory["random"]->calculated   = false;
        memory["random2"]->calculated  = false;
    }
    
    std::default_random_engine generator;
    std::uniform_real_distribution<double> distribution;
    
    std::map<Symbol_ptr, std::function<double(size_t)>> functions;
    
    double constantGenerator(size_t time){ return 100;}
    double linearGenerator(size_t time){ return time;}
    double squareGenerator(size_t time){ return time*time;}
    double sinGenerator(size_t time){ return sin(time)*100;}
    double exponentialGenerator(size_t time){ return exp(time);}
    double randomGenerator(size_t time){ return distribution(generator);}
    double randomGenerator2(size_t time){ return (distribution(generator)*20);}
};

#endif
