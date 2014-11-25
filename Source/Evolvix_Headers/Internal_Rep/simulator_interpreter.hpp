//
//  Header.h
//  Evolvix
//
//  Created by Iratxo on 9/29/14.
//
//

#ifndef Evolvix_simulator_interpreter_h
#define Evolvix_simulator_interpreter_h

namespace tool = Evolvix::Tool;

namespace Evolvix {
    namespace Internal_Rep {
            
        struct SimulatorInterpreter {
            SimulatorInterpreter(){ defineMainFunctions();}
            
            void parse(Expression& proto_message){
                std::string main_command = proto_message.fragments(0).text();
                main_functions[main_command](proto_message);
            }
            
            Simulator_ptr getSimulator(){ return current_simulator;}
            
        private:
            void addSimulator(Expression& msg){
                auto simulator_type = msg.fragments(1).text();
                current_simulator = std::make_shared<Simulator>();
                current_simulator->name = simulator_type;
            }
            
            void setTime(Expression& msg){
                current_simulator->start_time = tool::cast<double>(msg.fragments(1).text());
                current_simulator->stop_time  = tool::cast<double>(msg.fragments(2).text());
            }
            
            void setSimulatorOptions(Expression& msg){
                for(auto& frag : msg.fragments()) current_simulator->options.push_back(frag.text());
                current_simulator->options.pop_front();
            }
            
            void defineMainFunctions(){
                main_functions["addSimulator"]        = [this](Expression& msg){ addSimulator(msg);};
                main_functions["setTime"]             = [this](Expression& msg){ setTime(msg);};
                main_functions["setSimulatorOptions"] = [this](Expression& msg){ setSimulatorOptions(msg);};
            }
            
            std::map<std::string, std::function<void(Expression&)>> main_functions;
            Simulator_ptr current_simulator;
        };
    }
}

#endif
