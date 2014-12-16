
///
///  @file  SSA_SDM_Test.cpp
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
///  @todo      none
///  @bug       none
////////////////////////////////////////////////////////////////////////////////
///  @brief     Tests the SDM simulator.
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#include <gtest/gtest.h>

#include <boost/filesystem/operations.hpp>

#include "Evolvix_Headers/Model_Analyzer/SSA_SDM/ssa_sdm.hpp"
#include "Evolvix_Headers/Query/TimeSeries_Amounts_Manager/timeseries_values_observer.hpp"
#include "Evolvix_Headers/internal_rep.hpp"

namespace EMA = Evolvix::Analyzers;
namespace EIR = Evolvix::Internal_Rep;
namespace E = ::Evolvix;
/*
//since Build_Dir is in an unnamed namespace, it is not accessible outside the
//translation unit
namespace {
    std::string Build_Dir;
}

class Build_Dir_Env : public ::testing::Environment {
public:
    Build_Dir_Env(const std::string& Dir_rpar) {
        Build_Dir = Dir_rpar;
    }
};

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    
    //argv[0] contains the path to the executable for this file
    std::string Dir =
        boost::filesystem::path(argv[0]).parent_path().string();
    ::testing::AddGlobalTestEnvironment(new Build_Dir_Env(Dir));
    
    return RUN_ALL_TESTS();
}

class Quest_Tests : public ::testing::Test {
protected:
    //SetUp puts the Evolvix Quest file path into Quest_Path_Stream
    //the name of the current test dictates which Quest file is chosen
    virtual void SetUp() {
        std::stringstream Quest_Path_Stream;
        Quest_Path_Stream
        << Build_Dir
        << "/Quest_Files/"
        << ::testing::UnitTest::GetInstance()->current_test_info()->name()
        << ".epb";
        
        if(! boost::filesystem::exists(Quest_Path_Stream.str())) FAIL();
        
        EIR::Protobuf::Quest* Internal_Rep_ptr = new EIR::Protobuf::Quest;
        std::ifstream Quest_Stream(Quest_Path_Stream.str().c_str(),
                                   std::ios::in | std::ios::binary);
        
        if(! Internal_Rep_ptr->ParseFromIstream(&Quest_Stream)) {
            ELOG(CRITICAL) << "Could not parse the Quest file "
                        << Quest_Path_Stream.str();
            FAIL();
        }
        EIR::Interface_Transformer Quest_Transform(Internal_Rep_ptr);
        IntRep.Set_Internal_Rep(Internal_Rep_ptr);
        Quest_Transform.Expand_Representation();
        IntRep.Set_EIR__Simulation__Simulation_ID(0);
        tso.initialize(interface_output, SDM_Sim);
    }
    
    EIR::InterfaceOutput interface_output;
    EIR::Interface_Output IntRep;
    E::Query::EvolvixTSO tso;
    EMA::SSA_SDM SDM_Sim;
};

//does not have an associated issue
TEST_F(Quest_Tests, Negative_Rate) {
    EXPECT_THROW(SDM_Sim.initialize(IntRep), E::Worker_Exception);
}

//see EWORKER-6
TEST_F(Quest_Tests, All_Initial_Propensities_Zero) {
    SDM_Sim.initialize(IntRep);
    SDM_Sim.start(tso);
    ELOG(INFO) << "Warning is expected as part of the test.";
}

//see ETOOLS-43
TEST_F(Quest_Tests, First_Action_Zero_Propensity) {
    SDM_Sim.initialize(IntRep);
    SDM_Sim.start(tso);
}

//see ETOOLS-40
TEST_F(Quest_Tests, Stoich_Equal_To_10) {
    SDM_Sim.initialize(IntRep);
    SDM_Sim.start(tso);
}

//see ESHARED-17
TEST_F(Quest_Tests, LargeConstant_1000point2) {
    SDM_Sim.initialize(IntRep);
    SDM_Sim.start(tso);
}

//see ESHARED-17
TEST_F(Quest_Tests, LargeConstant_1000) {
    SDM_Sim.initialize(IntRep);
    SDM_Sim.start(tso);
}



*/
