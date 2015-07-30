//
//  source.h
//  Unified
//
//  Created by Iratxo on 5/14/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef TimeSeries_source_h
#define TimeSeries_source_h


class Source {
public:
    virtual double getValue(Symbol_ptr)  = 0;
    virtual double getTime()  = 0;
};

typedef std::shared_ptr<Source> Source_ptr;

template<typename SourceType>
class SourceClass : public Source {
public:
    SourceClass(){}
    
    SourceClass(SourceType &source)
    : source(&source) {}
    
    double getValue(Symbol_ptr symbol){ return source->getValue(symbol);}
    double getTime(){ return source->getTime();}
    
private:
    SourceType* source;
};
    
static Source_ptr source_static = NULL;

#endif
