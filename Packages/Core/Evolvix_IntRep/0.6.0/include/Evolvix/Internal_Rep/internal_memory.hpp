//
//  parsertypes.hpp
//  TimeSeries
//
//  Created by Iratxo on 7/18/14.
//  Copyright (c) 2014 LoeweLab. All rights reserved.
//

#ifndef Evolvix_internal_memory_hpp
#define Evolvix_internal_memory_hpp

#include <deque>
#include <list>
#include <memory>
#include <set>
#include <unordered_map>

typedef std::string Propensity;
typedef std::string DifferentialEquation;
typedef std::size_t SymbolID;
typedef std::string SymbolName;
typedef std::size_t TS_ID;
typedef std::string TS_Name;
typedef std::pair<std::string, int> LawData;



/*

// LLoewe 2016-10-12  Model core structure Prototype for new Actions etc. 
// ==> Be able to store the data here

        // Bundle all strings here to make it easier to redefine later as UTF8
        
        typedef std::string Name;            //  Abstract for use anywhere, try use BEST Names, making Name just 1 synonym of many...
        typedef std::size_t Local_ID;        //  = _LID  Local = Network = Model : Fast, only valid in a given Context (max: Network)
        typedef std::size_t Memory_ID;       //  = _MID  Fast, only valid in a given Memory (can be bigger than 1 Network, but is always defined by 1 EMM
        typedef std::string Global_ID;       //  = _GID  Uniquified PureHashLabel of sufficient strength to last as Stable BEST Name
        
        
        
        typedef double      Number;         //  RealNumberGeneric, for now use doubles on everything;  
        typedef double      Number;         //  
        typedef double      Number;         //  
        typedef double      Number;         //  
        typedef double      Number;         //  
        typedef double      Number;         //  
        
        Amount  =   NumberReal          default PositiveIncludingZero  (else Bal!)
        Count   =   NumberWhole Integer default PositiveIncludingZero  (else Bal!)
        
        
       
       Timing Philosophy (splits the Now into CurrentPast, CurrentNows, and CurrentFutu):          
                
                    State = the stable (or infinitesimally changing state) between steps 
                    (always go  from  Future "CurrentPast"--> Nows" Current Futu" or 
                                from Ancient  "Current Futu"--> Nows" CurrentPast"  )
                    vs  
                    Step = Now to Past 1st = no State change from Current Past   to the Past 1st (and in there its "CurrentFutu" from what was the past back then). 
                    Step = Now to Futu 1st = no State change from Current Futu   to the Futu 1st (and in there its "CurrentPast" from what may become the future ). 

                    == Define Times for Step changes (instant Action resutling in Change by events...) and   Valu = describing static state between Steps.

                    Talk about "Steps" only DO NOT Call Steps Actions, Tasks or so... as Steps can have any granularity....   ===> Call them just "Step"   , do not record times for a "State",
                    as that would be for a time intervall with begin+ end, whcih is given implicitly by the walking (with a precise definition) into past or future...
                    ==> Choose Words precisely to support the walking...

        
                    *** Time Excluded here (as beyond scope now):
                          -      Rel Time is different.... (Relative from WHEN if NOW is moving all the time...massive update need...)
                          -      Checkpointing + pause + continue (this is beyond the model, as we cannot hit "pause" and checkpoing real world either...)

        
        Time        =   Some Time measurement defined by the Time Type and the TimePrec ision
        TimeType    =   Defines the Initial  Start, Final End, and measure details of time, including precition
        TimePrec    =   A measure of precision for some Type of Time...
        
        DO NOT EXVLUDR Lazy updating... 
        
        
        
        Valu    y axis  Value of Interest Stored for that particular time  (Any Num type or composite even something complex... as needed... ) 
        Time    x axis  
        
                Initial                 The very first moment in Time that is Included in the  Time-line RealNumber (or otherwise)
                                        NOT Start, Start = command for starting, Initial is the time when Start happens 
                Final                   The very last moment in Time that is Included in the  Time-line RealNumber (or otherwise)
                                        NOT Stop, Stop = command for Stopping, Final is the time when Stop happens 
                                        
                                        
                Current Futu            Imminent (predicted)  Immediate Future    (when will there be the start of the next defined transaction point)
                Current                 To be short...   same as Current Nows
                Current Nows             Current NOW  states, could be more than one of inconsistent... 
                                        (state on the fly, may be inconsistent during transaction)
                Current Past            Immediate Past      (last defined transaction point)    
                
                    
           Time2Futu_Step_1st           Abs Time of the 1st change from Current Futu State that is different from NOW (MOST IMMINENT) 
                                        when moving into the Future.  (2Futu)
           Time2Futu_Step_2nd                        
           Time2Futu_Step_3rd                        
           Time2Futu_Step_4th ...                       
           Time2Futu_Step_9th           = LastElement                    
                
            Time2Futu_StartOfEra_1st         For more broadly defined aggregates of changes preducted for the Future. "Era" is model/time... specific
                Era_2nd
                Era_3rd            larger numbers = more distant future.
                Era_4th ...            
                Era_9th            Stop at 9th. The point is NOT the easy numbering, but 
                                            to avoid words acrobatics like immediate distant, very far...
                
           Time2Past_Step_1st           Abs Time of change to the 1st State that is different from NOW (MOST RECENT) when moving into the Past.
                _2nd                        
                _3rd              larger numbers = more distant past          
                _4th ...                       
                _9th                = LastElement                    

            Time2Past_EndOfEra_1st         For more broadly defined aggregates of states or changes observed in the Past. "Era" is model/time... specific
               Era_2nd
               Era_3rd
               Era_4th ...            
               Era_9th        = LastElement           
       
       
       
     
       
      ------------------------ update Lazy or Urgent------  -------------------------  --------------------------

 QQ   Lazy Updating:
            
            Philosophy:     Actions are never linked directly; they are always linked by Parts that link them.
                            ===>    The parts then become "Links" between Actions, or Causality Links in Enabling Actions, 
                                    or Channels for TODO-information from one action to another (or Messages...as in PIc)


        These terms may be generaly useful
        
        UpdLazy       UL   UpdateLazy        Shorter than Lazy Updating  (also tranlate to distributed computing...)
        UpdFast       UF   UpdateFast        As fast as possible, that doesnt make it Immediate or Now.... ... ==> UpdateFast may be better
      
      
      
      
    Action_UpdPureLazy          // For All  NonDistributed Simul, each of which stores the fields below (as needed)
    Action_UpdPureFast
    Action_UpdFastLazy    

            // Independent from updating part amounts (i.e don't affect all other actions...), also pre-compiling this list cuts the time to eliminate or update duplicate actions or follow links through parts.
            repeated    Action_LID  UpdPureLazy_Suggested_ForThis_AffectedAction_LID       // user has opinion : allows lazy
            repeated    Action_LID  UpdPureFast_Requested_ForThis_AffectedAction_LID       // simul MUST be fast
            repeated    Action_LID  UpdFastLazy_Allowable_ForThis_AffectedAction_LID       // no user opinion==> simul may try anything (keep counter + size of change tracking... then decide)

        Propensity_Partial_Parts_listX?
        Propensity_Total....
            
            repeated    Part_LID    (  AmountChange     ChangedPart_LID   AmountChange_ImpactFactorOn_ActionRate     )          Consumed_Required_Rate_Impact
            repeated    Part_LID    (  AmountChange     ChangedPart_LID   AmountChange_ImpactFactorOn_ActionRate     )          Produced_Product inhibition???
            repeated    Part_LID    (  AmountChange     ChangedPart_LID   AmountChange_ImpactFactorOn_ActionRate     )          Consumed_Counter
            repeated    Part_LID    (  AmountChange     ChangedPart_LID   AmountChange_ImpactFactorOn_ActionRate     )          ....?
      
                // AmountChange_ImpactFactorOn_ActionRate   to put real biochem back into the picture... 
                        #Count IF 0 => Change amount, but not Propensities  
                        Impact = 1  ==> 1:1 impact on Rates IF; 
                        If Impact = 2: Change 1 will have 2 of N / vol needed for Propensity...
                        
                        Although it is not clear if multiplying or pre-sorting is faster....
                        
       
       
    Part_UpdPureLazy        // this location list allows skipping the need to stor a bit on "Part_is_allowing_to_do_Lazy_Updating"
    Part_UpdPureFast
    Part_UpdFastLazy    
    
            repeated    Action_LID  UpdPureLazy_Suggested_ForThis_AffectedAction_LID       // This Action is not that sensitive to this part (not all parts are equal in post-pure-MAA Evolvix)
            repeated    Action_LID  UpdPureFast_Requested_ForThis_AffectedAction_LID       // simul MUST be fast
            repeated    Action_LID  UpdFastLazy_Allowable_ForThis_AffectedAction_LID       // no user opinion==> simul may try anything (keep counter + size of change tracking... then decide)
 
            Part_Value_Time2Past_Step_1st 
       
        At_Last_Propensity_Update_Amount
       
            Part_AmountNow
            Part_Value_At_Last_Propensity_Update_Amount
            Part_Value_At_Last_Propensity_Update_Time
            Part_ChangeSince_LastLazy_Update
            Part_LazyUpdating_Tolerance_Epsilon....
            Precalc Amount At last Prop update * P.tolerance....
            
       
       
       
       
       
    Model:
            Time_CurrentPast            
            Time_Final
            Time_CurrentFutu        = TimeToNextAction          ChosenTimeToNextAction
            Time_CurrentNows
       
       
  //  AAA TODO LATER...  Types of actions:   
                                
                                        Action = CTMC_Wait  only = usual Default
                                        
                                        Action_Binary (Bool...)
                                        Action_Probab (Probability networks...)
                                        Action_FinitState   
                                        Action_Renewal
                                        Action_Regular  Chron
                                        Action_  ... list all types + for all Modes of Computing... 
            
              
    
                                        Action_Local_UpdPureLazy    //   Simul is Distr ibuted ==> here updates are local only
                                        Action_Local_UpdPureFast
                                        Action_Local_UpdFastLazy      
    
                                        Action_Cache_UpdPureLazy    //  Simul is Distr => need to send via Cache to elsewhere (Flow control is done by some Bridge/MemoryManager...)    
                                        Action_Cache_UpdPureFast
                                        Action_Cache_UpdFastLazy      
    
    
    
                                            Action_Usual_UpdFastLazy 
                                            Action_UpdateUsual
                                            Action_UpdateMixed      // Trigger more than Lazy/Fast... ==> special cases
                                            Action_UpdateOther      // Complicated Non-standard cases???


   //   HH Lazy Updating
   Affected
    Consequential
    Impacted
    Influenced

    Part_UpdPureFast
            repeated    Action_LID  AffectedAction_LID          //not as important for Lazy updating....

    Part_UpdPureLazy  
            repeated    Action_LID  AffectedAction_LID          // Must be for Lazy updating....
       
                                                Not needed as Urge/Lazy are clear enough... Allow   Needs       
                                           repeated List_of_ ActionAffected_Requires_UpdateNow
                                           repeated ActionAffected_Requires_UpdateNow
       
       
            repeated    Action_LID  UpdPureLazy_Suggested Recommendquired_ForThis_AffectedAction_LID       
            repeated    Action_LID  UpdPureFast_Requested Required_ForThis_AffectedAction_LID       
            repeated    Action_LID  Required_UpdateLazy_of_AffectedAction_LID
       
      

              // Independent from updating part amounts (i.e don't affect all other actions...)
            repeated    Action_LID  Required_UpdateUrge_of_AffectedAction_LID       
            repeated    Action_LID  Required_UpdateLazy_of_AffectedAction_LID
       

                  Action_PureUpdLazy
                Action_PureUpdFast
                Action_UpdFastLazy
    
                Action_UpdateMixed      // Trigger more than Lazy/Fast... ==> special cases
                Action_UpdateOther      // Complicated Non-standard cases???

                Action_Only_UpdateUrge
                Action_Only_UpdateLazy
                Action_Only_UpdateUrge
                Action_Only_UpdateUrge
                                  UpdateUrge        The fact that I need to explain the following makes me wonder : Urgent = priority, as fast as possible, that doesnt make it Immediate or Now.... ... ==> UpdateFast may be better
     
       
       
       
 HH        TIME CHAIN REJECTS
                    State = between steps
                    vs  
                    Step = Now to Past 1st = no State change from Current Past
                    Step = Now to Futu 1st = no State change from Current Futu

                    == Define Times for Step changes (instant Action resutling in Change by events...) and   Valu = State between Steps.

                    DO NOT Call Steps Actions, Tasks or so... as Steps can have any granularity....   ===> Call them just "Step"   

                    
                StateFutu_1st           Abs Time of the 1st State that is different from NOW (MOST IMMINENT) when moving into the Future.
                StateFutu_2nd                        
                StateFutu_3rd                        
                StateFutu_4th ...                       
                StateFutu_9th           = LastElement                    
                
                StateFutuEra_1st         For more broadly defined aggregates of changes preducted for the Future. "Era" is model/time... specific
                StateFutuEra_2nd
                StateFutuEra_3rd            larger numbers = more distant future.
                StateFutuEra_4th ...            
                StateFutuEra_9th            Stop at 9th. The point is NOT the easy numbering, but 
                                            to avoid words acrobatics like immediate distant, very far...
                
                StatePast_1st           Abs Time of change to the 1st State that is different from NOW (MOST RECENT) when moving into the Past.
                StatePast_2nd                        
                StatePast_3rd              larger numbers = more distant past          
                StatePast_4th ...                       
                StatePast_9th           = LastElement                    

                StatePastEra_1st         For more broadly defined aggregates of states or changes observed in the Past. "Era" is model/time... specific
                StatePastEra_2nd
                StatePastEra_3rd
                StatePastEra_4th ...            
                StatePastEra_9th        = LastElement           
       
       
                Chain 
                    ==  (Avoid Ambiguity of First-Last (which is Ambiguous!!! ==> dont use: Last update before now? or Last Ever?)
                    
                    (State Stats Valu  Cont ent, or ... Numb er... are not better... except   State!!!=
                    
                      Valu    Value Stored for that particular time (Cont ent, or ... Numb er... are not better... except   State!!!=
                Future_1st            The first (predicted) Moment of (Transaction) event encountered, when moving from Now in the future
                Future_2nd
                Future_3rd
                Future_4th
                ...
                FutureEra_1st         For more broadly defined aggregates of events preducted for the Future. use "Era"  To be defined for each Time measure
                FutureEra_2nd
                FutureEra_3rd
                FutureEra_4th             

                Past_1st                 The first Moment of (Transaction) event encountered, when moving from Now backwards into the past 
                Past_2nd
                Past_3rd
                Past_4th
                ...
                Past_9th                 Add as many events as necessary  after 9th 
                
                PastEra_1st             For more broadly defined aggregates of events in the past.. use "Era"  To be defined for each Time measure
                PastEra_2nd
                PastEra_3rd
                PastEra_4th             
                
                
                Final           == Last 
                Stop            == Command
                    
                    Init ial       Start                
                    
                        Before    Previous Update       !!!Last Update ( as in Latest before NOW)
                        
                        Latest  1 or more changes, ... Recent changes   Recent updates... vs Last == very last...
                        
                        Now     Current Updated
                    
                        After       Next    Update  
                    
        
                    Final End    Stop   !!!Last (as in Ever)
        
        
        
                Reserve Next Prev for General order chain (without timing implication...)
                        Futu Past
                            Current Next            Immediate Future    (next defined transaction point)
                            Current Now             Current NOW         (state on the fly, may be inconsistent during transaction)
                            Current Prev       ious Immediate Past      (last defined transaction point)    
                  
                  REJECT AS TOO IRREGULAR   1st, 2nd, 3rd, 4th      == NUISANCE, but maybe good, because it demands precision and redundancy around zero!!!
                  
                    
                Past_1      st                 The first Moment of (Transaction) event encountered, when moving from Now backwards into the past 
                Past2nd
                Past3rd
                Past4th
                ...
                Past9th                 Add as many events as necessary  after 9th 
                
                PastEra_1st             For more broadly defined aggregates of events in the past.. use "Era"  To be defined for each Time measure
                PastEra_2nd
                PastEra_3rd
                PastEra_4th                               PastLat est         Confusing with Late...
                
                        Past    HistoricPast        Some time longer ago (define the type of past in the name of the variable and store description elsewhere)
                        Rece    RecentPast          Not so long ago, to compare trends... as with Past: define details; 
                                                    (Rece nt (vs Recess )tops Recn (Recording) or Rcnt Reaction

                Replace by 1st
                PastOld ory
                PastDis tnt             How should I know that Old or Distant is older?? and how recent is recent....
                PastRec ent
                PastNow             
                PastMom ent         Prev    PreviousMoment      Where a defined state of the world existed
                
                Now     Now      Moment    (may be in the middle of an action...)
                
                Next    NextMoment          Where a defined state of the world is expected to exist
                
                Futu    Future        
        Last    =   Before Updating
        
        Change Chng Chg  =  MUST always imply some ** Time ** (relative PAST = before Chg + NOW change = THEN after Chg) For Amounts and Counts:

        Used
        Need        =   A requirement to be met and against something else is being judged (calc a Difference  Chng 



        
        Bal     BalancedIncludingZero       Pos or Neg   (The final Balance after all additions and subtractions)
        Pos     PositiveIncludingZero       Guaranteed Positive Have Exists Gain ... (storage with or without sign is implementation detail...)
        Neg     NegativeIncludingZero       Guaranteed Negative Debt Demand Loss ... (but still stored WITH the right SIGN!!! else its a Pain!)
        Noz     ...NotIncludingZero   (which is otherwise included by default)
        
        
        



        Change Chg  Types   For Amounts and Counts:
        
        typedef double      ChangeGain;           //  Amount Change Gain       Non-Negative Real Number  (incl Zero + positives... )
        typedef double      ChangeGainNoZ;        //  NoZero  Amount Change Gain       Positive Real Number  (  positives...  without Zero )
        typedef double      ChangeLoss;           //  same for Loss as for gain
        typedef double      ChangeLossNoZ;        //  same for Loss as for gain




        SizePrecLimPos      Largest Positive non-overflow Number (all above looks like Positive Inf, but is really usually overflow)
        SizePrecLimNeg      Largest Negative non-overflow Number (all below looks like Neg Inf...)

        SizePrecLimTo0        pos       Tiny Tiniest        smallest distance from zero without underflow or denormal approaching from above
        SizePrecLimTo0Pos       = Usual: come from above
        SizePrecLimTo0Neg       = Other: come from below
        SizePrecLimTo1        pos       Thin Thinnest       smallest distance from one without underflow or denormal approaching from above
        SizePrecLimTo1Pos      = Usual: come from above -1 ==> positive
        SizePrecLimTo1Neg      = Other: come from below -1 ==> negative
        
        
        
        TBD define later:
        Lim     Limit       Composite data structure that provides some limit for some numbers with some precision around it...
        
                            (unclear: on Num precision, on Legal Value range, on MathLimit approach, or Limiting for something else...
                                that is being approached from somewhere in some way    (not Limited Numbers ,which is all numbers...)
                                ====> Maybe outfarom Precision quesitons of numerical Accuracy    
                                ====> Size  (Acc cess Acc uracy vs Perm ission anent Prec ision )        
        
        
        HH -------- Number summary above, dev below:---------------- Move to EDDD on Numbers...
        
        
        no need for Upp Lower   if Pos Neg is there...
        SizePrecLimUpp        pos
        SizePrecLimLow        neg

        
        // Numbers in General (which will all get their own adaptable classes later...see BOOST number systems etc discussions in EDDs)
        typedef double      Number;          //  Generic type for any single real Number will get its own class later, ultimately configurable by user...
        typedef double      NumberReal;      //  RealNumber will get its own class later, ultimately configurable by user...
        typedef double      NumberWhole;     //  Integer (- to + Inf, incl zero) will get its own class later, ultimately configurable by user...
        
        
        // That is a trip into composite numbers... complex, delayed eval, matrixes, Octonions, ... etc... Not sure its needed NOW.
         //  typedef std::pair<double, double>     NumberRatio;     //  Will get its own class later, ultimately configurable by user...

        
        typedef double CountAny;            //  CountBal anceCountAny       almost beats NumberWhole         Non-Negative Whole Number (incl Zero + positives...)  
        typedef std::size_t Count;          //  CountPlus   CountPos itive (vs Position== CountLoc = location INDX)  
        typedef std::size_t Count;          //  CountMinu   Pos       Non-Negative Whole Number (incl Zero + positives...)  
        typedef long        Fails;          //  CountNeg       ??Fails Gone Departed Losses Lost Missing ... Discrete Debt  need better name for 
                             (Fail is too much interpretation...)               //  Non-Positive Whole Number (incl Zero + negatives...)  
        
        typedef double      Amount;         //  Non-Negative Real Number  (incl Zero + positives...) will get its own class later
        typedef double      Balance;        //  Like Amount, but can become Negative too, no committment to positive will get its own class later
       
        typedef double      Gain;           //  Amount Change Gain       Non-Negative Real Number  (incl Zero + positives...)
        typedef double      Loss;           //  
        typedef double      Used;           //   
        typedef double      Need;           //   
        
        
        
        typedef std::size_t Debt;            //  Non-Positive Whole Number (incl Zero + positives...) will get its own class later




        typedef double      Have=????;          //  Non-Negative Real Number  (incl Zero + positives...) will get its own class later


        typedef double      Gained;          //  Non-Negative Real Number  (incl Zero + positives...) will get its own class later
        typedef std::size_t Debt;            //  Non-Positive Whole Number (incl Zero + positives...) will get its own class later








        typedef std::string Symbol_Name;     //  Abstract Label=Name+Prefix stored in Network Construct
        typedef std::size_t Symbol_LID;      //  Network Local Immutable Identity Number Label stored in Construct  
        
        typedef std::string State;           //  Abstract, like a simple form of memory to be substitute by more complex implementations later...
        typedef std::string Set_Name;        //  Generic Organizing ... (SubSets are Elements + Contexts)
                                             //  . @ or   .@ for self Prefix  depends on context of use 
                                            
        typedef std::string Element_Name;    //  .Prefix  Generic Organizing ...
        typedef std::string Context_Name;    //  @Prefix  Everything has a Context, here its a Model...

        typedef std::string Item_Name;       //  .Prefix  Simple label that may hide a complex Structure
        typedef std::string Type_Name;       //  :Prefix  Simple label that may hide a complex Hierarchy
        typedef std::string Role_Name;       // ..Prefix  Simple label that may hide a complex Hierarchy
        
        typedef std::string Trait_Name;      // ??Prefix  Testable & computable Feature Item making it belong to a Type
        typedef std::string Attribute_Name;  //  ?Prefix  Inherent searchable Feature that must be stored




        typedef std::string Quest_Name;      //  @Prefix  Quest Integrates Models Queries Tasks ...         Lazy Functional MO?
        typedef std::string Model_Name;      //  @Prefix  Model Integrates Parts and Actions ...            Declarative Network MO?
        typedef std::string Query_Name;      //  @Prefix  Query Integrates TimeSeries and other queries ... Declarative Search Logic MO?
        typedef std::string Task_Name ;      //  @Prefix  Tasks combine Model, ... ModelVariant, Query, Worker, into something to be done; Imperative MO

        typedef std::string Settings_Name;          //  %Prefix    Most User Accessible Configuration (Top Level), always includes basic number type choice.
        typedef std::string Configuration_Name;     // %%Prefix    Medium Advanced Settings with more Details 
        typedef std::string Machine_Name;           //%%%Prefix    VM or Memory or Worker or Display specific details
        typedef std::string Memory_Name;            //%%%Prefix    Local Storage Infrastructure Name that stores all this in EHF
        typedef std::string Memory_Name;            //%%%Prefix    Local Storage Infrastructure Name that stores all this in EHF
        

        typedef std::string PartiAsh_ChangeEq;
        typedef std::size_t Part_ID;
        typedef std::string PartType_Name;
        typedef std::size_t PartType_ID;
        typedef std::string PartType_Name;




        typedef std::string ActiPop_WaitTimeCombo_Propensity;
        typedef std::string ActiAsh_ChangeEq;

        typedef std::size_t ActionType_ID;




        typedef std::size_t TS_ID;
        typedef std::string TS_Name;
        typedef std::pair<std::string, int> LawData;


PartName

struct Part {                         // LL name;    Itatxo Name is Symbol 
    Part(){}
    
    Part(PartName name):
    
    name(name),
    calculated(true),
    value(0){}                          // Itatxo Name for "Amount" (is double)
                
    SymbolName  name;
    bool        calculated;
    double      value;
};

typedef std::shared_ptr<Symbol> Symbol_ptr;

*/








