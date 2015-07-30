//
//  main.cpp
//  TimeSeries_Test
//
//  Created by Iratxo on 6/9/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#include <iostream>
#include <vector>
#include <utility>
#include <memory>
#include <functional>
#include <map>
#include <queue>
#include <string>
#include <limits>
#include <stdlib.h>
#include <random>

#include "gtest/gtest.h"

#include "TimeSeries_Observer/apis/cppapi.hpp"
#include "TimeSeries_Observer/TSVM.hpp"

#include "mocks.hpp"

#include "interpolator_test.hpp"
#include "timelimiter_test.hpp"
#include "valuelimiter_test.hpp"
#include "discretizer_test.hpp"
#include "transformer_test.hpp"
#include "arithmetic_test.hpp"

/*
#include "blocks_test.hpp"
#include "excluder_test.hpp"
#include "thread_test.hpp"
#include "process_test.hpp"
#include "oldobserver_test.hpp"
#include "observer_test.hpp"
*/

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
