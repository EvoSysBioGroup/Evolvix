/// 
///  @file  Types.hpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/19/13  Authors and contributors as listed in the corresponding 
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
//  @todo      <#ToDo_here#>
//  @bug       <#ToDo_here#>
////////////////////////////////////////////////////////////////////////////////
///  @brief     Contains all the type definitions and redefinitions specific to the Evolvix project
///  @details   In order to be able to control cross-platform compatibility and
///  easily be able to change types using conditionals as necessary, we're defining
///  and re-defining types specific to the Evolvix project.  These will go in the
///  top Evolvix namespace.
///
///  We want reliability in our code across platforms relating to types.
///  We also want some flexibility to change some types dynamically as necessary.
///
///  What does that really mean?  Do we actually need to redefine the <cstdint> types?
///  Or does that just mean we need to respect the C++ standards and do limit testing?
///
///  One of the primary issues with <cstdint> is that some versions of Visual Studio did
///  not include it or stdint.h, so that header needs to be provided for compatibility.
///
///  What variables/trpes do we want to be able to change dynamically?  And in this
///  context I don't mean dynamically at run-time.  Usually ints for Amounts, and possibly
///  float size for precision.  What else?
///
///  6/20/2013 - We are going to use boost/cstdint.hpp for cross-platform compatibility and redefine all the types into our Evolvix namespace.  We'll keep the general naming format, but drop the _t.
///
///  The other alternative would be to use <cstdint> and use conditionals to include this MS Windows compatible version on version of VS that require it.
///  http://msinttypes.googlecode.com/svn/trunk/stdint.h This has a copyright
///  - OR -
///  http://snipplr.com/view/18199/stdinth/  This has no copyright and can be used freely, with or without attribution
///
///  We're already using boost, so it seems like a simpler solution to just use their implementation and be done with it.  It's easy enough to change later if we want.
///
////////////////////////////////////////////////////////////////////////////////

#ifndef _Evolvix_Types_hpp
#define _Evolvix_Types_hpp

// #include <boost/cstdint.hpp>
// error: #include "boost/cstdint.hpp"
// Std cstint may be enough: http://stackoverflow.com/questions/2709083/boosts-cstdint-usage


#include <cstdint>
#include <climits>
///< @todo Either remove this after upgrading boost or make this portable as described above

namespace Evolvix
{
    
    
    
    ////////////////////////////////////////////////
    //
    // Evolvix Basic Types
    //
    // Tried to commit to 64 bits, but that did not work as some code assumed size_t...
    //
    // TODO : Review all these basic types to make sure they are used consistently. Clean up this file to new ID System.
    //        Need to remove the old Categories from here.
    //
    ////////////////////////////////////////////////
    
    // Item_ID - size_t, uint64_t, or uint_fast32_t?
    // uint_fast64_t  is the preferred choice for what goes into HDF5 long-term.
    // TODO => need to review this when HDF5 infrastructure is there.  until then : use size_t
    
    ///  @brief     The generic ID type that is used with Evolvix Categories
    ///  @details   Evolvix Categories are fundamental enough to Evolvix that we are going to use special types to represent them.
    ///             This allows us to overload functions.  Item_ID should probably not be used.  Instead, use the specific Category_ID types that follow.
    typedef std::uintptr_t  Item_ID;   // was std::size_t
    ///  @brief     The maximum size that the Item_ID type can possibly be
    const   std::uintptr_t Item_ID_Max_Size = 2^64 ; // SIZE_MAX;
    
    // The actual implementation of the Item_ID for each Category.
    typedef Item_ID Action_ID;                               ///< ID for Action items
    const   std::uintptr_t Action_ID_Max_Size =  2^64 ; // SIZE _MAX;      ///< Maximum possible size for Action_ID

    typedef Item_ID Part_ID;                                 ///< ID for Part items
    const   std::uintptr_t Part_ID_Max_Size =  2^64 ; // SIZE_MAX;        ///< Maximum possible size for Part_ID

    typedef Item_ID Model_ID;                                ///< ID for Model items
    const   std::uintptr_t Model_ID_Max_Size =  2^64 ; // SIZE_MAX;       ///< Maximum possible size for Model_ID

    typedef Item_ID Query_ID;                                ///< ID for Query items
    const   std::uintptr_t Query_ID_Max_Size =  2^64 ; // SIZE_MAX;       ///< Maximum possible size for Query_ID

    typedef Item_ID Task_ID;                                 ///< ID for Task items
    const   std::uintptr_t Task_ID_Max_Size =  2^64 ; // SIZE_MAX;        ///< Maximum possible size for Task_ID

    typedef Item_ID Rule_ID;                                 ///< ID for Rule items
    const   std::uintptr_t Rule_ID_Max_Size =  2^64 ; // SIZE_MAX;        ///< Maximum possible size for Rule_ID
    