struct Symbol {                         // Itatxo Name for "Part"   (see Part Below....)
    Symbol(){}
    
    Symbol(SymbolName name):
    name(name),
    calculated(true),
    value(0){}                          // Itatxo Name for "Amount" (is double)
                
    SymbolName  name;
    bool        calculated;
    double      value;
};

typedef std::shared_ptr<Symbol> Symbol_ptr;

struct SymbolComparator {               // For sorting names (nothing else)

    bool operator() (const Symbol_ptr& lhs, const Symbol_ptr& rhs) const {
        return lhs->name < rhs->name;
    }
};

struct SymbolContainer {
    
    void insert(Symbol_ptr symbol){
        auto ret = symbols_by_name.insert(symbol);
        if(ret.second) symbols.push_back(*ret.first);
    }
    Symbol_ptr operator[](SymbolName name){ return at(name);}
    Symbol_ptr operator[](size_t index){ return symbols[index];}
    
    Symbol_ptr at(SymbolName name){
        auto symbol = std::make_shared<Symbol>(name);
        auto ret = symbols_by_name.insert(symbol);
        if(ret.second) symbols.push_back(*ret.first);
        
        return *ret.first;
    }
    
    bool   empty(){ return symbols.empty();}
    size_t size(){ return symbols.size();}
    
