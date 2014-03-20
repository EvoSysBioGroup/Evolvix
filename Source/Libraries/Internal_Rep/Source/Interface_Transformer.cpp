/// 
///  @file  Interface_Transformer.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/29/13  Authors and contributors as listed in the corresponding 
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

#include "Evolvix_Headers/Internal_Rep.hpp"

namespace EIR = Evolvix::Internal_Rep;
namespace EPB = Evolvix::Internal_Rep::Protobuf;

EIR::Interface_Transformer::Interface_Transformer()
: Internal_Rep_ptr(NULL),
  VolumeCorrection_On(false) {}

EIR::Interface_Transformer::Interface_Transformer(EPB::Quest* const Internal_Rep_ptr_vpar)
: Internal_Rep_ptr(Internal_Rep_ptr_vpar),
  VolumeCorrection_On(false) {}

EIR::Interface_Transformer::Interface_Transformer(EPB::Quest* const Internal_Rep_ptr_vpar,
                                                  const bool VolumeCorrection_On_vpar)
: Internal_Rep_ptr(Internal_Rep_ptr_vpar),
  VolumeCorrection_On(VolumeCorrection_On_vpar) {}

void EIR::Interface_Transformer::Expand_Representation() {
    Construct_TimeSeries();
    Construct_muParser_Expressions();
}

void EIR::Interface_Transformer::Construct_muParser_Expressions() {
        Interface_Output Interface_Out (Internal_Rep_ptr);
    for (size_t Actions=0; Actions < Interface_Out.Get_EIR__Action__ID_Maximal();Actions++){
        Construct_muParser_Expression_rates_For_Action(Actions);
    }
    
    if(Interface_Out.Get_EIR__Simulation__Type(0) == 1){
        Construct_muParser_Expressions_DAE();
    }
}

void EIR::Interface_Transformer::Construct_muParser_Expressions_DAE() {
    Interface_Output Interface_Out (Internal_Rep_ptr);
    
    for (size_t Current_Part = 0; Current_Part < Interface_Out.Get_EIR__Part__ID_Maximal(); Current_Part++) {
        
        EPB::Field_Part_Population* Part_Action_ptr
        =
        Internal_Rep_ptr->
        mutable_part((int)Current_Part)->
        mutable_specific()->
        mutable_does()->
        mutable_population();
        
        std::vector<Evolvix::Action_ID> Actions;
        Actions = Interface_Out.Get_EIR__Part__Actions_Causing_Change(Current_Part);
        
        for (size_t i = 0; i < Actions.size(); i++){
            double NetChange = Interface_Out.Get_EIR__Action__Affects_Part__NetChange_in_PartAmount_AfterAction(Actions[i],Current_Part);
            Part_Action_ptr->mutable_amount_change_rate_causedby_action_compiled((int)i)->set_net_change(NetChange);
            
            std::stringstream Rate;
            
            Rate << Internal_Rep_ptr->
            action(Actions[(int)i]).
            specific().
            does().
            parttransformation_exponentialwaitingtime_forward().
            action_specific_rate_equation_instantiated_muparser();
            
            Part_Action_ptr->mutable_amount_change_rate_causedby_action_compiled((int)i)->set_change_rate(Rate.str());
        }
        Construct_muParser_Expressions_DAE_For_Part(Current_Part, Interface_Out);
    }
    
}

