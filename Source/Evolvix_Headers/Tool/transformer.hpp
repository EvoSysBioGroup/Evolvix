//
//  transformer.hpp
//  Evolvix
//
//  Created by Iratxo on 9/30/14.
//
//

#ifndef Evolvix_transformer_hpp
#define Evolvix_transformer_hpp

namespace Evolvix {
    namespace Tool {
        namespace MassAction {
            inline Propensity constructPropensity(Action_ptr action) {
                std::stringstream expression;
                expression << action->rate_expression;
                
                for(auto& consumed_part : action->lhs_parts) {
                    auto part_name   = consumed_part.first->name;
                    auto amount_used = consumed_part.second.quantity;
                    
                    if(amount_used > 1) {
                        expression << "*nCr(" << part_name << "," << amount_used << ")";
                    } else {
                        expression << "*" << part_name;
                    }
                    
                }
                return expression.str();
            }
            
            inline std::string constructEquation(Symbol_ptr part, std::unordered_map<Action_ptr, LawData>& action_parameters) {
                std::stringstream equation;
                
                for(auto& action : action_parameters) {
                    auto net_change = action.second.second;
                    auto rate       = action.second.first;
                    
                    if(net_change != 0){
                        if(!equation.str().empty() && net_change > 0) equation << "+";
                        equation << net_change << "*" << rate << " ";
                    }
                }
                if(equation.str().empty()) equation << part->value;
                //if(equation.str().empty()) std::cout << "IS EMPTY " << part->name << std::endl;
                //std::cout << equation.str() << "  :"  << part->name << std::endl;
                return equation.str();
            }
            
            inline double constructNetChange(Symbol_ptr part, Action_ptr action){
                int change = 0;
                
                auto it = action->lhs_parts.find(part);
                if(it != action->lhs_parts.end()){
                    change -= it->second.quantity;
                }
                
                it = action->rhs_parts.find(part);
                if(it != action->rhs_parts.end()){
                    change += it->second.quantity;
                }
                return change;
            }
            
            inline std::unordered_map<Action_ptr, LawData> getKinetics(Symbol_ptr& part, std::set<Action_ptr>& actions){
                std::unordered_map<Action_ptr, LawData> action_parameters;
                for(auto& action : actions){
                    auto change = constructNetChange(part, action);
                    auto rate   = constructPropensity(action);
                    action_parameters[action] = std::make_pair(rate, change);
                }
                return action_parameters;
            }
            
            inline DifferentialEquation constructDifferentialEquation(Symbol_ptr part, std::set<Action_ptr>& actions) {
                auto action_parameters = getKinetics(part, actions);
                return constructEquation(part, action_parameters);
            }
        }
        
        inline double getNetChange(Symbol_ptr part, Action_ptr action){
            return MassAction::constructNetChange(part, action);
        }
        
        inline Propensity getPropensity(Action_ptr action){
            return MassAction::constructPropensity(action);
        }
        
        inline std::map<Symbol_ptr, DifferentialEquation> getDifferentialEquations(Model_ptr model){
            std::map<Symbol_ptr, DifferentialEquation> equations;
            auto parts = model->getParts();
            
            for(auto& part : parts){
                auto actions = model->getActionsOfPart(part);
                auto equation = MassAction::constructDifferentialEquation(part, actions);
                if(!equation.empty()) equations[part] = equation;
            }
            return equations;
        }
    }
}

#endif
