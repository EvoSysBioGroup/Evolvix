#ifndef REDIS_DATA_PROXY_H
#define REDIS_DATA_PROXY_H

#include <time_series_storage/data_proxy.hpp>
#include <hiredis/hiredis.h>

namespace evolvix {
template <typename Val_t>
class Dataset_Iterator;
    
template<typename Val_t>
struct Val_Identity{ typedef Val_t Type; };
    
template <typename Val_t>
class Redis_Data_Proxy : public Data_Proxy<Val_t> {
public:
    Redis_Data_Proxy()
    : Reply_ptr(nullptr)
    {
        throw MLMCExcept("Don't use the Redis_Times_Iterator's "
                          "default constructor");
    }
    
    Redis_Data_Proxy(redisReply* Reply_ptr_par)
    : Reply_ptr(Reply_ptr_par) {}

    virtual ~Redis_Data_Proxy() {
        if(Reply_ptr) {
            freeReplyObject(Reply_ptr);
        }
    }
    
    virtual Val_t operator [](size_t Index) const {
        if(! Reply_ptr) {
            throw MLMCExcept("Tried to deference a null pointer.");
        }
        
        if(Index >= Size()) {
            throw MLMCExcept("Out of bounds index.");
        }
        
        if(Reply_ptr->type == REDIS_REPLY_STRING) {
            assert(Index == 0);
            return Convert_Char_ptr(Reply_ptr->str,
                                    Val_Identity<Val_t>());
        } else if(Reply_ptr->type == REDIS_REPLY_ARRAY) {
            assert(Reply_ptr->element[Index]->type == REDIS_REPLY_STRING);
            return Convert_Char_ptr(Reply_ptr->element[Index]->str,
                                    Val_Identity<Val_t>());
        } else {
            throw MLMCExcept("Invalid REDIS_REPLY type");
        }
    }
    
    virtual size_t Size() const {
        if(! Reply_ptr) {
            throw MLMCExcept("Tried to use a null pointer.");
        }
        
        if(Reply_ptr->type == REDIS_REPLY_ARRAY) {
            return Reply_ptr->elements;
        } else if(Reply_ptr->type == REDIS_REPLY_STRING) {
            return 1;
        }
        
        throw MLMCExcept("Invalid REDIS_REPLY type");
    }
    
private:
    redisReply* Reply_ptr;
    
    template <typename T>
    T Convert_Char_ptr(const char* Str, Val_Identity<T> ID) const {
        throw MLMCExcept("Cannot convert string to the specified data type.");
    }
    
    Val_t Convert_Char_ptr(const char* Str, Val_Identity<std::string> ID) const {
        return std::string(Str);
    }
    
    Val_t Convert_Char_ptr(const char* Str, Val_Identity<double> ID) const {
        return std::stod(Str);
    }
    
    Val_t Convert_Char_ptr(const char* Str, Val_Identity<size_t> ID) const {
        assert(std::numeric_limits<unsigned long long>::max() ==
               std::numeric_limits<size_t>::max());
        return std::stoull(Str);
    }
};
}
#endif //REDIS_DATA_PROXY_H