    std::vector<Symbol_ptr>::iterator begin(){ return symbols.begin();}
    std::vector<Symbol_ptr>::iterator end()  { return symbols.end();}
    
private:
    std::set<Symbol_ptr, SymbolComparator> symbols_by_name;
    std::vector<Symbol_ptr> symbols;
};

typedef std::shared_ptr<SymbolContainer> SymbolContainer_ptr;

struct Operation {
    
    struct Argument {
        Argument(Symbol_ptr symbol):
        symbols({symbol}){}
        
        Argument(double double_value):
        double_values({double_value}){}
        
        Argument(uint64_t integer_value){ uinteger_values.push_back(integer_value);}
        
        Argument(std::string name_value):
        name_values({name_value}){}
        
        Argument(std::vector<double> double_values):
        double_values(double_values){}
        
        Argument(std::vector<uint64_t> integer_values):
        uinteger_values(integer_values){}
        
        Argument(std::vector<std::string> name_values):
        name_values(name_values){}
        
        Argument(std::vector<Symbol_ptr> symbols):
        symbols(symbols){}
        
        
        bool        getBool()   { return uinteger_values[0];}
        std::string getString() { return name_values[0];}
        Symbol_ptr  getSymbol() { return symbols[0];}
        double      getDouble() { return double_values[0];}
        uint64_t    getUint()   { return uinteger_values[0];}
        
