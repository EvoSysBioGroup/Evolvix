//
//  parser.hpp
//  TimeSeries
//
//  Created by Iratxo on 7/16/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef Evolvix_protobuf_writer_h
#define Evolvix_protobuf_writer_h

#include <iostream>

namespace Evolvix {
    namespace Internal_Rep {
        typedef Protobuf::Expression_Message            Expression;
        typedef Protobuf::ExpressionFragment_Message    Fragment;
        typedef Protobuf::ExpressionListMemory_Message  ListMemory;
        typedef Protobuf::Evolvix_Expression_Message_CallingConvention_ID_EnumMsg Convention;
        
        struct InterfaceInput {
            InterfaceInput():
            current_convention(Protobuf::EEMCC_Worker_Model),
            current_list(0),
            current_memory(0),
            expression_index(0){
                conv_map["TimeSeries"] = Protobuf::EEMCC_Worker_Query;
                conv_map["Model"]      = Protobuf::EEMCC_Worker_Model;
                conv_map["Simulator"]  = Protobuf::EEMCC_Worker_Simulator;
                
                list_memory.add_expressionlist();
                list_memory.mutable_expressionlist(0)->set_calling_convention(current_convention);
            }
            
            void setConvention(std::string convention){
                current_convention = conv_map[convention];

                if(list_memory.expressionlist(current_list).expressions_size() != 0) {
                    list_memory.add_expressionlist();
                    current_list++;
                }
                expression_index = 0;
                list_memory.mutable_expressionlist(current_list)->set_calling_convention(current_convention);
            }
            
            void call(std::initializer_list<std::string> expression_call) {
                Expression expression;
                
                int fragment_index = 0;
                for(auto parameter : expression_call){
                    expression.add_fragments();
                    expression.mutable_fragments(fragment_index)->set_text(parameter);
                    fragment_index++;
                }

                list_memory.mutable_expressionlist(current_list)->add_expressions();
                list_memory.mutable_expressionlist(current_list)->mutable_expressions(expression_index)->CopyFrom(expression);
                expression_index++;
            }
            
            void loadtoQuestFile(Protobuf::Quest* quest_ptr){
                quest_ptr->add_expressionlistmemory();
                quest_ptr->mutable_expressionlistmemory(current_memory)->CopyFrom(list_memory);
                list_memory.Clear();
                current_list = -1;
                std::cout << quest_ptr->DebugString();
            }
        
        private:
            std::map<std::string, Convention> conv_map;
            Convention current_convention;
            ListMemory list_memory;
            
            int current_list;
            int current_memory;
            int expression_index;
        };
    }
}

#endif