    typedef Item_ID TimeSeries_ID;                           ///< ID for TimeSeries items
    const   std::uintptr_t TimeSeries_ID_Max_Size =  2^64 ; // SIZE_MAX;  ///< Maximum possible size for TimeSeries_ID
    
    typedef Item_ID Simulation_ID;                           ///< ID for Simulation items
    const   std::uintptr_t Simulation_ID_Max_Size =  2^64 ; // SIZE_MAX;  ///< Maximum possible size for Simulation_ID
    
    
    //  These might also be useful, depending on implementation.  Uncomment as necessary.
    
    // typedef std::uint8_fast_t  Section_ID;                ///< ID for use with Category Sections
    // const   std::size_t Section_ID_Max_Size = SIZE_MAX;   ///< Maximum possible size for Section_ID
    
    /// @todo There is some question about whether or not this should be Field or Field_Type or both
    // typedef std::uint16_fast_t Field_ID;                  ///< ID for use with Fields
    // const   std::size_t Field_ID_Max_Size = SIZE_MAX;     ///< Maximum possible size for Field_ID
    

    
    ////////////////////////////////////////////////
    //
    // <cstdint> type redefinitions using boost/cstdint.hpp for cross-platform compatibility
    //
    // See http://www.cplusplus.com/reference/cstdint/ for details
    // Standard cstint may be enough: http://stackoverflow.com/questions/2709083/boosts-cstdint-usage
    //
    ////////////////////////////////////////////////
    
    // removed boost:: from all these (e.g. was: typedef boost::int8_t int8;

    
    typedef std::int8_t         int8;
    typedef std::int16_t        int16;
    typedef std::int32_t        int32;            ///< Protocol Buffer compatible
    typedef std::int64_t        int64;            ///< Protocol Buffer compatible
    typedef std::int_fast8_t    int_fast8;
    typedef std::int_fast16_t   int_fast16;
    typedef std::int_fast32_t   int_fast32;
    typedef std::int_fast64_t   int_fast64;
    typedef std::int_least8_t   int_least8;
    typedef std::int_least16_t  int_least16;
    typedef std::int_least32_t  int_least32;
    typedef std::int_least64_t  int_least64;
    typedef std::intmax_t       intmax;

    typedef std::uint8_t        uint8;
    typedef std::uint16_t       uint16;
    typedef std::uint32_t       uint32;           ///< Protocol Buffer compatible
    typedef std::uint64_t       uint64;           ///< Protocol Buffer Compatible
    typedef std::uint_fast8_t   uint_fast8;
    typedef std::uint_fast16_t  uint_fast16;
    typedef std::uint_fast32_t  uint_fast32;
    typedef std::uint_fast64_t  uint_fast64;
    typedef std::uint_least8_t  uint_least8;
    typedef std::uint_least16_t uint_least16;
    typedef std::uint_least32_t uint_least32;
    typedef std::uint_least64_t uint_least64;
    typedef std::uintmax_t      uintmax;

    
    
    ///////////////////////////////////////////////
    //
    // Pointer types
    //

    typedef std::intptr_t         intptr;  ///< @todo Update this when the next boost version comes out (this should be implemented in the next version)
    typedef std::uintptr_t        uintptr; ///< @todo Update this when the next boost version comes out (this should be implemented in the next version)

    //
    // More pointer types that we should use, but that will not be redefined.  (I'm pretty sure these are Windows safe, but I'm not 100% sure if these are in the global namespace or in std on Windows)
    //
    // std::size_t    is the maximum addressable size of an array or the maximum return value of sizeof(), the value of which is stored in SIZE_MAX.  This is an unsigned value.
    // std::ptrdiff_t is synonymous with intptr_t, but should be used for variables that are the difference between pointer address subtraction
    
    

    
    ///////////////////////////////////////////////
    // Protocol Buffer value type mappings
    // See https://developers.google.com/protocol-buffers/docs/proto#scalar for more details
    //
    //      C++     ->  Protobuf
    //      ------      ---------------------
    //      double		double          (Don't use the types under this comment
    //      float       float           unless you know why you are using them)
    //      int32       int32           sint32 sfixed32
    //      int64       int64           sint64 sfixed64
    //      uint32      uint32          fixed32
    //      uint64      uint64          fixed64
    //      bool        bool
    //      string      string
    //      string      bytes
    

    
    
    ////////////////////////////////////////////////
    //
    //  In case we want to change float type precision, we have proposed using a "real" type that we can define
    //  as appropriate.  The typedefs would look something like this pseudo-pseudo-code example:
    
    // typedef float       real32;
    // typedef double      real64;
    // typedef long double real80;
    // typedef quad        real128;

    //#if defined HAS_LONG_DOUBLE
    // typedef long double real_max;
    //#elif defined HAS_QUAD
    // typedef quad        real_max;
    //#else
    // typedef double      real_max;
    //#endif
    
    // Or something like that...
    
}

#endif