void EIR::Interface_Transformer::Construct_muParser_Expression_rates_For_Action(Evolvix::Action_ID Action_ID_vpar) {
    
    // TODO:
    // 1. loop over and all Consumed parts
    // 2. loop over and all Modifying parts
    
    // 3. For all: construct the muparser expression for ..stim and ..slow Parts
    
    // * loop over all Rates   ((Not now: ANTLR code needs to pass on rates first
    //       the parsing already works,
    //       but the Call to the InternalRep is missing in parser)

    
    ///  just set the one "Rate" that is being used:
    
    std::string Rate
        =
        Internal_Rep_ptr->
        action(   (int)  Action_ID_vpar).
        specific().
        does().
        parttransformation_exponentialwaitingtime_forward().
        rate_equation_input( 0 ).
        content_source().
        value_current();
    
    
    // Start the Expression to be Built for MuParser
    std::stringstream Expression;
    Expression << Rate;
    
    
    
    // 1. Loop over all consumed parts
    
    size_t Consumed_Part_Index_Max
        =
        Internal_Rep_ptr->
        action(  (int)  Action_ID_vpar).
        specific().
        does().
        parttransformation_exponentialwaitingtime_forward().
        part_consumed_size();
    
    
    for(size_t i = 0; i < Consumed_Part_Index_Max; i++) {
        
        // get PartID from ActionElement
        const Part_ID Current_Part_ID
        =
            Internal_Rep_ptr->
            action( (int) Action_ID_vpar ).
            specific().
            does().
            parttransformation_exponentialwaitingtime_forward().
            part_consumed(    (int)    i    ).  // index is here!
            part_id().
            current_id();
        
        // get recognizable Memo_ID for debuggable MuParser expressions
        const std::string Memo_ID
            =
            Internal_Rep_ptr->
            part(  (int)  Current_Part_ID ).
            general().
            is().
            identity().
            item_id().
            memo_id();
        
        // Get the Stoichiometry, which effectively
        // turns this factor into N_Choose_R (= nCr) for any r above 1
        const double Stoichiometry // Amount_Needed  or Amount_Used
            =
            Internal_Rep_ptr->
            action((int)Action_ID_vpar).
            specific().
            does().
            parttransformation_exponentialwaitingtime_forward().
            part_consumed(   (int)  i   ).      // index is here!
            part_amount_change_size_static();
        
        std::string Algebra_Operator ="*" ;
        
//        // Get the MassActionAlgebra_Effect_Type, which effectively
//        // turns this factor into N_Choose_R (= nCr)
//        const std::string MassActionAlgebra_Effect_Type
//            =
//            Internal_Rep_ptr->
//            action((int)Action_ID_vpar).
//            specific().
//            does().
//            parttransformation_exponentialwaitingtime_forward().
//            part_ratemodifying(   (int)  i   ).      // index is here!
//            massactionalgebra_effect_type();
//        
//        
//        if ( MassActionAlgebra_Effect_Type  == "..stim" ) {
//            std::string Algebra_Operator ="*" ;
//        }
//
//        if ( MassActionAlgebra_Effect_Type  == "..slow" ) {
//            std::string Algebra_Operator ="/" ;
//        }
        
        // append this element to the Expression
        // and use N_Choose_K (or nCr) only if needed.
        if(Stoichiometry > 1) {
            Expression
                    << Algebra_Operator
                    <<  "nCr("  << Memo_ID << "," << Stoichiometry << ")";
        } else {
            Expression    << Algebra_Operator   << Memo_ID;
        }
        
        
        
    } // end loop 1 consumed
    
    
    
    
    
    
    // 2. loop over and all Modifying parts
    //    Part_RateModifying
    
    size_t Modifying_Part_Index_Max
        =
        Internal_Rep_ptr->
        action(  (int)  Action_ID_vpar).
        specific().
        does().
        parttransformation_exponentialwaitingtime_forward().
        part_ratemodifying_size();
    
    
    for(size_t i = 0; i < Modifying_Part_Index_Max; i++) {
        
        // get PartID from ActionElement
        const Part_ID Current_Part_ID
        =
            Internal_Rep_ptr->
            action( (int) Action_ID_vpar ).
            specific().
            does().
            parttransformation_exponentialwaitingtime_forward().
            part_ratemodifying(    (int)    i    ).  // index is here!
            part_id().
            current_id();
        
        // get recognizable Memo_ID for debuggable MuParser expressions
        const std::string Memo_ID
            =
            Internal_Rep_ptr->
            part(  (int)  Current_Part_ID ).
            general().
            is().
            identity().
            item_id().
            memo_id();
        
        // Get the Stoichiometry, which effectively
        // turns this factor into N_Choose_R (= nCr) for any r above 1
        const double Stoichiometry  = 1  ;
        
        // no other Stoichiometries are possible at the moment (( lack of upstream code))
        // Amount_Needed  or Amount_Used
//            =
//            Internal_Rep_ptr->
//            action((int)Action_ID_vpar).
//            specific().
//            does().
//            parttransformation_exponentialwaitingtime_forward().
//            part_ratemodifying(   (int)  i   ).      // index is here!
//            part_amount_change_size_static();    /// currently not in Protobuff...
        
        
        
        // Get the MassActionAlgebra_Effect_Type, which effectively
        // turns this factor into N_Choose_R (= nCr)
        const std::string MassActionAlgebra_Effect_Type
            =
            Internal_Rep_ptr->
            action((int)Action_ID_vpar).
            specific().
            does().
            parttransformation_exponentialwaitingtime_forward().
            part_ratemodifying(   (int)  i   ).      // index is here!
            massactionalgebra_effect_type();
        
        std::string Algebra_Operator ="*" ;
        
        if ( MassActionAlgebra_Effect_Type  == "..stim" ) {
            Algebra_Operator ="*" ;
        }

        if ( MassActionAlgebra_Effect_Type  == "..slow" ) {
            std::string Algebra_Operator ="/" ;
        }
        
        // append this element to the Expression
        // and use N_Choose_K (or nCr) only if needed.
        if(Stoichiometry > 1) {
            Expression
                    << Algebra_Operator
                    <<  "nCr("  << Memo_ID << "," << Stoichiometry << ")";
        } else {
            Expression    << Algebra_Operator   << Memo_ID;
        }
        
        
    
        
        
    } // end loop 2   modifying parts
    
    
    
    
    
    
    
                                    // The following code descends from Kurts hack to get Volume to work.
                                    //        //todo remove code till the comment saying "remove up to here"
                                    //        size_t Num_Consumed = Internal_Rep_ptr->
                                    //            action((int)Action_ID_vpar).
                                    //            specific().
                                    //            does().
                                    //            parttransformation_exponentialwaitingtime_forward().part_consumed_size();
                                    //
                                    //        //Part_92 is Volume     was (Part_92*6.022*10^23)   in older codes
                                    //        // This hack is specific for SDM and will destroy any DAE simulations...
                                    //        // also, higher stoichiometries are not handled....
                                    //        switch(Num_Consumed) {
                                    //            case 0: Expression << "*Volume";
                                    //                break;
                                    //            case 1: //do nothing
                                    //                break;
                                    //            case 2: Expression << "/Volume";  
                                    //                break;
                                    //            case 3: Expression << "/(Volume*Volume)";
                                    //                break;
                                    //            default: EXIT_FAILURE;
                                    //        }
                                    //        
                                    //         //  if this action is the action that increases the volume
                                    //         if(Action_ID_vpar == 94) {
                                    //             Expression.str("");
                                    //             Expression << Rate;
                                    //         }
                                    //         
                                    //        //remove up to here   --- end of volume hack....
    
    
    
    
    
    
    // Store results
    
    Internal_Rep_ptr->
    mutable_action((int)Action_ID_vpar)->
    mutable_specific()->
    mutable_does()->
    mutable_parttransformation_exponentialwaitingtime_forward()->
    set_action_specific_rate_equation_instantiated_muparser(Expression.str());
    
    
    
                                    // DEBUG Print to screen to demonstrate what was done
                                    //std::cout << " Action " << Action_ID_vpar  << "\t\t" <<  Expression.str() <<  "\n" ;
                                    
    
    
    
}


