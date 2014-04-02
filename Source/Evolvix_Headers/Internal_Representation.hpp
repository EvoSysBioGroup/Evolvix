/// 
///  @file  Internal_Interface.hpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/29/13  Authors and contributors as listed in the corresponding 
///                code repository of this file and associated organizations if applicable.
///                All rights reserved.
////////////////////////////////////////////////////////////////////////////////
///  Redistribution and use in source and binary forms, with or without modification, 
///  are permitted provided that the following conditions are met:
///   - Redistributions of source code must retain the above copyright notice, 
///     this list of conditions and the following disclaimer.
///   - Redistributions in binary form must reproduce the above copyright notice, 
///     this list of conditions and the following disclaimer in the documentation 
///     and/or other materials provided with the distribution.
///   - Neither the names of authors nor the names of their organizations nor 
///     the names of other contributors to the project may be used to endorse or promote 
///     products derived from this software without specific prior written permission.
///  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
///  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED 
///  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. 
///  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, 
///  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, 
///  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, 
///  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF 
///  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE 
///  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED 
///  OF THE POSSIBILITY OF SUCH DAMAGE.
////////////////////////////////////////////////////////////////////////////////
///  @todo      none
///  @bug       none
////////////////////////////////////////////////////////////////////////////////
///  @brief     none
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#ifndef Internal_Representation_hpp
#define Internal_Representation_hpp

extern "C" {
#include "hdf5/hdf5.h"
}

#include <iostream>
#include "Evolvix_Headers/Evolvix.hpp"

#include "Evolvix_Headers/Internal_Rep/Quest_Messages/Evolvix_Protobuf_Full.pb.h"

#include "Evolvix_Headers/Internal_Rep/Interface_Input.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface_Output.hpp"
#include "Evolvix_Headers/Internal_Rep/Interface_Transformer.hpp"

namespace Evolvix {

///////////////////////////////////////////////////////////////////////////////////////////
//
// This isn't meant to be *the* int rep class.  It is an example of how HDF5 is used.
//
// This is incomplete (since I stopped working on the example and just pasted some example
// code directly from the HDF5 example files.
//
// This entire class will eventually just go away as the actual internal rep is developed.
//
///////////////////////////////////////////////////////////////////////////////////////////
    
class Internal_Representation {
public:
    Internal_Representation();
    // Internal_Representation(const std::istream*);

    virtual ~Internal_Representation();
    
    // virtual void Load_Quest(const std::istream*);
    
    virtual std::ostream* Serialize_Quest();

    virtual std::size_t Add_Double(const double);
    virtual std::size_t Add_Int(const int);

    virtual double Get_Double(const int);
    virtual double Get_Int(const int);
    
    void Read_Demo();
    void Write_Demo();
    
    
private:
    struct Evolvix_Primitive_Type_Array
    {
        hid_t       File_ID, Dataset_ID, Datatype_ID, Dataspace_ID, Memspace_ID;
        H5T_class_t Class_Type;
        H5T_order_t Order_Type;
        size_t      Element_Size;
        
        hsize_t    *Mem_Dims, *DS_Dims, *Mem_Slab_Size, *Mem_Offset, *File_Slab_Size, *File_Offset;
        
        herr_t      Status;
    };
    
    // Create a struct for each primitive type to manage the HDF5 configuration for each individually
    Evolvix_Primitive_Type_Array *Int_HDF5_Array;
    Evolvix_Primitive_Type_Array *Double_HDF5_Array;
    
    //  The in memory arrays for vector manipulation
    int    *Int_Output_Buffer;
    double *Double_Output_Buffer;

};
    
}
#endif
