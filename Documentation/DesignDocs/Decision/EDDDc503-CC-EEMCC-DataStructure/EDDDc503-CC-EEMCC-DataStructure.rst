
// Copied from Evolvix Design .. SetProcessor 
// LL 2014-07-06 builds on Message_Types_CTID_+TypeProcessor-Design_2014-07-04.txt
// + Adjusted by LL 2014-09-04, integrating earlier changes of Iratxo as well.

// The areas of construction are lines are marked with the following comment: (date adjusted)
// 2014-09-07 LL: please leave the following in place for later. Design under construction.    


// for now put this in the QuestFile. Later we will find how and where to store this...




 // TODO: Fix running numbers: 
                 
// TODO forgot 3bit: need to adjust....            
                





////////////////////////////////////////////////////////////////////////////////

message ExpressionList_Message {

                            repeated 
                            Expression_Message                 
    Expression              = 1 ; 
                            // Each Expression in this can stand on its own
                            // (but may have context that the compiler needs to check).
        


                            optional 
                            Evolvix_Expression_Message_CallingConvention_ID       
    CallingConvention       = 2 [default = EEMCC_Undefined ] ;        
                            // All other info such as Names, etc. is encoded as Fragments according to
                            // the Evolvix Calling Convention that is defined here...
                            // ==> no       repeated string    Name    = 5 ;
                            // BEST Names for this expression
                            // explicit or implicit identification info


        CallingConventionDefault        // allows other CC in Expression, but if non is given otherwise, then the default is used...
        CallingConventionRequirement    // any other CC for an Expression is a Compiler error.
        
        
        
    
    // 2014-09-07 LL: please leave the following in place for later. Design under construction.    
                    
                                        optional 
                                        Global_ID                          
                SourceFile              = 2 ; 
                                        // Each Expression can have its own Source attached, but to avoid
                                        // repetition, a Default can be set for Sources for the whole List,
                                        // which then can remain empty (unless different).
                    
                                        optional 
                                        Global_ID                          
                EvolvixMachineSource    = 3 ; 
                
                                        optional 
                                        Global_ID                          
                EvolvixMachineTarget    = 4 ; 
                                        // Who put this list together and who is to interpret it?
                                        // Follow clear conventions (to be defined in Design Docs) to avoid chaos.
                
                                        optional 
                                        Expression_Execution_Stage_ID          
                ExecutionStage          = 5 ;   
                                        // Document compiler progress.... To be fully defined in EDDD
            
                    
}                           // ExpressionList_Message

                 
                // 2014-09-07 LL: please leave the following in place for later. Design under construction. 
                   
                message enum Expression_Execution_Stage_ID {
                                                        Undefined   = 0   ; 
                                                        Parsing     = 100 ;
                                                        Compiling   = 200 ;
                                                        Running     = 300 ;
                                                        // .... to be spelled out ...
                                            }

////////////////////////////////////////////////////////////////////////////////

message Expression_Message {

                            repeated 
                            ExpressionFragment_Message         
    Fragment                = 1 ; 


                            optional 
                            Evolvix_Expression_Message_CallingConvention_ID       
    CallingConvention       = 2 [default = EEMCC_Undefined ] ;        
                            // All other info such as Names, etc. is encoded as Fragments according to
                            // the Evolvix Calling Convention that is defined here...
                            // ==> no       repeated string    Name    = 5 ;
                            // BEST Names for this expression
                            // explicit or implicit identification info


    // 2014-09-07 LL: please leave the following in place for later. Design under construction.    

                                            optional 
                                            Global_ID                          
                    Source                  = 3 ; 
                                            // Usually a Source Code File_ID  
                                            // Assumption: 1 single basic Expression is not spread across 
                                            // multiple files (although a sequence of Expression might be).
                                            // Any Global_ID Link can serve as Expression Source, as long as it can 
                                            // interpet the Line and LinePosition that produced the Expression.
                        
                                            optional 
                                            Memory_ID                          
                    EvolvixFunctionCall     = 4 ;        
                                            // If there is a Function that can be called, to evaluate this Expression,
                                            // it should be stored here ( to save another lookup by the VM dicionary )
                                            //
                                            // TODO: Decide: if this is an Evolvix Binary FunctionCall, or what else. There will be several...
                    
                    

}                           // Expression_Message


// Iratxo, you have to set this ID to conform to the Specs: 

