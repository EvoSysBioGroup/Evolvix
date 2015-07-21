#ifndef DATA_PROXY_H
#define DATA_PROXY_H

#include <iterator>
#include <memory>
#include <sstream>
#include <time_series_storage/mlmc_except.hpp>
#include <assert.h>

namespace evolvix {
template <typename Val_t>
class Data_Proxy {
//the class needs to be virtual because it is mocked
//however, it's possible to mock non-virtual methods
public:
    Data_Proxy() {}

    virtual ~Data_Proxy() {}
    
    virtual Val_t operator [](size_t Index) const = 0;
    
    virtual size_t Size() const = 0;

    class Dataset_Iterator
    : public std::iterator<std::bidirectional_iterator_tag, Val_t>
    {
        public:
            Dataset_Iterator() : Data_ptr(nullptr) {
                throw MLMCExcept("Don't use the Dataset_Iterator's "
                                  "default constructor");
            }
            
            Dataset_Iterator(const Data_Proxy<Val_t>* Data_ptr_par,
                             size_t Index_par)
            : Data_ptr(Data_ptr_par),
              Index(Index_par)
            {
                //Data_ptr_par is allowed to be null
                if(Data_ptr && Index_par > Data_ptr->Size()) {
					std::stringstream Stream;
					Stream << "Invalid iterator access. Index: " << Index_par;
					throw MLMCExcept(Stream.str().c_str());
                } 
            }
            
            virtual ~Dataset_Iterator() {}
        
            virtual Dataset_Iterator& operator =(const Dataset_Iterator& Other) {
                Data_ptr = Other.Data_ptr;
                Index = Other.Index;
                return *this;
            }
        
            virtual Val_t operator *() const {
				if(!Data_ptr) {
					throw MLMCExcept("Dereferenced a null iterator");
				}
                
                if(Index >= Data_ptr->Size()) {
                    throw MLMCExcept("Derefenced an out of bounds iterator.");
                }
                
                return (*Data_ptr)[Index];
            }
        
            virtual operator bool() const {
                if(! Data_ptr) {
                    return false;
                }
                return true;
            }
        
            virtual bool operator ==(const Dataset_Iterator& Other) const {
                if(Data_ptr == Other.Data_ptr && Index == Other.Index) {
                    return true;
                }
                return false;
            }
        
            virtual bool operator !=(const Dataset_Iterator& Other) const {
                if(*this == Other) {
                    return false;
                }
                return true;
            }
        
            virtual Dataset_Iterator& operator ++() {
                ++Index;
                
                if(Index > Data_ptr->Size()) {
                    throw MLMCExcept("Out of bounds iterator");
                }
                
                return *this;
            }
        
            virtual Dataset_Iterator operator ++(int) {
                Dataset_Iterator Copy(*this);
                ++(*this);
                return Copy;
            }
        
            virtual Dataset_Iterator& operator --() {
                if(Index == 0) {
                    throw MLMCExcept("Out of bounds iterator.");
                }
                --Index;
                return *this;
            }
            
            virtual Dataset_Iterator operator --(int) {
                Dataset_Iterator Copy(*this);
                --(*this);
                return Copy;
            }
        
            virtual Val_t operator [](int Offset) const {
                if(! Data_ptr) {
                    throw MLMCExcept("Tried to deference a null pointer.");
                }
                
                if(Offset < 0)  {
                    //check that Index + Offset >= 0
                    if((size_t)(-1*Offset) > Index) {
                        throw MLMCExcept("Out of bounds iterator.");
                    }
                    //need to make the Offset positive before we
                    //convert it to size_t
                    return (*Data_ptr)[Index - (size_t)((-1)*Offset)];
                }
                
                //check that Offset+Index fits into a size_t
                if(Offset > ((std::numeric_limits<size_t>::max)() - Index)) {
                    throw MLMCExcept("Out of bounds iterator.");
                }
                
                size_t Deref_Index = Index + Offset;
                
                if(Deref_Index >= Data_ptr->Size()) {
                    throw MLMCExcept("Out of bounds iterator.");
                }
                
                return (*Data_ptr)[Deref_Index];
            }
            
        private:
            const Data_Proxy<Val_t>* Data_ptr;
        
            size_t Index;
    };
    
    virtual Dataset_Iterator begin() const {
        return Dataset_Iterator(this, 0);
    }
    
    virtual Dataset_Iterator end() const {
        return Dataset_Iterator(this, Size());
    }
};
    
}
#endif //DATA_PROXY_H
