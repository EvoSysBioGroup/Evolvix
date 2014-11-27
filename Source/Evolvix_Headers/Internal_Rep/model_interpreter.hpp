//
//  modelparser.h
//  Evolvix
//
//  Created by Iratxo on 9/25/14.
//
//

#ifndef Evolvix_model_interpreter_h
#define Evolvix_model_interpreter_h

namespace tool = Evolvix::Tool;

namespace Evolvix {
    namespace Internal_Rep {
                
        struct ModelInterpreter {
            ModelInterpreter(SymbolContainer_ptr symbol_memory):
            symbol_memory(symbol_memory){
                current_model = std::make_shared<Model>();
                current_model->name = "myModel";
                defineMainFunctions();
            }
        
        void parse(Expression& proto_message){
            std::string main_command = proto_message.fragments(0).text();
            try {
            main_functions[main_command](proto_message);
                
            } catch(std::exception& e) {
                produceErrorMsg(proto_message);
               // exit(1);
            }
        }
        
        Model_ptr getModel(){ return current_model;}
        
        private:
            void addPart(Expression& msg){
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                symbol->calculated = false;
                current_model->addPart(symbol);
            }
            
            void setValue(Expression& msg){
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<double>(msg.fragments(2).text());
                symbol->value = value;
            }
            
            void addAction(Expression& msg){
                auto name = msg.fragments(1).text();
                if(name == "unnamed") name = name + "_" + std::to_string(current_model->actions.size());
                
                current_action = std::make_shared<Action>();
                current_action->name = name;
                current_model->addAction(current_action);
            }
            
            void addToLHS(Expression& msg){
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<size_t>(msg.fragments(2).text());
                
                symbol->calculated = false;
                current_action->lhs_parts[symbol] += value;
                current_model->linkPartAction(symbol, current_action);
            }
            
            void addToRHS(Expression& msg){
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<size_t>(msg.fragments(2).text());
                
                symbol->calculated = false;
                current_action->rhs_parts[symbol] += value;
                current_model->linkPartAction(symbol, current_action);
            }
            
            void setRate(Expression& msg){
                auto rate = msg.fragments(1).text();
                auto reversible = tool::cast<bool>(msg.fragments(2).text());
                
                current_action->rate_expression = rate;
                current_action->reversible      = reversible;
            }
            
            void produceErrorMsg(Expression& msg){
                std::stringstream error;
                error << "MODEL INTERPRETER ERROR: Invalid Call" << std::endl;
                error << "Call : \"";
                int i = 0;
                for(auto& frag : msg.fragments()){
                    error << frag.text();
                    if(i == 0){
                        error << "(";
                    } else if(i != msg.fragments_size()-1){
                        error << ",";
                    } else {
                        error << ")";
                    }
                }
                error << "\" is invalid or it does not exist" << std::endl;
                std::cerr << error.str() << std::endl;
            }
            
            void defineMainFunctions(){
                main_functions["addPart"]   = [this](Expression& msg) { addPart(msg);};
                main_functions["setValue"]  = [this](Expression& msg) { setValue(msg);};
                
                main_functions["addAction"] = [this](Expression& msg) { addAction(msg);};
                main_functions["addToLHS"]  = [this](Expression& msg) { addToLHS(msg);};
                main_functions["addToRHS"]  = [this](Expression& msg) { addToRHS(msg);};
                main_functions["setRate"]   = [this](Expression& msg) { setRate(msg);};
            }
            
            SymbolContainer_ptr symbol_memory;
            
            Action_ptr current_action;
            Model_ptr current_model;
            
            std::unordered_map<std::string, std::function<void(Expression&)>> main_functions;
        };
    }
}

#endif