message enum Evolvix_Expression_Message_CallingConvention_ID { // = EEMCC
    EEMCC_Invalid_CallingConvention         = 0   ; // Whole message is invalid, no need to look further.
    EEMCC_Unknown_CallingConvention         = 1   ; // Message is valid, but calling convention is Unknown. Or MessageListTry figure it out.
    EEMCC_Processor_TimeSeriesObserver      = 2   ; // Work of Iratxo
    EEMCC_Processor_ZeroMQ_Transaction      = 3   ; // Work of Kurt and Tanner
    EEMCC_Processor_SetProcessor            = 4   ; // Work of Laurence
    EEMCC_Worker_Parser_EvolvixAntlr3       = 5   ; 
                
                
              // 2014-09-07 LL: please leave the following in place for later. Design under construction.    
    
                    EEMCC_Coordinator           = 20   ; 
                    EEMCC_Compiler              = 30   ; 
                    EEMCC_VirtualMachine        = 40   ; 
                    EEMCC_Worker_General        = 50   ; 
                    
                 
}

////////////////////////////////////////////////////////////////////////////////

message ExpressionFragment_Message {

                            repeated   
                            string              
     Text                   = 1  [default = ""] ; 
                    
                            repeated   
                            bytes               
     Bytes                  = 2  [default = ""] ;   

                            repeated   
                            varint              
     Uint64                 = 3  [default = 0] ;  
                 
                            repeated   
                            svarint             
     Sint64                 = 4  [default = 0] ;   
      
                            repeated   
                            double              
     Float64                = 5  [default = 0] ;
    
                            optional   
                            ExpressionFragment_ContentType_ID    
     ContentType            = 1    [default = Undefined];
     
     
}                           // ExpressionFragment_Message


////////////////////////////////////////////////////////////////////////////////

message Global_ID {



              // 2014-09-07 LL: please leave the following in place for later. Design under construction.    
    
                    
                        /// please do not use this yet.  need to review and merge with Confluence bit...
                    
                    
                                                optional   
                                                string          
                         Type                   = 1 ;  // of the construct the ID points to.
                                                optional   
                                                string          
                         Name                   = 2 ;  // of the construct the ID points to.
                                                optional   
                                                string          
                         SemanticVersion        = 3 [default = "Local"] ; // TODO define EDDD  
                                                optional   
                                                string          
                         Context                = 4 [default = "Local"] ; //  
                                                optional   
                                                string          
                         Owner                  = 5 ;  // eg. some human...
                                                optional   
                                                string          
                         TimeZone               = 6 [default = "Local"] ; // TODO define EDDD on TimingType Details....
                                                optional   
                                                string          
                         TimeStamp              = 7 ;  // usually date of creation
                                                optional   
                                                enum            
                         HashFunction           = 8  ; // TODO define EDDD on enum types of methods....
                                                optional   
                                                bytes           
                         HashKey                = 9  ; // TODO define EDDD on methods....
                                                optional   
                                                enum            
                         PreferredEncoding      = 10 [default = "Base32"] ; // TODO define enum in EDDD  


};                          // there will be more to say about this.




message Memory_ID {


   // 2014-09-07 LL: please leave the following in place for later. Design under construction.    

                                optional   
                                uint64          
    CompactContentIdentifier    = 1 ;  
                                // CCID max 64 (-2 or so bit)  
        
                                optional   
                                uint32          
    CompactTypeIdentifier       = 2 ;  
                                // CTID max 32 bit (HDF5 limit) split between 
                                // HDF5 CompoundTypes and Protobuf Messages.
        
                                optional   
                                uint32          
    CompactMethodIdentifier     = 3 ;  
                                // CMID max 32 bit (to fit in 64 bit word with CTID);  
                                // Unlikely that a type needs more methods.
     
};                              // there will be more to say about this.