        std::vector<std::string> getStringList() { return name_values;}
        std::vector<Symbol_ptr>  getSymbolList() { return symbols;}
        std::vector<double>      getDoubleList() { return double_values;}
        std::vector<uint64_t>    getUintList()   { return uinteger_values;}
        
    private:
        std::vector<Symbol_ptr> symbols;
        std::vector<std::string> name_values;
        std::vector<double> double_values;
        std::vector<uint64_t> uinteger_values;
    };
    
    Operation(std::string name):
    name(name){}
    std::deque<Argument>::iterator begin() { return argument_list.begin();}
    std::deque<Argument>::iterator end() { return argument_list.end();}
    
    void clear(){ argument_list.clear();}
    size_t size(){ return argument_list.size();}
    
    Argument& operator[](size_t index){ return argument_list[index];}
    
    template<typename Type>
    void addArgument(Type value){
        argument_list.emplace_back(value);
    }
    
    void addSymbol(Symbol_ptr symbol){
        argument_list.emplace_back(symbol);
        mentioned_symbols.push_back(symbol);
    }
    
    void addSymbol(std::set<Symbol_ptr> symbols){
        std::vector<Symbol_ptr> vec_symbols;
        vec_symbols.insert(vec_symbols.end(), symbols.begin(), symbols.end());
        
        argument_list.emplace_back(vec_symbols);
        mentioned_symbols.insert(mentioned_symbols.end(), symbols.begin(), symbols.end());
    }
    std::string name;
    
