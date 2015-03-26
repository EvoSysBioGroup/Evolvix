#ifndef MOCK_DATA_PROXY_H
#define MOCK_DATA_PROXY_H

#include <time_series_storage/data_proxy.hpp>
#include <gmock/gmock.h>

namespace evolvix {
template <typename Val_t>
class Mock_Data_Proxy : public Data_Proxy<Val_t> {
public:
    MOCK_CONST_METHOD0_T(begin, typename Data_Proxy<Val_t>::Dataset_Iterator());
    
    MOCK_CONST_METHOD0_T(end, typename Data_Proxy<Val_t>::Dataset_Iterator());
    
    MOCK_CONST_METHOD0(Size, size_t());
    
    MOCK_CONST_METHOD1_T(Bracket_Operator, Val_t(size_t Index));
    
    virtual Val_t operator [](size_t Index) const {
        return Bracket_Operator(Index);
    }
};
}

#endif //MOCK_DATA_PROXY_H