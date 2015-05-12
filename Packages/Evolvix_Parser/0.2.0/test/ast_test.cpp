    ///
    ///  @file ast_test.cpp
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
#include "ast.hpp"

using namespace Evolvix;

class AssignmentNodeTest : public ::testing::Test {
    protected:
        AssignmentNodeTest()
        : id(new IdentifierNode("id")),
          expr(new NumberLiteralNode("1")),
          assignment(id, expr) {}

        IdentifierNode* id;
        ExpressionNode* expr;
        AssignmentNode assignment;
};

TEST(ASTTest, constructor) {
    QuestNode* node = new QuestNode;
    AST ast(node);
}

TEST(ASTTest, null_head) {
    EXPECT_THROW(AST(nullptr), std::runtime_error);
}

TEST(IdentifierNodeTest, toString) {
    IdentifierNode node("token");
    EXPECT_EQ("token", node.toString());
}

TEST(IdentifierNodeTest, empty_token) {
    EXPECT_THROW(IdentifierNode node(""), std::runtime_error);
}

TEST(NumberLiteralNodeTest, getType) {
    NumberLiteralNode node("1");
    EXPECT_EQ("number", node.getType());
}

TEST(NumberLiteralNodeTest, evaluate) {
    NumberLiteralNode node("1");
    auto val = node.evaluate();
    ASSERT_TRUE(val.get());
    EXPECT_EQ("1", val->toString());
}

TEST(NumberLiteralNodeTest, toString) {
    NumberLiteralNode node("1");
    EXPECT_EQ("1", node.toString());
}

TEST(NumberLiteralNodeTest, empty_token) {
    EXPECT_THROW(NumberLiteralNode node(""), std::runtime_error);
}

TEST(TextLiteralNodeTest, toString) {
    TextLiteralNode node("'asd'");
    EXPECT_EQ("'asd'", node.toString());
}

TEST(TextLiteralNodeTest, getType) {
    TextLiteralNode node("'asd'");
    EXPECT_EQ("text", node.getType());
}

TEST(TextLiteralNodeTest, evaluate) {
    TextLiteralNode node("'test'");
    auto val = node.evaluate();
    ASSERT_TRUE(val.get());
    EXPECT_EQ("test", val->toString());
}

TEST(TextLiteralNodeTest, evaluateEmptyString) {
    TextLiteralNode node("''");
    auto val = node.evaluate();
    ASSERT_TRUE(val.get());
    EXPECT_EQ("", val->toString());
}

TEST(TextLiteralNodeTest, empty_token) {
    EXPECT_THROW(TextLiteralNode node(""), std::runtime_error);
}

TEST_F(AssignmentNodeTest, toString) {
    EXPECT_EQ("id will be assigned the value 1\n", assignment.toString());
}

TEST_F(AssignmentNodeTest, getID) {
    EXPECT_EQ(id->toString(), assignment.getID().toString());
}

TEST_F(AssignmentNodeTest, getExpr) {
    EXPECT_EQ(expr->toString(), assignment.getExpr().toString());
}

TEST_F(AssignmentNodeTest, null_children) {
    IdentifierNode* id1 = nullptr;
    ExpressionNode* expr1 = new NumberLiteralNode("1");
    EXPECT_THROW(AssignmentNode(id1, expr1), std::runtime_error);

    IdentifierNode* id2 = new IdentifierNode("id");
    ExpressionNode* expr2 = nullptr;
    EXPECT_THROW(AssignmentNode(id2, expr2), std::runtime_error);
}

TEST(QuestNodeTest, addChild) {
    auto id = new IdentifierNode("id");
    auto expr = new NumberLiteralNode("1");
    auto assignment = new AssignmentNode(id, expr);

    QuestNode quest;
    quest.addChild(assignment);
}

TEST(QuestNodeTest, null_child) {
    QuestNode quest;
    EXPECT_THROW(quest.addChild(nullptr), std::runtime_error);
}

