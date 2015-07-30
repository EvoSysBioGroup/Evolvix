//
//  aux.h
//  Unified
//
//  Created by Iratxo on 5/5/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_auxiliary_h
#define TimeSeries_auxiliary_h

#define EPSILON .00000001
#define INF  DBL_MAX


    
    typedef std::priority_queue<double, std::vector<double>, std::greater<double>> TimeQueue;
    typedef std::set<double> ValueSet;
    typedef std::set<double>::iterator ValueSetIterator;
    
    template<typename TypeContainer>
    struct Fixed {
        Fixed(std::vector<double> params){
            for(auto param : params) container.emplace(param);
        }
        operator TypeContainer() {
            return container;
        }
        TypeContainer container;
    };
    
    struct Limits {
        Limits():
        min(-INF),
        max(INF){}
        
        Limits(std::vector<double> range):
        min(range[0]),
        max(range[1]){}
        
        bool isInRange(double param){ return (min < param && param < max);}
        
        double min;
        double max;
    };
    
    struct Min {
        Min(std::vector<double> limit_value):
        min(limit_value[0]){}
        
        operator Limits() {
            return Limits({min, INF});
        }
        
    private:
        double min;
    };
    
    struct Max {
        Max(std::vector<double> limit_value):
        max(limit_value[0]){}
        
        operator Limits() {
            return Limits({-INF, max});
        }
        
    private:
        double max;
    };
               
    struct Datapoint {
    public:
        
        Datapoint():
        time(-INF),
        value(-INF){}
        
        Datapoint(double time, double value):
        time(time),
        value(value){}
        
        bool isInitialized(){ return (time != -INF && value != -INF);}
        
        friend std::ostream& operator<<(std::ostream&os, const Datapoint& obj);
        friend bool operator<(const Datapoint &a, const Datapoint &b);
        friend bool operator>(const Datapoint &a, const Datapoint &b);
        friend bool operator==(Datapoint a, Datapoint b);
        double time;
        double value;
    };
    
    inline std::ostream& operator<<(std::ostream&os, const Datapoint& obj){
        os << obj.time << "\t" << obj.value;
        return os;
    };
    
    inline bool equalTime(const Datapoint &a, const Datapoint &b){
        return fabs(a.time - b.time) < EPSILON;
    };
    inline bool equalTime(const double &time, const Datapoint &b){
        return fabs(time - b.time) < EPSILON;
    };

    inline bool equalValue(const Datapoint &a, const Datapoint &b){
        return fabs(a.value - b.value) < EPSILON;
    };
    inline bool equalValue(const double &value, const Datapoint &b){
        return fabs(value - b.value) < EPSILON;
    };
    
    inline bool operator<(const Datapoint &a, const Datapoint &b){
        return (a.time < b.time);
    };
    inline bool operator>(const Datapoint &a, const Datapoint &b){
        return (a.time > b.time);
    };
    inline bool operator==(Datapoint a, Datapoint b){
        return (fabs(a.time-b.time) < EPSILON && fabs(a.value-b.value) < EPSILON);
    };
    
    typedef std::priority_queue<Datapoint, std::vector<Datapoint>, std::greater<Datapoint>> DataQueue;
    
    typedef std::map<Symbol_ptr, Datapoint> MappedDatapoints;
    
    struct DatapointQueue {
        void report(Datapoint datapoint){
            data_queue.push(datapoint);
        }
        
        Datapoint printNext(){
            assert(!data_queue.empty());
            
            auto datapoint = data_queue.top();
            data_queue.pop();
            return datapoint;
        }
        
        Datapoint peekNext(){ return data_queue.top();}
        bool      isEmpty() { return data_queue.empty();}
        size_t    size()    { return data_queue.size();}
        void      clear()   { data_queue = DataQueue();}
    private:
        DataQueue data_queue;
    };
    
    typedef std::map<Symbol_ptr, DatapointQueue> MappedDatapointQueue;
    
    struct DatapointHub {
        
        DatapointQueue& operator[](Symbol_ptr symbol){ return datapoint_hub[symbol];}
        
        bool isEmpty(){
            for(auto& datapoint_queue : datapoint_hub){
                if(!datapoint_queue.second.isEmpty()) return false;
            }
            return true;
        }

        size_t size(){
            size_t size = 0;
            for(auto& datapoint_queue : datapoint_hub){
                if(!datapoint_queue.second.isEmpty()) size++;
            }
            return size;
        }
        
        MappedDatapointQueue::iterator begin(){ return datapoint_hub.begin();}
        MappedDatapointQueue::iterator end()  { return datapoint_hub.end();}
    
        void clear(){
            for(auto& datapoint_queue : datapoint_hub) datapoint_queue.second.clear();
        }
        
        MappedDatapoints getNextDatapoints(){
            MappedDatapoints datapoint_map;
            
            for(auto& datapoint_queue : datapoint_hub){
                auto pair = std::make_pair(datapoint_queue.first, datapoint_queue.second.printNext());
                datapoint_map.insert(pair);
            }
            return datapoint_map;
        }
        
    private:
        MappedDatapointQueue datapoint_hub;
    };
    
    template<typename Operation>
    struct SyncLine {
        SyncLine(){};
        
        SyncLine(Operation operation):
        operation(operation){}
        
        void report(Datapoint datapoint){input.report(datapoint);}
        
        Datapoint printNext(){return output.printNext();}
        
        bool updateLine(Datapoint& datapoint){
            datapoint = input.printNext();
            DatapointQueue temp_output;
            operation.update(datapoint, temp_output);
            if(temp_output.isEmpty()) return false;
            output.report(temp_output.printNext());
            return true;
        }
        
        void forceOutput(Datapoint& datapoint){ operation.forceUpdate(datapoint, output);}
        
        bool isInputEmpty()  { return input.isEmpty();}
        bool isOutputEmpty() { return output.isEmpty();}
        void clearInput()    { input.clear();}
        
    private:
        Operation operation;
        DatapointQueue input;
        DatapointQueue output;
    };
        
    template<typename Operation, typename... Args>
    struct SyncHub {
        
        std::map<Symbol_ptr, SyncLine<Operation>> sync_lines;
        std::vector<std::pair<Symbol_ptr, size_t>> output_index;
        
        SyncHub(){}
        
        SyncHub(std::vector<Symbol_ptr> symbols, Args... args){
            size_t index = 0;
            for(auto symbol : symbols){
                sync_lines[symbol] = SyncLine<Operation>(Operation(args...));
                output_index.push_back(std::make_pair(symbol, index++));
            }
        }
        void clearInputs(){
            for(auto& sync_line : sync_lines) sync_line.second.clearInput();
        }
        bool isReady(){
            for(auto& sync_line : sync_lines){
                if(sync_line.second.isInputEmpty()){
                    return false;
                }
            }
            return true;
        }
        bool isOutputEmpty(){
            for(auto& sync_line : sync_lines){
                if(sync_line.second.isOutputEmpty()){
                    return true;
                }
            }
            return false;
        }
        
        void updateBlocks(){
            MappedDatapoints datapoint_map;
            for(auto& sync_line : sync_lines){
                Datapoint datapoint;
                if(!sync_line.second.updateLine(datapoint)) datapoint_map[sync_line.first] = datapoint;
            }
            sync(datapoint_map);
        }
        
        SyncLine<Operation>& operator[](Symbol_ptr symbol){ return sync_lines[symbol];}
        
        std::vector<std::pair<Symbol_ptr, size_t>>& getOutputIndex(){ return output_index;}

    private:
        
        void sync(MappedDatapoints& failed_datapoints){
            if(failed_datapoints.empty()) return;
            
            if(failed_datapoints.size() != sync_lines.size()){
                for(auto& failed : failed_datapoints){
                    auto symbol_name = failed.first;
                    sync_lines[symbol_name].forceOutput(failed.second);
                }
            }
        }
    };


#endif