message ExpressionFragment_ContentType_ID { 

                InvalidFragment      = 0 ;  // Undefined
                UnknownFragment      = 1 ;  // AnyType
                





TODO add ration al numbers.. 


                Bool            = 2 ;        
                TriState        = 3 ;
                FourState       = 4 ;
                FiveState       = 5 ;
                Uint3           = 6 ; 
                Sint3           = 7 ; 
                Uint4           = 8 ; 
                Sint4           = 9 ; 
                Uint5           = 10 ; 
                Sint5           = 11 ; 
                Uint6           = 12 ; 
                Sint6           = 13 ; 
                Uint7           = 14 ; 
                Sint7           = 15 ; 
                Uint8           = 16 ; 
                Sint8           = 17 ; 
                Uint9           = 18 ; 
                Sint9           = 19 ; 
                Uint10          = 20 ; 
                Sint10          = 21 ; 
                Uint11          = 22 ; 
                Sint11          = 23 ; 
                Uint12          = 24 ; 
                Sint12          = 25 ; 

                Uint14          = 26 ; 
                Sint14          = 27 ; 
                Uint16          = 28 ; 
                Sint16          = 29 ; 
                
                Uint20          = 30 ; 
                Sint20          = 31 ; 
                Uint24          = 32 ; 
                Sint24          = 33 ; 
                Uint28          = 34 ; 
                Sint28          = 35 ; 
                Uint32          = 36 ; 
                Sint32          = 37 ; 

                Uint40          = 38 ; 
                Sint40          = 39 ; 

                Uint48          = 40 ; 
                Sint48          = 41 ; 

                Uint56          = 42 ; 
                Sint56          = 43 ; 

                Uint64          = 44 ; 
                Sint64          = 45 ; 

                Uint72          = 46 ; 
                Sint72          = 47 ; 

                Uint80          = 48 ; 
                Sint80          = 49 ; 

                Uint88          = 50 ; 
                Sint88          = 51 ; 

                Uint96          = 52 ; 
                Sint96          = 53 ; 

                Uint104         = 54 ; 
                Sint104         = 55 ; 

                Uint112         = 56 ; 
                Sint112         = 57 ; 

                Uint120         = 58 ; 
                Sint120         = 59 ; 

                Uint128         = 61 ; 
                Sint128         = 62; 
                
     // 16 to 32 bit           
                Uint144         = 63 ; 
                Sint144         = 64; 
                Uint160         = 65 ; 
                Sint160         = 66; 
                Uint192         = 67 ; 
                Sint192         = 62; 
                Uint224         = 69 ; 
                Sint224         = 70; 
                Uint256         = 71 ; 
                Sint256         = 72; 
                
    //  64 bit
                Uint320         = 73 ; 
                Sint320         = 74 ; 
                Uint384         = 75 ; 
                Sint384         = 76 ; 
                Uint448         = 77 ; 
                Sint448         = 78 ; 
                Uint512         = 79 ; 
                Sint512         = 80 ; 

                Uint576         = 81 ; 
                Sint576         = 82 ; 
                Uint640         = 83 ; 
                Sint640         = 84 ; 
                Uint704         = 85 ; 
                Sint704         = 86 ; 
                Uint768         = 87 ; 
                Sint768         = 88 ; 
                Uint832         = 89 ; 
                Sint832         = 90 ; 
                Uint896         = 91 ; 
                Sint896         = 92 ; 
                Uint960         = 93 ; 
                Sint960         = 94 ; 
                Uint1024        = 95 ; 
                Sint1024        = 96 ; 


        // Numbers beyond that should use the Bytes type and some conversion....

        // ContentTypeIDs from there to 100 are reserved.
        // Next are Pairs, Triples, Quads and Lists:
        // Spell numbers out as needed in the frame defined here:
        
                Bool_Pair           = 102 ;  // todo spell out series as above
                Sint1024_Pair       = 196 ;
                
                Bool_Triple         = 202 ;  // todo spell out series as above
                Sint1024_Triple     = 296 ;
                
                Bool_Quad           = 302 ;  // todo spell out series as above
                Sint1024_Quad       = 396 ;
                
                Bool_List           = 402 ;  // todo spell out series as above
                Sint1024_List       = 496 ;
                
                


                Float16        = 511 ;
                Float32        = 512 ;
                Float64        = 513 ;
                Float80        = 514 ;
                Float128       = 515 ;
                Float256       = 516 ;
                Float384       = 517 ;
                Float512       = 518 ;
                Float768       = 519 ;
                Float1024      = 520 ;
                
                Float16_Pair        = 521 ;
                Float32_Pair        = 522 ;
                Float64_Pair        = 523 ;
                Float80_Pair        = 524 ;
                Float128_Pair       = 525 ;
                Float256_Pair       = 526 ;
                Float384_Pair       = 527 ;
                Float522_Pair       = 528 ;
                Float768_Pair       = 529 ;
                Float1024_Pair      = 530 ;

                Float16_Triple        = 531 ;
                Float32_Triple        = 532 ;
                Float64_Triple        = 533 ;
                Float80_Triple        = 534 ;
                Float128_Triple       = 535 ;
                Float256_Triple       = 536 ;
                Float384_Triple       = 537 ;
                Float532_Triple       = 538 ;
                Float768_Triple       = 539 ;
                Float1024_Triple      = 540 ;
                
                Float16_Quad         = 541 ;
                Float32_Quad         = 542 ;
                Float64_Quad         = 543 ;
                Float80_Quad         = 544 ;
                Float128_Quad        = 545 ;
                Float256_Quad        = 546 ;
                Float384_Quad        = 547 ;
                Float542_Quad        = 548 ;
                Float768_Quad        = 549 ;
                Float1024_Quad       = 550 ;
                
                Float16_List        = 551 ;
                Float32_List        = 552 ;
                Float64_List        = 553 ;
                Float80_List        = 554 ;
                Float128_List       = 555 ;
                Float256_List       = 556 ;
                Float384_List       = 557 ;
                Float552_List       = 558 ;
                Float768_List       = 559 ;
                Float1024_List      = 560 ;
                
                
                
                                
                
                ByteSequence   = 601 ;
                Text           = 602 ;        // By default UTF-8
                Text_UTF8      = 602 ;        // Maps to same ID as Text
                Text_7bit      = 603 ; 
                Text_6bit      = 604 ;
                Text_5bit      = 605 ;
                Text_4bit      = 606 ; 
                Text_2bit      = 607 ;
                Text_1bit      = 608 ;
                
                ByteSequence_Pair   = 611 ;
                Text_Pair           = 612 ;        // By default UTF-8
                Text_UTF8_Pair      = 612 ;        // Maps to same ID as Text
                Text_7bit_Pair      = 613 ; 
                Text_6bit_Pair      = 614 ;
                Text_5bit_Pair      = 615 ;
                Text_4bit_Pair      = 616 ; 
                Text_2bit_Pair      = 617 ;
                Text_1bit_Pair      = 618 ;
                
                ByteSequence_Triple    = 621 ;
                Text_Triple            = 622 ;        // By default UTF-8
                Text_UTF8_Triple       = 622 ;        // Maps to same ID as Text
                Text_7bit_Triple       = 623 ; 
                Text_6bit_Triple       = 624 ;
                Text_5bit_Triple       = 625 ;
                Text_4bit_Triple       = 626 ; 
                Text_2bit_Triple       = 627 ;
                Text_1bit_Triple       = 628 ;
                
                ByteSequence_Quad   = 631 ;
                Text_Quad           = 632 ;        // By default UTF-8
                Text_UTF8_Quad      = 632 ;        // Maps to same ID as Text
                Text_7bit_Quad      = 633 ; 
                Text_6bit_Quad      = 634 ;
                Text_5bit_Quad      = 635 ;
                Text_4bit_Quad      = 636 ; 
                Text_2bit_Quad      = 637 ;
                Text_1bit_Quad      = 638 ;
                
                ByteSequence_List   = 641 ;
                Text_List           = 642 ;        // By default UTF-8
                Text_UTF8_List      = 642 ;        // Maps to same ID as Text
                Text_7bit_List      = 643 ; 
                Text_6bit_List      = 644 ;
                Text_5bit_List      = 645 ;
                Text_4bit_List      = 646 ; 
                Text_3bit_List      = 647 ;
                
                
// TODO forgot 3bit: need to adjust....            
                
                
                Text_2bit_List      = 648 ;
                Text_1bit_List      = 649 ;
                
                
                
                


                Text_PunctuationSequence                = 700;  // Includes quotes to text
                Text_Characters_Upper_AtoZ_ASCII        = 701;  // ASCII only
                Text_Characters_Lower_atoz_ASCII        = 701;  // ASCII only
                Text_Digit_ASCII                        = 702;  // ASCII only

 // TODO: Fix running numbers: 
                 

                
                Text_Identifier             = 701;
                
                Text_Number                 = 702;          // incl float; any conversion; but only 1 single number...
                Text_UserIndex              = 702;
                
                
                Text_SemanticVersion        = 702;          // Allow Version algebra


                Text_URL                    = 702;
                Text_URI                    = 702;
                
                
                
                
                
                TimeStamp_Text              = 702;          // Text
                TimeStamp_NTPv4_128bit      = 702;          // raw...
                
                Link_Global_ID_Text         = 701;          // For mapping textual representations in source code...
                Link_QuestWide_ID_Text      = 701;
                Link_Memory_ID_Text         = 701;
                Link_Symbol_ID_Text         = 701;
                Link_Local_ID_Text          = 701;
                
                Link_Global_ID         = 701;               // binary most efficient link storage...
                Link_QuestWide_ID      = 701;
                Link_Memory_ID         = 701;
                Link_Symbol_ID         = 701;
                Link_Local_ID          = 701;
                
                

                
                
 /// to be added later                      Expression_Fragment_Permission_Enumeration         Permission; 
 /// is spelled out above                   Expression_Fragment_ContentType_Enumeration        ContentType; 
 /// replaced by explicit IDs above         Expression_Fragment_LinkType_Enumeration           LinkType; 
 /// replaced by Punctuation Sequence       Expression_Fragment_Punctuation_Enumeration        Punctuation; 
        
        }
                         


