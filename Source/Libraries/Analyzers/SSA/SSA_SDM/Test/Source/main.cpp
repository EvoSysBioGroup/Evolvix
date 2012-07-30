//
//  main.cpp
//  SDM
//
//  Created by Kurt Ehlert on 6/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#include <iostream>
#include <Simulator.h>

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