void EIR::Interface_Transformer::Construct_muParser_Expressions_DAE_For_Part(Evolvix::Part_ID& Part_ID_vpar, Interface_Output& Interface_Out) {
    
    std::stringstream Expression;
    
    Expression << "-" << Interface_Out.Get_EIR__Part__Memo_ID(Part_ID_vpar) << "d";
    
    EPB::Field_Part_Population* Part_ptr
    =
    Internal_Rep_ptr->
    mutable_part((int)Part_ID_vpar)->
    mutable_specific()->
    mutable_does()->
    mutable_population();
    
    for(size_t Current_Action = 0; Current_Action < Part_ptr->amount_change_rate_causedby_action_compiled_size(); Current_Action++) {

        EPB::Field_Part_Population::Part_Amount_Change_Rate_CausedBy_Action Change_Action_ptr
        = Part_ptr->amount_change_rate_causedby_action_compiled((int)Current_Action);
        
        if(Change_Action_ptr.net_change() != 0){
            if(Change_Action_ptr.net_change() > 0){
                Expression << " +";
            } else {
                Expression << " -";
            }
            if(fabs(Change_Action_ptr.net_change()) != 1){
            Expression << fabs(Change_Action_ptr.net_change()) << "*";
            }
            Expression << Change_Action_ptr.change_rate();
        }
    }
    
    Internal_Rep_ptr->
    mutable_part((int)Part_ID_vpar)->
    mutable_specific()->
    mutable_does()->
    mutable_population()->
    set_part_amount_change_rate_total_compiled_muparser_dae(Expression.str());
}