    std::vector<Symbol_ptr> getMentioned(){ return mentioned_symbols;}
private:
    std::deque<Argument> argument_list;
    std::vector<Symbol_ptr> mentioned_symbols;
    
};

struct TimeSeriesQuery {
    TimeSeriesQuery():
    ts_id(0),
    ts_name(""){}
    
    TS_ID ts_id;
    TS_Name ts_name;
    std::string process_type;
    
    void addToReport(Symbol_ptr report){ reported_symbols.push_back(report);}
    
    void addToMentioned(std::vector<Symbol_ptr> mentions){
        for(auto& mention : mentions){
            if(std::find(reported_symbols.begin(), reported_symbols.end(), mention) == reported_symbols.end()){
                mentioned_symbols.push_back(mention);
            }
        }
    }
    
    void addOperation(Operation operation){ operations.push_back(operation);}
    
    std::vector<Symbol_ptr>& getReportedIDs(){ return reported_symbols;}
    std::vector<Operation>& getOperations(){ return operations;}
    
    std::vector<Symbol_ptr>  getModelInputs(){
        std::vector<Symbol_ptr> model_inputs;
        for(auto& reported : reported_symbols){
            if(!reported->calculated) model_inputs.push_back(reported);
        }
        for(auto mentioned : mentioned_symbols){
            if(!mentioned->calculated) model_inputs.push_back(mentioned);
        }
        return model_inputs;
    }
    
private:
    std::vector<Symbol_ptr> reported_symbols;
    std::vector<Symbol_ptr> mentioned_symbols;
    std::vector<Operation> operations;
};

