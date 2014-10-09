///
///  @file  TimeSeries_Amounts_Manager.hpp
///
///  Licensing of this file is governed by the Evolvix Contributors License Agreement
///  as described at http://evolvix.org/intro/legal
///
///  The license chosen for this file is the BSD-3-Clause
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///
///  Copyright (c) 6/21/13  Authors and contributors as listed in the corresponding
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
///  @todo      none
///  @bug       none
////////////////////////////////////////////////////////////////////////////////
///  @brief     none
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#ifndef TimeSeries_Amounts_MANAGER_H
#define	TimeSeries_Amounts_MANAGER_H

#include <Evolvix_Headers/internal_rep.hpp>
#include "TimeSeries_Observer/TSVM.hpp"

#include <fstream>
#include <iomanip>

namespace Evolvix {
    namespace Query {
        struct FileWriter {
            
            void report(TS_Name& ts_name,
                        Symbol_ptr& symbol,
                        double time,
                        double value){
                
                outputs[ts_name][symbol].report({time, value});
            }
            
            void checkIfSimultaneous(TimeSeries_ptr query){
                if(query->process_type == "Simultaneously") single_file_query.insert(query->ts_name);
            }
            
            void createFiles(){
                for(auto& ts : outputs){
                    auto ts_name = ts.first;
                    if(single_file_query.find(ts_name) == single_file_query.end()){
                        createSimpleFile(ts_name, ts.second);
                    } else {
                        createMultipleColumnFile(ts_name, ts.second);
                    }
                }
            }
        private:
            void createMultipleColumnFile(TS_Name ts_name, DatapointHub& data_table){
                std::string filename;
                filename = "TS_Sync_" + ts_name + ".txt";
                std::fstream doc(filename, std::fstream::out);
                doc << "Time";
                for(auto& symbol_data : data_table){
                    auto symbol = symbol_data.first;
                    doc << "\t" << symbol->name;
                }
                doc << std::endl;
                
                while(!data_table.isEmpty()){
                    doc << std::fixed << std::setprecision(15) << data_table.begin()->second.peekNext().time;
                    for(auto& symbol_data : data_table){
                        doc << "\t" << symbol_data.second.printNext().value;
                    }
                    doc << std::endl;
                }
                doc.close();
            }
            
            void createSimpleFile(TS_Name ts_name, DatapointHub& data_table){
                
                for(auto& symbol_data : data_table){
                    auto symbol = symbol_data.first;
                    auto dataqueue = symbol_data.second;
                    
                    std::string filename;
                    filename = "TS_" + ts_name + "_" + symbol->name + ".txt";
                    std::fstream doc(filename, std::fstream::out);
                    doc << "Time" << "\t" << symbol->name << std::endl;
                    
                    while(!dataqueue.isEmpty()){
                        doc << std::fixed << std::setprecision(15) << dataqueue.printNext() << std::endl;
                    }
                    doc.close();
                }
            }
            
            std::unordered_map<TS_Name, DatapointHub> outputs;
            std::set<TS_Name> single_file_query;
        };
        
        struct EvolvixTSO {
            void initialize(Task_ptr task){
                tso.setDrainClass(file_writer);
                
                for(auto& query : task->queries){
                    file_writer.checkIfSimultaneous(query);
                    tso.insertQuery(query);
                }
            }
            void report(const double& time){ tso.report(time);}
            
            void reportWithHint(const double& time, const std::vector<Symbol_ptr>& symbols){
                tso.reportWithHint(time, symbols);
            }
            
            void dumpToDisk(){ file_writer.createFiles();}
            
        private:
            TimeSeriesObserver::Observer tso;
            FileWriter file_writer;
        };
   }
}
#endif	/* TimeSeries_Amounts_MANAGER_H */