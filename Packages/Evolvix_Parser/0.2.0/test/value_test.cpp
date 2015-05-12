    ///
    ///  @file value_test.cpp
    ///
    ///  Licensing of this file is governed by the Evolvix Contributors License Agreement
    ///  as described at http://evolvix.org/intro/legal
    ///
    ///  The license chosen for this file is the BSD-3-Clause
    ///  ( http://opensource.org/licenses/BSD-3-Clause ):
    ///
    ///  Copyright (c) 6/27/13  Authors and contributors as listed in the corresponding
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
    ///  @todo      <#ToDo_here#>
    ///  @bug       <#ToDo_here#>
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief     <#ToDo_brief_description#>
    ///  @details   <#ToDo_detailed_description#>
    ////////////////////////////////////////////////////////////////////////////////

#include "gtest/gtest.h"
#include "number.hpp"
#include "text.hpp"

using namespace Evolvix;

TEST(NumberTest, string_constructor) {
    Number num("123");
    EXPECT_EQ(num.toString(), "123");
}

TEST(NumberTest, type) {
    Number num("123");
    EXPECT_EQ("number", num.type);
}

TEST(NumberTest, copy) {
    Number num("123");
    auto copy = num.copy();
    ASSERT_TRUE(copy.get());
    EXPECT_EQ("number", copy->type);
    EXPECT_EQ("123", copy->toString());
}

TEST(NumberTest, string_constructor_odd_format) {
    Number num("    123   \t");
    EXPECT_EQ("123", num.toString());
}

TEST(NumberTest, string_constructor_negative) {
    Number num("-123");
    EXPECT_EQ("-123", num.toString());
}

TEST(NumberTest, string_constructor_malformed) {
    EXPECT_ANY_THROW(Number("test"));
}

TEST(NumberTest, addition_overload) {
    Number num1("1");
    Number num2("2");
    EXPECT_EQ("3", (num1 + num2).toString());
}

TEST(NumberTest, subtraction_overload) {
    Number num1("5");
    Number num2("2");
    EXPECT_EQ("3", (num1 - num2).toString());
}

TEST(NumberTest, multiplication_overload) {
    Number num1("5");
    Number num2("7");
    EXPECT_EQ("35", (num1 * num2).toString());
}

TEST(NumberTest, division_overload) {
    Number num1("20");
    Number num2("2");
    EXPECT_EQ("10", (num1 / num2).toString());
}

TEST(TextTest, default_constructor) {
    Text text;
    EXPECT_EQ("", text.toString());
}

TEST(TextTest, type) {
    Text text;
    EXPECT_EQ("text", text.type);
}

TEST(TextTest, copy) {
    Text text("myText");
    auto copy = text.copy();
    ASSERT_TRUE(copy.get());
    EXPECT_EQ("text", copy->type);
    EXPECT_EQ("myText", copy->toString());
}

TEST(TextTest, toString) {
    Text text("myText");
    EXPECT_EQ("myText", text.toString());
}