typedef std::shared_ptr<TimeSeriesQuery> TimeSeriesQuery_ptr;

 
 

// LL Action New draft: Action_UpdPureFast__MMv3r0p0_LL      // Use this very specific signature in Everything that gets touched by this, so it is easy to copy and search-replace-adapt

    struct Quantity {
        Quantity(): quantity(0.0){}
        void operator +=(double quantity){ this->quantity += quantity;}
        double quantity;                           /// maybe this should be double as well!
    };

    struct Action_UpdPureFast__MMv3r0p0_LL {             
                /// MUST RENAME AND ADD Sections to Action (lhs vs rhs with middle missing..., etc)
                /// DO NOT DELETE ANYTHING OLD (at best mark it for later deletion...)
                        std::unordered_map<Symbol_ptr, Quantity>    Part_OnlyConsumed       ;   // lhs_parts;
                        std::unordered_map<Symbol_ptr, Quantity>    Part_OnlyProduced       ;   // rhs_parts;

                        std::unordered_map<Symbol_ptr, Quantity>    Part_OnlyRequired       ;   // ... but not consumed   stimulates (essential)
                        std::unordered_map<Symbol_ptr, Quantity>    Part_OnlyModulates          ;   //  
                        std::unordered_map<Symbol_ptr, Quantity>    Part_OnlyInhibits_WithoutConsumption          ;   //  
                        std::unordered_map<Symbol_ptr, Quantity>    Part_OnlyInhibits_WithConsumption          ;   //  

             //            std::unordered_map<Symbol_ptr, Quantity>    Part_Inhibits      ;   // rhs_parts;

                        std::unordered_map<Symbol_ptr, Quantity>    RateAs_Rates            ;   //  no conversion needed
                        std::unordered_map<Symbol_ptr, Quantity>    RateAs_LifeTime         ;   //  need to convert to 1/Lifetime to get rate
                        std::unordered_map<Symbol_ptr, Quantity>    RateAs_HalfLife         ;   // in addition adjust from 2fold to nat logarithm...
                        std::unordered_map<Symbol_ptr, Quantity>    RateAs_Doubling         ;   //  in addition adjust from 2fold to nat logarithm...
                        

                        SymbolName  name;
                        bool        reversible;     // not really for now.
                        std::string rate_expression;
    
       // LL on Action_Sections etc:

                        std::unordered_map<Symbol_ptr, Quantity>    Part_ConsuRequire       ;   // mix of consumed, and required, may need a 2nd part   // maybe do by splitting these roles...
    
    
    
    
    
    
    
    
    };


