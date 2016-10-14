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
                
        struct  ModelInterpreter {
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
                throw std::logic_error(produceErrorMsg(proto_message));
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
                
                current_action = std::make_shared<Action_UpdPureFast__MMv3r0p0_LL>();
                current_action->name = name;
                current_model->addAction(current_action);
            }
            
            
            // Loewe  TODO add the other parts of action here   for UpdPureFast__MMv3r0p0_LL
            
            void Part_OnlyConsumed    (Expression& msg){   // addToLHS_Action_Part_OnlyConsumed__UpdPureFast__MMv3r0p0_LL
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<size_t>(msg.fragments(2).text());
                
                symbol->calculated = false;
                current_action->Part_OnlyConsumed[symbol] += value;
                current_model->linkPartAction(symbol, current_action);
            }
            
            void Part_OnlyProduced   (Expression& msg){  // addToRHS_Action_Part_OnlyProduced__UpdPureFast__MMv3r0p0_LL
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<size_t>(msg.fragments(2).text());
                
                symbol->calculated = false;
                current_action->Part_OnlyProduced[symbol] += value;
                current_model->linkPartAction(symbol, current_action);
            }
            

            
            
            void Part_OnlyRequired   (Expression& msg){  // addToRHS_Action_Part_OnlyRequired__UpdPureFast__MMv3r0p0_LL
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<size_t>(msg.fragments(2).text());
                
                symbol->calculated = false;
                current_action->Part_OnlyRequired[symbol] += value;
                current_model->linkPartAction(symbol, current_action);
            }
            
            
            void Part_OnlyModulates   (Expression& msg){  // addToRHS_Action_Part_OnlyModulates__UpdPureFast__MMv3r0p0_LL
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<size_t>(msg.fragments(2).text());
                
                symbol->calculated = false;
                current_action->Part_OnlyModulates[symbol] += value;
                current_model->linkPartAction(symbol, current_action);
            }
            
            
            void Part_OnlyInhibits_WithoutConsumption   (Expression& msg){  // addToRHS_Action_Part_OnlyInhibits_WithoutConsumption__UpdPureFast__MMv3r0p0_LL
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<size_t>(msg.fragments(2).text());
                
                symbol->calculated = false;
                current_action->Part_OnlyInhibits_WithoutConsumption[symbol] += value;
                current_model->linkPartAction(symbol, current_action);
            }
            
            
            void Part_OnlyInhibits_WithConsumption   (Expression& msg){  // addToRHS_Action_Part_OnlyInhibits_WithConsumption__UpdPureFast__MMv3r0p0_LL
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<size_t>(msg.fragments(2).text());
                
                symbol->calculated = false;
                current_action->Part_OnlyInhibits_WithConsumption[symbol] += value;
                current_model->linkPartAction(symbol, current_action);
            }
            
            
            void RateAs_Rates   (Expression& msg){  // addToRHS_Action_RateAs_Rates__UpdPureFast__MMv3r0p0_LL
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<size_t>(msg.fragments(2).text());
                
                symbol->calculated = false;
                current_action->RateAs_Rates[symbol] += value;
                current_model->linkPartAction(symbol, current_action);
            }
            
            
            void RateAs_LifeTime   (Expression& msg){  // addToRHS_Action_RateAs_LifeTime_UpdPureFast__MMv3r0p0_LL
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<size_t>(msg.fragments(2).text());
                
                symbol->calculated = false;
                current_action->RateAs_LifeTime[symbol] += value;
                current_model->linkPartAction(symbol, current_action);
            }
            
            
            void RateAs_HalfLife   (Expression& msg){  // addToRHS_Action_RateAs_HalfLife__UpdPureFast__MMv3r0p0_LL
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<size_t>(msg.fragments(2).text());
                
                symbol->calculated = false;
                current_action->RateAs_HalfLife[symbol] += value;
                current_model->linkPartAction(symbol, current_action);
            }
            
            
            void RateAs_Doubling   (Expression& msg){  // addToRHS_Action_RateAs_Doubling__UpdPureFast__MMv3r0p0_LL
                auto symbol = symbol_memory->at(msg.fragments(1).text());
                auto value  = tool::cast<size_t>(msg.fragments(2).text());
                
                symbol->calculated = false;
                current_action->RateAs_Doubling[symbol] += value;
                current_model->linkPartAction(symbol, current_action);
            }
            
            
            
            
            
            
            
            
            void setRate(Expression& msg){
                auto rate = msg.fragments(1).text();
                auto reversible = tool::cast<bool>(msg.fragments(2).text());
                
                current_action->rate_expression = rate;
                current_action->reversible      = reversible;
            }
            
            /*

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
*/
            
            
            
            std::string produceErrorMsg(Expression& msg){
                std::stringstream error;
                error << "MODEL INTERPRETER ERROR:" << std::endl;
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
                return error.str();
            }
            
            void defineMainFunctions(){
                main_functions["addPart"]   = [this](Expression& msg) { addPart(msg);};
                main_functions["setValue"]  = [this](Expression& msg) { setValue(msg);};
                
                main_functions["addAction"] = [this](Expression& msg) { addAction(msg);};
                
                main_functions["Action_add_Part_OnlyConsumed"]  = [this](Expression& msg) { Part_OnlyConsumed(msg);};        //  see Action_UpdPureFast__MMv3r0p0_LL
                main_functions["Action_add_Part_OnlyProduced"]  = [this](Expression& msg) { Part_OnlyProduced(msg);};        //  see Action_UpdPureFast__MMv3r0p0_LL
                main_functions["Action_add_Part_OnlyRequired"]  = [this](Expression& msg) { Part_OnlyRequired(msg);};        //  see Action_UpdPureFast__MMv3r0p0_LL
                main_functions["Action_add_Part_OnlyModulates"]  = [this](Expression& msg) { Part_OnlyModulates(msg);};        //  see Action_UpdPureFast__MMv3r0p0_LL
                main_functions["Action_add_Part_OnlyInhibits_WithoutConsumption"]  = [this](Expression& msg) { Part_OnlyInhibits_WithoutConsumption(msg);};        //  see Action_UpdPureFast__MMv3r0p0_LL
                main_functions["Action_add_Part_OnlyInhibits_WithConsumption"]  = [this](Expression& msg) { Part_OnlyInhibits_WithConsumption(msg);};        //  see Action_UpdPureFast__MMv3r0p0_LL
                main_functions["Action_add_RateAs_Rates"]  = [this](Expression& msg) { RateAs_Rates(msg);};        //  see Action_UpdPureFast__MMv3r0p0_LL
                main_functions["Action_add_RateAs_LifeTime"]  = [this](Expression& msg) { RateAs_LifeTime(msg);};        //  see Action_UpdPureFast__MMv3r0p0_LL
                main_functions["Action_add_RateAs_HalfLife"]  = [this](Expression& msg) { RateAs_HalfLife(msg);};        //  see Action_UpdPureFast__MMv3r0p0_LL
                main_functions["Action_add_RateAs_Doubling"]  = [this](Expression& msg) { RateAs_Doubling(msg);};        //  see Action_UpdPureFast__MMv3r0p0_LL
                
          //     main_functions["addToLHS"]  = [this](Expression& msg) { addToLHS(msg);};        // not in Action_UpdPureFast__MMv3r0p0_LL
          //      main_functions["addToRHS"]  = [this](Expression& msg) { addToRHS(msg);};        // not in Action_UpdPureFast__MMv3r0p0_LL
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
