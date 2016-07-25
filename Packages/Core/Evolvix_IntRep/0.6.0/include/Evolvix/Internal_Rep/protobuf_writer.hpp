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
            fail(false),
            current_list(0),
            current_memory(0),
            expression_index(0){
                convention_map["TimeSeries"] = Protobuf::EEMCC_Worker_Query;
                convention_map["Model"]      = Protobuf::EEMCC_Worker_Model;
                convention_map["Simulator"]  = Protobuf::EEMCC_Worker_Simulator;
                
                list_memory.add_expressionlist();
                list_memory.mutable_expressionlist(0)->set_calling_convention(current_convention);
            }
            
            void setConvention(std::string convention){
                current_convention = convention_map[convention];
                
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
                    if(parameter.empty()) printError(expression_call, fragment_index);
                    
                    expression.add_fragments();
                    expression.mutable_fragments(fragment_index)->set_text(parameter);
                    fragment_index++;
                }

                list_memory.mutable_expressionlist(current_list)->add_expressions();
                list_memory.mutable_expressionlist(current_list)->mutable_expressions(expression_index)->CopyFrom(expression);
                expression_index++;
            }
            
            void loadtoQuestFile(Protobuf::Quest* quest_ptr){
                if(fail) exit(1);
                quest_ptr->add_expressionlistmemory();
                quest_ptr->mutable_expressionlistmemory(current_memory)->CopyFrom(list_memory);
                list_memory.Clear();
                current_list = -1;
            }
        
        private:
            
            void printError(std::initializer_list<std::string> expression_call, int fragment_index){
                fail = true;
                std::stringstream error;
                error << "PACKER ERROR: EMPTY PARAMETER IN CALL : " << std::endl;
                error << "call( ";
                for(auto it = expression_call.begin(); it != expression_call.end(); it++){
                    error << *it;
                    if(it != expression_call.end()-1) {
                        error << ", ";
                    }
                }
                
                error << ")" << std::endl;
                error << "Parameter " << ++fragment_index << " is missing" << std::endl;
                error << std::endl;
                
                std::cerr << error.str() << std::endl;
            }
            
            std::unordered_map<std::string, Convention> convention_map;
            Convention current_convention;
            ListMemory list_memory;
            
            bool fail;
            int current_list;
            int current_memory;
            int expression_index;
        };
    }
}

#endif