//  LL switch here between which type of action to use: older one or newer one:
    typedef std::shared_ptr<Action_UpdPureFast__MMv3r0p0_LL> Action_ptr;


/*
                                                                            // Iratxo Actions:
                                                                                        struct Quantity {
                                                                                            Quantity(): quantity(0){}
                                                                                            void operator +=(int quantity){ this->quantity += quantity;}
                                                                                            int quantity;                           /// maybe this should be double as well!
                                                                                        };

                                                                                        struct Action {             
                                                                                                    /// MUST RENAME AND ADD Sections to Action (lhs vs rhs with middle missing..., etc)
                                                                                                    /// DO NOT DELETE ANYTHING OLD (at best mark it for later deletion...)
                                                                                                            std::unordered_map<Symbol_ptr, Quantity> lhs_parts;
                                                                                                            std::unordered_map<Symbol_ptr, Quantity> rhs_parts;

                                                                                                            SymbolName  name;
                                                                                                            bool        reversible;
                                                                                                            std::string rate_expression;

                                                                                        };


                                                                            //    typedef std::shared_ptr<Action> Action_ptr;
*/



struct Model {
    SymbolName name;
    
    SymbolContainer getParts(){
        SymbolContainer model_parts;
        for(auto& symbol : actions_by_part){
            model_parts.insert(symbol.first);
        }
        return model_parts;
    }
    
