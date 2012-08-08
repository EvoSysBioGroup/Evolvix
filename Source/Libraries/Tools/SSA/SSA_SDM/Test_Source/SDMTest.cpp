//
//  main.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include <iostream>
#include <Simulator.h>


/*
#include "gtest/gtest.h"

class SDMTest : public testing::Test {
    protected:
        //construct some stuff
        SDMTest() {}
    
        //destroy some stuff
        ~SDMTest() {}
    
        //setup some stuff
        virtual void SetUp() {
            std::cout << "in setup" << "\n";
            std::cout << "1: " << sim1.Get_Time_Global_Stop() << "\n";
        }
    
        //tear down some stuff
        virtual void TearDown() {
            std::cout << "in teardown" << "\n";
        }
    
        Simulator sim1;
};

TEST_F(SDMTest, TestingTimeToStopShouldPass) {
     std::cout << "2: " << sim1.Get_Time_Global_Stop() << "\n";
    sim1.Set_Time_Global_Stop(200);
    ASSERT_EQ(200, sim1.Get_Time_Global_Stop());
}

TEST_F(SDMTest, TestingTimeToStopShouldFail) {
     std::cout << "3: " << sim1.Get_Time_Global_Stop() << "\n";
    ASSERT_EQ(200, sim1.Get_Time_Global_Stop());
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

*/






int main () {
    std::cout << "Sim1\n";
    Simulator* sim1 = new Simulator();
    
    //if we don't wait a bit, then the two simulators have the same seed
    //need to resolve this if we run many simulations
    //we could give the first Simulator a random number generator, then give the following simulators the same generator
    //might need to worry about the period of the PRNG if enough simulators run for a long time
    sleep(2);
    std::cout << "\n Sim2\n";
    Simulator* sim2 = new Simulator();
    return 0;
}