void EIR::Interface_Transformer::Construct_TimeSeries(){
    Interface_Output Interface_Out (Internal_Rep_ptr);
    Interface_Input Interface_In (Internal_Rep_ptr);
    
    
    if(Interface_Out.Get_EIR__TimeSeriesAmountsManager__ID_Maximal() == 0){
        for( size_t Current_Part = 0; Current_Part < Interface_Out.Get_EIR__Part__ID_Maximal(); Current_Part++){
            Interface_In.Set_EIR__TimeSeries_Details(Interface_In.Add_TimeSeries(),              // TimeSeries_ID
                                                     Interface_In.int_to_string(Current_Part),     // Part_Name
                                                     "",             // RecordFlux [ DEFAULT = false ]
                                                     "",             // PhaseDiagram [ DEFAULT = false ]
                                                     Interface_In.double_to_string(Interface_Out.Get_EIR__Time__Simulation_Start()),// Time_Start
                                                     Interface_In.double_to_string(Interface_Out.Get_EIR__Time__Simulation_Stop()), // Time_Stop
                                                     "",             // LowerLimit_Value [ DEFAULT = 0.123456 ]
                                                     "",             // UpperLimit_Value [ DEFAULT = 0.123456 ]
                                                     "",      // Accuracy [DEFAULT = 0] Relative, Absolute, ErrorOfMagnitude
                                                     "",      // AcurracyTolerance [ DEFAULT = 0 ]
                                                     "",    // AcurracyTolerance_2 [ DEFAULT = 0 ]
                                                     "", // ReportingTime_Interval [ DEFAULT = 0 ]
                                                     "",         // Crossing_Times [ DEFAULT empty ]
                                                     "",       // Crossing_Amounts [ DEFAULT empty ]
                                                     "");              // File_Name  [ DEFAULT empty ]
                                                                   
        }
    } else {
        
        for( size_t Current_TS = 0; Current_TS < Interface_Out.Get_EIR__TimeSeriesAmountsManager__ID_Maximal(); Current_TS++){
            if(Interface_Out.Get_EIR__TimeSeriesAmountsManager__Time_Start(Current_TS) == -1){
                Internal_Rep_ptr->mutable_timeseries(Current_TS)->
                mutable_specific()->mutable_does()->mutable_amount_details()->
                set_starttime(Interface_Out.Get_EIR__Time__Simulation_Start());
            }
            
            if(Interface_Out.Get_EIR__TimeSeriesAmountsManager__Time_Stop(Current_TS) == -1){
                Internal_Rep_ptr->mutable_timeseries(Current_TS)->
                mutable_specific()->mutable_does()->mutable_amount_details()->
                set_stoptime(Interface_Out.Get_EIR__Time__Simulation_Stop());
            }
     
            if (Interface_Out.Get_EIR__TimeSeriesAmountsManager__Flux(Current_TS) && Interface_Out.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance(Current_TS) == -1){
                
                Internal_Rep_ptr->mutable_timeseries(Current_TS)->
                mutable_specific()->mutable_does()->mutable_amount_details()->set_accuracymethod(4);
                
                Internal_Rep_ptr->mutable_timeseries(Current_TS)->
                mutable_specific()->mutable_does()->mutable_amount_details()->set_accuracy(Interface_Out.Get_EIR__Time__Simulation_Stop()/2000);
            }
            
            if (Interface_Out.Get_EIR__TimeSeriesAmountsManager__PhaseDiagram(Current_TS) && Interface_Out.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance(Current_TS) == -1){
                
                Internal_Rep_ptr->mutable_timeseries(Current_TS)->
                mutable_specific()->mutable_does()->mutable_amount_details()->set_accuracymethod(4);
                
                Internal_Rep_ptr->mutable_timeseries(Current_TS)->
                mutable_specific()->mutable_does()->mutable_amount_details()->set_accuracy(Interface_Out.Get_EIR__Time__Simulation_Stop()/3000);
            }
            
            if(Interface_Out.Get_EIR__TimeSeriesAmountsManager__Time_Start(Current_TS) > Interface_Out.Get_EIR__TimeSeriesAmountsManager__Time_Stop(Current_TS)){
                
                std::stringstream err_msg;
                err_msg << "Error found in TimeSeries " << Current_TS << ": 'From' is greater than 'Until' " << Interface_Out.Get_EIR__TimeSeriesAmountsManager__Time_Start(Current_TS) << " > " << Interface_Out.Get_EIR__TimeSeriesAmountsManager__Time_Stop(Current_TS);
                throw Worker_Exception(err_msg.str());
            }
            
            if(Interface_Out.Get_EIR__TimeSeriesAmountsManager__LowerLimit_Value(Current_TS) > Interface_Out.Get_EIR__TimeSeriesAmountsManager__UpperLimit_Value(Current_TS)){
            
                std::stringstream err_msg;
                err_msg << "Error found in TimeSeries " << Current_TS << ": 'Ignore values below' is greater than 'Ignore values above' "<< Interface_Out.Get_EIR__TimeSeriesAmountsManager__LowerLimit_Value(Current_TS) << ">" <<  Interface_Out.Get_EIR__TimeSeriesAmountsManager__UpperLimit_Value(Current_TS);
                throw Worker_Exception(err_msg.str());
            }
            
            if(Interface_Out.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance(Current_TS) < 0){
                
                std::stringstream err_msg;
                err_msg << "Error found in TimeSeries " << Current_TS << ": 'Report changes over time of' has a negative value " << Interface_Out.Get_EIR__TimeSeriesAmountsManager__AcurracyTolerance(Current_TS);
                throw Worker_Exception(err_msg.str());
            }
            
        }
    }
    
}