    std::set<Action_ptr>& getActions(){ return actions;}
    
    std::set<Action_ptr>& getActionsOfPart(Symbol_ptr symbol){
        return actions_by_part[symbol];
    }
    
    SymbolContainer& getPartsOfAction(Action_ptr action){
        return parts_by_action[action];
    }
    
    void addPart(Symbol_ptr part){ actions_by_part[part];}
    
    void addAction(Action_ptr action){ actions.insert(action);}
    
    void linkPartAction(Symbol_ptr part, Action_ptr action){
        actions_by_part[part].insert(action);
        parts_by_action[action].insert(part);
    }

    std::set<Action_ptr> actions;
    std::unordered_map<Symbol_ptr, std::set<Action_ptr>> actions_by_part;
    std::unordered_map<Action_ptr, SymbolContainer> parts_by_action;
};

typedef std::shared_ptr<Model> Model_ptr;

struct Simulator {
    SymbolName name;
    
    double stop_time;
    double start_time;
    std::deque<std::string> options;
};

typedef std::shared_ptr<Simulator> Simulator_ptr;

struct Task {
    SymbolName name;
    
    Simulator_ptr simulator;
    Model_ptr model;
    std::list<TimeSeriesQuery_ptr> queries;
};

typedef std::shared_ptr<Task> Task_ptr;

#endif