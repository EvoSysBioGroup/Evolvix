//
//  sink.hpp
//  Unified
//
//  Created by Iratxo on 5/23/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_drain_hpp
#define TimeSeries_drain_hpp

    
class Drain {
public:
    virtual void report(TS_Name&, Symbol_ptr, Datapoint) = 0;
};

typedef std::shared_ptr<Drain> Drain_ptr;

template<typename DrainType>
class DrainClass : public Drain {
public:
    
    DrainClass(DrainType& drain) :
    drain(&drain){}
    
    void report(TS_Name& ts_name, Symbol_ptr symbol, Datapoint input){
        drain->report(ts_name, symbol, input.time, input.value);
    }
    
protected:
    DrainType* drain;
};

static Drain_ptr drain_static = NULL;


#endif
