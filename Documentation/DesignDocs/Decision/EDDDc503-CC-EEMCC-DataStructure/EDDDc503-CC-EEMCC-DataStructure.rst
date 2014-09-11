
// Copied from Evolvix Design .. SetProcessor 
// LL 2014-07-06 builds on Message_Types_CTID_+TypeProcessor-Design_2014-07-04.txt
// + Adjusted by LL 2014-09-04, integrating earlier changes of Iratxo as well.

// The areas of construction are lines are marked with the following comment: (date adjusted)
// 2014-09-07 LL: please leave the following in place for later. Design under construction.    


// for now put this in the QuestFile. Later we will find how and where to store this...




// TODO: Fix running numbers: 
                 
// TODO forgot 3bit: need to adjust....            
                


See At the very end of this File (and in EDDDc721-LibC++-ProtocolBuffers-HowToUse)
--------------------------------------------------------------------------------    
Summary of Tag Numbers in ProtoBuff
Summary of Enum Numbers in ProtoBuff
Recommended Field Rules for Evolvix Messages in ProtoBuff
--------------------------------------------------------------------------------    




The following code will be dropped into the "Quest" message 
(which will eventually go away or just be a message about QuestRun messages).

All the new EIR that we use for now will live in  QuestRun ...

Plan: Finalize Design here and then move to protobuf code to make sure it compiles.
Then copy the working thing back to here.

////////////////////////////////////////////////////////////////////////////////


message QuestRun_Message {
                            repeated  ExpressionListMemory_Message                 
    ExpressionListMemory    = 1 ; 
                            // Maintain multiple as needed; At least 2 should be possible
                            // to facilitate garbage collection.     
        
}

message ExpressionListMemory_Message {

                            repeated  ExpressionList_Message                 
    ExpressionList          = 1 ; 
                            // ExpressionLists are independent and the Compiler
                            // may have many in the future.
                            // Still these lists may have context that 
                            // the compiler needs to check.
                      
                            
    // 2014-09-07 LL: please leave the following in place for later. Design under construction.    
            
            // MemoryLimits etc go here...  later.    
            // No need for any content here; all that is in the ExpressionLists.            

}          




message ExpressionList_Message {

                            repeated  uint64                 
    Symbol_ID               = 1 ; 
                            // Potential Names, Types, Context or other Info
                            // information for the List can be stored in the 
                            // Symbol_ID_Message here with the Symbol_ID given 
                            // here. (Use only the "Symbol" access class for
                            // access; later we may store this Info in HDF5)
                            // Alternatively, they can be more implicitly conveyed 
                            // by the CallingConvention definition,
                            // or be more explicitly stored as part of it.
                            // ==> no need for extra fields.
                            // The Symbol_ID here is important for all such 
                            // MetaInfo.

                            repeated    Expression_Message                 
    Expression              = 2 ; 
                            // Each Expression in this can stand on its own
                            // (but may have context that the compiler needs to check).
        

                            optional    Evolvix_Expression_Message_CallingConvention_ID_EnumMsg    
                            //   
    CallingConvention_ID_Default  = 3 [default = EEMCC_CallingConvention_KO_Invalid ] ;       
                            //
                            // ==> Default: there is no recommended Default for
                            //              this ExpressionList.
                            //     The CallingConventionDefault will be copied
                            //     to the CallingConvention of individual 
                            //     Messages, when these are appended, unless
                            //     another CC is specified.
                            //
                            // Encode all other info such as Names, etc. 
                            // in Fragments unless accessible by Symbol_ID.
                            // Store according to the sequences laid down in
                            // the Evolvix Calling Convention that is named 
                            // here...
                            // ==> no need for special constructs like:
                            //     repeated string    Name    = 5 ; etc.
                            //     no BEST Names for this expression
                            //     no explicit or implicit identification info ... 
                            //     All this will be in the Calling Convention defs as needed.

                            optional  Evolvix_Expression_Message_CallingConvention_ID_EnumMsg   
                            //    
    CallingConvention_ID_Requirement  = 4 [default = EEMCC_CallingConvention_KO_Invalid ] ;        
                            // Same as above, only now it is an error if an Expression has
                            // a different calling convention.


                            // Iratxo, you have to set the ID above to :  
                               
                            //              EEMCC_Processor_TimeSeriesObserver
                            
                            // to conform to the Specs of the new EIR.
    
        
        
    
    // 2014-09-07 LL: please leave the following in place for later. Design under construction.    
                    
                                        optional  uint64  // Symbol_ID                           
                SourceFile_Default_ID   = 3      [default = 0 ] ; // 0 = undefined-missing
                                        // Each Expression can have its own Source attached, but to avoid
                                        // repetition, a Default can be set for Sources for the whole List,
                                        // which then can remain empty (unless different).
                    
                                        optional  Global_ID                          
                EvolvixMachineSource    = 3 ; 
                
                                        optional  Global_ID                          
                EvolvixMachineTarget    = 4 ; 
                                        // Who put this list together and who is to interpret it?
                                        // Follow clear conventions (to be defined in Design Docs) to avoid chaos.
                
                                        optional 
                                        Expression_Execution_Stage_ID_EnumMsg          
                ExecutionStage          = 5 ;   
                                        // Document compiler progress.... To be fully defined in EDDD
            
                    
}                           // ExpressionList_Message

                 
                // 2014-09-07 LL: please leave the following in place for later. Design under construction. 
                   
                message enum Expression_Execution_Stage_ID_EnumMsg {
                                                        Undefined   = 0   ; 
                                                        Parsing     = 100 ;
                                                        Compiling   = 200 ;
                                                        Running     = 300 ;
                                                        // .... to be spelled out ...
                                            }

////////////////////////////////////////////////////////////////////////////////

message Expression_Message {

                            repeated  ExpressionFragment_Message         
    Fragment                = 1 ; 


                            optional  Evolvix_Expression_Message_CallingConvention_ID_EnumMsg       
    CallingConvention_ID    = 2 [default = EEMCC_CallingConvention_KO_Invalid ] ;        
                            // See comments above in the ExpressionsList.
                            // This CC_ID makes it easy to map to each 
                            // Expression to a different CC if needed.


    // Iratxo, you have to set the ID above to :  
       
    //              EEMCC_Processor_TimeSeriesObserver
    
    // to conform to the Specs of the new EIR.
    
    

            // 2014-09-07 LL: please leave the following in place for later. Design under construction.    

                                            optional  uint64  // Symbol_ID                           
                    SourceFile_ID           = 3       [default = 0 ] ; // 0 = undefined-missing
                                            // Usually the Symbol_ID of one Source Code File Construct
                                            // that stores its Global_ID; No need to repeat Global_ID here. 
                                            // Assumption: 1 single basic Expression is not spread across 
                                            // multiple files (although a sequence of Expression might be).
                                            // Any Global_ID Link can serve as Expression Source, as long as it can 
                                            // interpet the Line and LinePosition that produced the Expression.
                    
                    // TODO: Add Source Code Positions  = 4 ;    repeated   (allows expressions to be pieced together...)
                        
                                            optional   Memory_ID                          
                    EvolvixVM_FunctionCall  = 10 ;        
                                            // If there is a Function that can be called, to evaluate this Expression,
                                            // it should be stored here ( to save another lookup by the VM dicionary )
                                            //
                                            // TODO: Decide: if this is an Evolvix Binary FunctionCall, or what else. There will be several...

}                           // End Expression_Message




message enum Evolvix_Expression_Message_CallingConvention_ID_EnumMsg { // = EEMCC


    //////// Specific Calling Conventions: Most frequently used at the top:
    
    EEMCC_Processor_TimeSeriesObserver      = 11   ; // Work of Iratxo, see     EDDDc512-EEMCC_Processor_TimeSeriesObserver
    EEMCC_Processor_ZeroMQ_Transaction      = 12   ; // Work of Kurt and Tanner EDDDc513-EEMCC_Processor_ZeroMQ_Transaction
    EEMCC_Worker_Parser_EvolvixA            = 13   ; // Current Parser Antlr3   EDDDc515-EEMCC_Worker_ParserA      






    //////// Start from 0 ...

    Invalid         = 0 ; // All map to the same ID...
    Valid           = 1 ; //  
    
    Type_is_KO      = 0 ; // Invalid == False == HasTooManyErrors...
    Type_is_OK      = 1 ; // Valid   == Consistent   == True  == AllPerfect, No need to spell out; details are stored elsewhere ...
    Type_is_OKO     = 2 ; // Between OK and KO; hard to decide; Inconsistent Conflicting Integrity Info.
    
    Type_is_Unknown = 3 ; // = Undefined = Could be AnyType, or known Type or Invalid
    AnyType         = 4 ; // Known to be AnyType

    DefaultType     = 5 ; 
        // Important for later extensions, where older messages will be assumed to have this value.


    EEMCC_CallingConvention_KO_Invalid                  = 0   ; // Whole message is invalid, no need to look further.
    
    EEMCC_CallingConvention_OK_DefinedElsewhere         = 1   ; // Message is valid; but Calling Convention is stored elsewhere, e.g. in the ExpressionList.
    EEMCC_CallingConvention_OKO_BreaksExpectation       = 2   ; // Message is invalid, but still readable in part.

    EEMCC_CallingConvention_Unknown                     = 3   ; // Message is valid, but calling convention is Unknown. 
    EEMCC_CallingConvention_Accepts_AnyType             = 4   ; // Message is valid, and calling convention can be any type.
    EEMCC_CallingConvention_Default_EvolvixExpression   = 5   ; // The Standard Evolvix Message can be used as default.

    
    
                
              // 2014-09-07 LL: please leave the following in place for later. Design under construction.    
    
                    EEMCC_Processor_SetProcessor        = 14   ;  // EDDDc514-EEMCC_Processor_SetProcessor

                    EEMCC_Coordinator           = 20   ; 
                    EEMCC_Compiler              = 30   ; 
                    EEMCC_VirtualMachine        = 40   ; 
                    EEMCC_Worker_General        = 50   ; 
                    
                 
}

////////////////////////////////////////////////////////////////////////////////

message ExpressionFragment_Message {

                            optional    ExpressionFragment_ContentType_ID_EnumMsg    
     ContentType            = 1         [default = Undefined]; 
                            // 
                            // No DefaultType to ensure this is set all the time.
                            // Unclear, if Default would be Text for Float or Int...
                            // 
                            // This EnumMsg replaces the need for an 
                            // Expression_Fragment_LinkType_Enumeration  LinkType
                            // (These are just special ContentTypes)
                            //
                            // Expression_Fragment_Punctuation_Enumeration  Punctuation
                            // is not needed, since ContentType PunctuationSequence is more efficient.   

                            repeated    string              
     Text                   = 2         [default = ""] ; // All TextTypes
                    
                            repeated    bytes               
     Bytes                  = 3         [default = ""] ; // All Data that doesn't fit else where  

                            repeated    double              
     Float64                = 4         [default = 0] ;  // Includes Float32 etc.; bigger floats are bytes.

                            repeated    varint              
     Uint64                 = 5         [default = 0] ;  // Varint optimal for positive ints below 56 bit. 
                 
                            repeated    svarint             
     Sint64                 = 6         [default = 0] ;  // Varint optimal for negative-positive int mix.
     
     
     // No other Integers   Not Needed generally; create special messages for these types as needed.   
    
                            // Add Later  optional Expression_Fragment_PermissionType_ID_EnumMsg    
     // Permissions         = 1    [default = DefaultType];  (context must define Default Permissions)
        
     
}                           // End ExpressionFragment_Message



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
                    
                                                    optional   uint64          
                        CompactContentIdentifier    = 1 ;  
                                                    // CCID max 64 (-2 or so bit)  
                            
                                                    optional    uint32          
                        CompactTypeIdentifier       = 2 ;  
                                                    // CTID max 32 bit (HDF5 limit) split between 
                                                    // HDF5 CompoundTypes and Protobuf Messages.
                            
                                                    optional    uint32          
                        CompactMethodIdentifier     = 3 ;  
                                                    // CMID max 32 bit (to fit in 64 bit word with CTID);  
                                                    // Unlikely that a type needs more methods.
     
};                              // there will be more to say about this.




message ExpressionFragment_ContentType_ID_EnumMsg { 

                                    // Why so many Types in this Enum?
                                    // 1. Save a Fragment that is much more costly
                                    // 2. Allow for fine-grained control over various numeric types. 
                                    // Most other info is stored elsewhere (Bytes, Texts etc).


        Invalid         = 0 ; // All map to the same ID...
        Valid           = 1 ; //  
        
        Type_is_KO      = 0 ; // Invalid == False == HasTooManyErrors...
        Type_is_OK      = 1 ; // Valid   == Consistent   == True  == AllPerfect, No need to spell out; details are stored elsewhere ...
        Type_is_OKO     = 2 ; // Between OK and KO; hard to decide; Inconsistent Conflicting Integrity Info.
        
        Type_is_Unknown = 3 ; // = Undefined = Could be AnyType, or known Type or Invalid
        AnyType         = 4 ; // Known to be AnyType

        DefaultType     = 5 ; 
            // Important for later extensions, where older messages will be assumed to have this value.



        // The following types are more frequently ased; add all others later below.


        Uint64                  = 10 ;  //   == Designated FrequentlyUsed. Would otherwise be here: 
        Sint64                  = 11 ;  //   == Designated FrequentlyUsed. Would otherwise be here: 
        Float64                 = 12 ;  //   == Designated FrequentlyUsed. Would otherwise be here: 

        Uint64_List             = 13 ;  //   == Designated FrequentlyUsed. Would otherwise be here: 
        Sint64_List             = 14 ;  //   == Designated FrequentlyUsed. Would otherwise be here: 
        Float64_List            = 15 ;  //   == Designated FrequentlyUsed. Would otherwise be here: 
        
        ByteSequence            = 16 ;  //   == Designated FrequentlyUsed. Would otherwise be here: 
        ByteSequence_List       = 17 ;  //   == Designated FrequentlyUsed. Would otherwise be here: 

        Text                    = 20 ;  //   == Designated FrequentlyUsed. Would otherwise be here: 
        Text_List               = 21 ;  //   == Designated FrequentlyUsed. Would otherwise be here: 
        

        Text_PunctuationSequence            = 22 ;  //  
        Text_Characters_Upper_AtoZ_ASCII    = 23 ;  //   
        Text_Characters_Lower_atoz_ASCII    = 24 ;  //   
        Text_Digit_ASCII                    = 25 ;  //    
        
        
        Text_Identifier                     = 26 ;  //    
        Text_Identifier_List                = 27 ;  //    
        Text_Number                         = 28 ;  //   incl float; any conversion; but only 1 single number...  
        Text_Number_List                    = 29 ;  //    
        Text_UserIndex                      = 30 ;  //    
        Text_UserIndex_List                 = 31 ;  //   
         
        Text_SemanticVersion                = 32 ;  //    
        Text_URL                            = 33 ;  //    
        Text_URI                            = 34 ;  //    
        
        TimeStamp_Text                      = 40 ;  //    
        TimeStamp_NTPv4_128bit              = 41 ;  //   Raw time bits  


        Link_Global_ID_Text         = 50;   // For mapping textual representations in source code...
        Link_QuestWide_ID_Text      = 51;
        Link_Memory_ID_Text         = 52;
        Link_Symbol_ID_Text         = 53;
        Link_Local_ID_Text          = 54;
        
        Link_Global_ID              = 55;   // binary most efficient link storage...
        Link_QuestWide_ID           = 56;
        Link_Memory_ID              = 57;
        Link_Symbol_ID              = 58;
        Link_Local_ID               = 59;
                

        // ContentTypeIDs from there to 100 are reserved for future fields that are expected to be frequently used.
        // Once a number has been assigned here, it will stay.





        //////  Unique Single Integer Numbers of various Maximal Lengths
                Bool            = 102 ;        
                TriState        = 103 ;
                FourState       = 104 ;
                FiveState       = 105 ;
                Uint3           = 106 ; 
                Sint3           = 107 ; 
                Uint4           = 108 ; 
                Sint4           = 109 ; 
                Uint5           = 110 ; 
                Sint5           = 111 ; 
                Uint6           = 112 ; 
                Sint6           = 113 ; 
                Uint7           = 114 ; 
                Sint7           = 115 ; 
                Uint8           = 116 ; 
                Sint8           = 117 ; 
                Uint9           = 118 ; 
                Sint9           = 119 ; 
                Uint10          = 120 ; 
                Sint10          = 121 ; 
                Uint11          = 122 ; 
                Sint11          = 123 ; 
                Uint12          = 124 ; 
                Sint12          = 125 ; 
     //////////////////////////////////   2, 4 bit stepsize          
                Uint14          = 126 ; 
                Sint14          = 127 ; 
                Uint16          = 128 ; 
                Sint16          = 129 ; 
                Uint20          = 130 ; 
                Sint20          = 131 ; 
                Uint24          = 132 ; 
                Sint24          = 133 ; 
                Uint28          = 134 ; 
                Sint28          = 135 ; 
     //////////////////////////////////   8 bit stepsize          
                Uint32          = 136 ; 
                Sint32          = 137 ; 
                Uint40          = 138 ; 
                Sint40          = 139 ; 
                Uint48          = 140 ; 
                Sint48          = 141 ; 
                Uint56          = 142 ; 
                Sint56          = 143 ; 
          //    Uint64          = 144 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
          //    Sint64          = 145 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
                Uint72          = 146 ; 
                Sint72          = 147 ; 
                Uint80          = 148 ; 
                Sint80          = 149 ; 
                Uint88          = 150 ; 
                Sint88          = 151 ; 
                Uint96          = 152 ; 
                Sint96          = 153 ; 
                Uint104         = 154 ; 
                Sint104         = 155 ; 
                Uint112         = 156 ; 
                Sint112         = 157 ; 
                Uint120         = 158 ; 
                Sint120         = 159 ; 
                Uint128         = 161 ; 
                Sint128         = 162 ; 
     ////////////////////////////////// 16, 32 bit stepsize          
                Uint144         = 163 ; 
                Sint144         = 164 ; 
                Uint160         = 165 ; 
                Sint160         = 166 ; 
                Uint192         = 167 ; 
                Sint192         = 168 ; 
                Uint224         = 169 ; 
                Sint224         = 170 ; 
                Uint256         = 171 ; 
                Sint256         = 172 ; 
     //////////////////////////////////  64 bit stepsize
                Uint320         = 173 ; 
                Sint320         = 174 ; 
                Uint384         = 175 ; 
                Sint384         = 176 ; 
                Uint448         = 177 ; 
                Sint448         = 178 ; 
                Uint512         = 179 ; 
                Sint512         = 180 ; 
                Uint576         = 181 ; 
                Sint576         = 182 ; 
                Uint640         = 183 ; 
                Sint640         = 184 ; 
                Uint704         = 185 ; 
                Sint704         = 186 ; 
                Uint768         = 187 ; 
                Sint768         = 188 ; 
                Uint832         = 189 ; 
                Sint832         = 190 ; 
                Uint896         = 191 ; 
                Sint896         = 192 ; 
                Uint960         = 193 ; 
                Sint960         = 194 ; 
                Uint1024        = 195 ; 
                Sint1024        = 196 ; 
     // Numbers beyond this size should use the Bytes type and some conversion....



 /////////////  Next are Pairs, Triples, Quads and Lists: //////////////////
        

        //////  Pairs of Integer Numbers of various Maximal Lengths
        //////  These could be Rational Numbers, etc.
        
                Bool_Pair            = 202 ;        
                TriState_Pair        = 203 ;
                FourState_Pair       = 204 ;
                FiveState_Pair       = 205 ;
                Uint3_Pair           = 206 ; 
                Sint3_Pair           = 207 ; 
                Uint4_Pair           = 208 ; 
                Sint4_Pair           = 209 ; 
                Uint5_Pair           = 210 ; 
                Sint5_Pair           = 211 ; 
                Uint6_Pair           = 212 ; 
                Sint6_Pair           = 213 ; 
                Uint7_Pair           = 214 ; 
                Sint7_Pair           = 215 ; 
                Uint8_Pair           = 216 ; 
                Sint8_Pair           = 217 ; 
                Uint9_Pair           = 218 ; 
                Sint9_Pair           = 219 ; 
                Uint10_Pair          = 220 ; 
                Sint10_Pair          = 221 ; 
                Uint11_Pair          = 222 ; 
                Sint11_Pair          = 223 ; 
                Uint12_Pair          = 224 ; 
                Sint12_Pair          = 225 ; 
     //////////////////////////////////   2, 4 bit stepsize          
                Uint14_Pair          = 226 ; 
                Sint14_Pair          = 227 ; 
                Uint16_Pair          = 228 ; 
                Sint16_Pair          = 229 ; 
                Uint20_Pair          = 230 ; 
                Sint20_Pair          = 231 ; 
                Uint24_Pair          = 232 ; 
                Sint24_Pair          = 233 ; 
                Uint28_Pair          = 234 ; 
                Sint28_Pair          = 235 ; 
     //////////////////////////////////   8 bit stepsize          
                Uint32_Pair          = 236 ; 
                Sint32_Pair          = 237 ; 
                Uint40_Pair          = 238 ; 
                Sint40_Pair          = 239 ; 
                Uint48_Pair          = 240 ; 
                Sint48_Pair          = 241 ; 
                Uint56_Pair          = 242 ; 
                Sint56_Pair          = 243 ; 
          //    Uint64_Pair          = 244 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
          //    Sint64_Pair          = 245 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
                Uint72_Pair          = 246 ; 
                Sint72_Pair          = 247 ; 
                Uint80_Pair          = 248 ; 
                Sint80_Pair          = 249 ; 
                Uint88_Pair          = 250 ; 
                Sint88_Pair          = 251 ; 
                Uint96_Pair          = 252 ; 
                Sint96_Pair          = 253 ; 
                Uint104_Pair         = 254 ; 
                Sint104_Pair         = 255 ; 
                Uint112_Pair         = 256 ; 
                Sint112_Pair         = 257 ; 
                Uint120_Pair         = 258 ; 
                Sint120_Pair         = 259 ; 
                Uint128_Pair         = 261 ; 
                Sint128_Pair         = 262 ; 
     ////////////////////////////////// 16, 32 bit stepsize          
                Uint144_Pair         = 263 ; 
                Sint144_Pair         = 264 ; 
                Uint160_Pair         = 265 ; 
                Sint160_Pair         = 266 ; 
                Uint192_Pair         = 267 ; 
                Sint192_Pair         = 268 ; 
                Uint224_Pair         = 269 ; 
                Sint224_Pair         = 270 ; 
                Uint256_Pair         = 271 ; 
                Sint256_Pair         = 272 ; 
     //////////////////////////////////  64 bit stepsize
                Uint320_Pair         = 273 ; 
                Sint320_Pair         = 274 ; 
                Uint384_Pair         = 275 ; 
                Sint384_Pair         = 276 ; 
                Uint448_Pair         = 277 ; 
                Sint448_Pair         = 278 ; 
                Uint512_Pair         = 279 ; 
                Sint512_Pair         = 280 ; 
                Uint576_Pair         = 281 ; 
                Sint576_Pair         = 282 ; 
                Uint640_Pair         = 283 ; 
                Sint640_Pair         = 284 ; 
                Uint704_Pair         = 285 ; 
                Sint704_Pair         = 286 ; 
                Uint768_Pair         = 287 ; 
                Sint768_Pair         = 288 ; 
                Uint832_Pair         = 289 ; 
                Sint832_Pair         = 290 ; 
                Uint896_Pair         = 291 ; 
                Sint896_Pair         = 292 ; 
                Uint960_Pair         = 293 ; 
                Sint960_Pair         = 294 ; 
                Uint1024_Pair        = 295 ; 
                Sint1024_Pair        = 296 ; 
     // Numbers beyond this size should use the Bytes type and some conversion....

                  


        //////  Unique Single Integer Numbers of various Maximal Lengths
                Bool_Triple            = 302 ;        
                TriState_Triple        = 303 ;
                FourState_Triple       = 304 ;
                FiveState_Triple       = 305 ;
                Uint3_Triple           = 306 ; 
                Sint3_Triple           = 307 ; 
                Uint4_Triple           = 308 ; 
                Sint4_Triple           = 309 ; 
                Uint5_Triple           = 310 ; 
                Sint5_Triple           = 311 ; 
                Uint6_Triple           = 312 ; 
                Sint6_Triple           = 313 ; 
                Uint7_Triple           = 314 ; 
                Sint7_Triple           = 315 ; 
                Uint8_Triple           = 316 ; 
                Sint8_Triple           = 317 ; 
                Uint9_Triple           = 318 ; 
                Sint9_Triple           = 319 ; 
                Uint10_Triple          = 320 ; 
                Sint10_Triple          = 321 ; 
                Uint11_Triple          = 322 ; 
                Sint11_Triple          = 323 ; 
                Uint12_Triple          = 324 ; 
                Sint12_Triple          = 325 ; 
     //////////////////////////////////   2, 4 bit stepsize          
                Uint14_Triple          = 326 ; 
                Sint14_Triple          = 327 ; 
                Uint16_Triple          = 328 ; 
                Sint16_Triple          = 329 ; 
                Uint20_Triple          = 330 ; 
                Sint20_Triple          = 331 ; 
                Uint24_Triple          = 332 ; 
                Sint24_Triple          = 333 ; 
                Uint28_Triple          = 334 ; 
                Sint28_Triple          = 335 ; 
     //////////////////////////////////   8 bit stepsize          
                Uint32_Triple          = 336 ; 
                Sint32_Triple          = 337 ; 
                Uint40_Triple          = 338 ; 
                Sint40_Triple          = 339 ; 
                Uint48_Triple          = 340 ; 
                Sint48_Triple          = 341 ; 
                Uint56_Triple          = 342 ; 
                Sint56_Triple          = 343 ; 
          //    Uint64_Triple          = 344 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
          //    Sint64_Triple          = 345 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
                Uint72_Triple          = 346 ; 
                Sint72_Triple          = 347 ; 
                Uint80_Triple          = 348 ; 
                Sint80_Triple          = 349 ; 
                Uint88_Triple          = 350 ; 
                Sint88_Triple          = 351 ; 
                Uint96_Triple          = 352 ; 
                Sint96_Triple          = 353 ; 
                Uint104_Triple          = 354 ; 
                Sint104_Triple          = 355 ; 
                Uint112_Triple          = 356 ; 
                Sint112_Triple          = 357 ; 
                Uint120_Triple          = 358 ; 
                Sint120_Triple          = 359 ; 
                Uint128_Triple          = 361 ; 
                Sint128_Triple          = 362 ; 
     ////////////////////////////////// 16, 32 bit stepsize          
                Uint144_Triple          = 363 ; 
                Sint144_Triple          = 364 ; 
                Uint160_Triple          = 365 ; 
                Sint160_Triple          = 366 ; 
                Uint192_Triple          = 367 ; 
                Sint192_Triple          = 368 ; 
                Uint224_Triple          = 369 ; 
                Sint224_Triple          = 370 ; 
                Uint256_Triple          = 371 ; 
                Sint256_Triple          = 372 ; 
     //////////////////////////////////  64 bit stepsize
                Uint320_Triple          = 373 ; 
                Sint320_Triple          = 374 ; 
                Uint384_Triple          = 375 ; 
                Sint384_Triple          = 376 ; 
                Uint448_Triple          = 377 ; 
                Sint448_Triple          = 378 ; 
                Uint512_Triple          = 379 ; 
                Sint512_Triple          = 380 ; 
                Uint576_Triple          = 381 ; 
                Sint576_Triple          = 382 ; 
                Uint640_Triple          = 383 ; 
                Sint640_Triple          = 384 ; 
                Uint704_Triple          = 385 ; 
                Sint704_Triple          = 386 ; 
                Uint768_Triple          = 387 ; 
                Sint768_Triple          = 388 ; 
                Uint832_Triple          = 389 ; 
                Sint832_Triple          = 390 ; 
                Uint896_Triple          = 391 ; 
                Sint896_Triple          = 392 ; 
                Uint960_Triple          = 393 ; 
                Sint960_Triple          = 394 ; 
                Uint1024_Triple         = 395 ; 
                Sint1024_Triple         = 396 ; 
     // Numbers beyond this size should use the Bytes type and some conversion....



 

        //////  Unique Single Integer Numbers of various Maximal Lengths
                Bool_Quad            = 402 ;        
                TriState_Quad        = 403 ;
                FourState_Quad       = 404 ;
                FiveState_Quad       = 405 ;
                Uint3_Quad           = 406 ; 
                Sint3_Quad           = 407 ; 
                Uint4_Quad           = 408 ; 
                Sint4_Quad           = 409 ; 
                Uint5_Quad           = 410 ; 
                Sint5_Quad           = 411 ; 
                Uint6_Quad           = 412 ; 
                Sint6_Quad           = 413 ; 
                Uint7_Quad           = 414 ; 
                Sint7_Quad           = 415 ; 
                Uint8_Quad           = 416 ; 
                Sint8_Quad           = 417 ; 
                Uint9_Quad           = 418 ; 
                Sint9_Quad           = 419 ; 
                Uint10_Quad          = 420 ; 
                Sint10_Quad          = 421 ; 
                Uint11_Quad          = 422 ; 
                Sint11_Quad          = 423 ; 
                Uint12_Quad          = 424 ; 
                Sint12_Quad          = 425 ; 
     //////////////////////////////////   2, 4 bit stepsize          
                Uint14_Quad          = 426 ; 
                Sint14_Quad          = 427 ; 
                Uint16_Quad          = 428 ; 
                Sint16_Quad          = 429 ; 
                Uint20_Quad          = 430 ; 
                Sint20_Quad          = 431 ; 
                Uint24_Quad          = 432 ; 
                Sint24_Quad          = 433 ; 
                Uint28_Quad          = 434 ; 
                Sint28_Quad          = 435 ; 
     //////////////////////////////////   8 bit stepsize          
                Uint32_Quad          = 436 ; 
                Sint32_Quad          = 437 ; 
                Uint40_Quad          = 438 ; 
                Sint40_Quad          = 439 ; 
                Uint48_Quad          = 440 ; 
                Sint48_Quad          = 441 ; 
                Uint56_Quad          = 442 ; 
                Sint56_Quad          = 443 ; 
          //    Uint64_Quad          = 444 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
          //    Sint64_Quad          = 445 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
                Uint72_Quad          = 446 ; 
                Sint72_Quad          = 447 ; 
                Uint80_Quad          = 448 ; 
                Sint80_Quad          = 449 ; 
                Uint88_Quad          = 450 ; 
                Sint88_Quad          = 451 ; 
                Uint96_Quad          = 452 ; 
                Sint96_Quad          = 453 ; 
                Uint104_Quad         = 454 ; 
                Sint104_Quad         = 455 ; 
                Uint112_Quad         = 456 ; 
                Sint112_Quad         = 457 ; 
                Uint120_Quad         = 458 ; 
                Sint120_Quad         = 459 ; 
                Uint128_Quad         = 461 ; 
                Sint128_Quad         = 462 ; 
     ////////////////////////////////// 16, 32 bit stepsize          
                Uint144_Quad         = 463 ; 
                Sint144_Quad         = 464 ; 
                Uint160_Quad         = 465 ; 
                Sint160_Quad         = 466 ; 
                Uint192_Quad         = 467 ; 
                Sint192_Quad         = 468 ; 
                Uint224_Quad         = 469 ; 
                Sint224_Quad         = 470 ; 
                Uint256_Quad         = 471 ; 
                Sint256_Quad         = 472 ; 
     //////////////////////////////////  64 bit stepsize
                Uint320_Quad         = 473 ; 
                Sint320_Quad         = 474 ; 
                Uint384_Quad         = 475 ; 
                Sint384_Quad         = 476 ; 
                Uint448_Quad         = 477 ; 
                Sint448_Quad         = 478 ; 
                Uint512_Quad         = 479 ; 
                Sint512_Quad         = 480 ; 
                Uint576_Quad         = 481 ; 
                Sint576_Quad         = 482 ; 
                Uint640_Quad         = 483 ; 
                Sint640_Quad         = 484 ; 
                Uint704_Quad         = 485 ; 
                Sint704_Quad         = 486 ; 
                Uint768_Quad         = 487 ; 
                Sint768_Quad         = 488 ; 
                Uint832_Quad         = 489 ; 
                Sint832_Quad         = 490 ; 
                Uint896_Quad         = 491 ; 
                Sint896_Quad         = 492 ; 
                Uint960_Quad         = 493 ; 
                Sint960_Quad         = 494 ; 
                Uint1024_Quad        = 495 ; 
                Sint1024_Quad        = 496 ; 
     // Numbers beyond this size should use the Bytes type and some conversion....


 

        //////  Unique Single Integer Numbers of various Maximal Lengths
                Bool_List            = 502 ;        
                TriState_List        = 503 ;
                FourState_List       = 504 ;
                FiveState_List       = 505 ;
                Uint3_List           = 506 ; 
                Sint3_List           = 507 ; 
                Uint4_List           = 508 ; 
                Sint4_List           = 509 ; 
                Uint5_List           = 510 ; 
                Sint5_List           = 511 ; 
                Uint6_List           = 512 ; 
                Sint6_List           = 513 ; 
                Uint7_List           = 514 ; 
                Sint7_List           = 515 ; 
                Uint8_List           = 516 ; 
                Sint8_List           = 517 ; 
                Uint9_List           = 518 ; 
                Sint9_List           = 519 ; 
                Uint10_List          = 520 ; 
                Sint10_List          = 521 ; 
                Uint11_List          = 522 ; 
                Sint11_List          = 523 ; 
                Uint12_List          = 524 ; 
                Sint12_List          = 525 ; 
     //////////////////////////////////   2, 4 bit stepsize          
                Uint14_List          = 526 ; 
                Sint14_List          = 527 ; 
                Uint16_List          = 528 ; 
                Sint16_List          = 529 ; 
                Uint20_List          = 530 ; 
                Sint20_List          = 531 ; 
                Uint24_List          = 532 ; 
                Sint24_List          = 533 ; 
                Uint28_List          = 534 ; 
                Sint28_List          = 535 ; 
     //////////////////////////////////   8 bit stepsize          
                Uint32_List          = 536 ; 
                Sint32_List          = 537 ; 
                Uint40_List          = 538 ; 
                Sint40_List          = 539 ; 
                Uint48_List          = 540 ; 
                Sint48_List          = 541 ; 
                Uint56_List          = 542 ; 
                Sint56_List          = 543 ; 
          //    Uint64_List          = 544 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
          //    Sint64_List          = 545 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
                Uint72_List          = 546 ; 
                Sint72_List          = 547 ; 
                Uint80_List          = 548 ; 
                Sint80_List          = 549 ; 
                Uint88_List          = 550 ; 
                Sint88_List          = 551 ; 
                Uint96_List          = 552 ; 
                Sint96_List          = 553 ; 
                Uint104_List         = 554 ; 
                Sint104_List         = 555 ; 
                Uint112_List         = 556 ; 
                Sint112_List         = 557 ; 
                Uint120_List         = 558 ; 
                Sint120_List         = 559 ; 
                Uint128_List         = 561 ; 
                Sint128_List         = 562 ; 
     ////////////////////////////////// 16, 32 bit stepsize          
                Uint144_List         = 563 ; 
                Sint144_List         = 564 ; 
                Uint160_List         = 565 ; 
                Sint160_List         = 566 ; 
                Uint192_List         = 567 ; 
                Sint192_List         = 568 ; 
                Uint224_List         = 569 ; 
                Sint224_List         = 570 ; 
                Uint256_List         = 571 ; 
                Sint256_List         = 572 ; 
     //////////////////////////////////  64 bit stepsize
                Uint320_List         = 573 ; 
                Sint320_List         = 574 ; 
                Uint384_List         = 575 ; 
                Sint384_List         = 576 ; 
                Uint448_List         = 577 ; 
                Sint448_List         = 578 ; 
                Uint512_List         = 579 ; 
                Sint512_List         = 580 ; 
                Uint576_List         = 581 ; 
                Sint576_List         = 582 ; 
                Uint640_List         = 583 ; 
                Sint640_List         = 584 ; 
                Uint704_List         = 585 ; 
                Sint704_List         = 586 ; 
                Uint768_List         = 587 ; 
                Sint768_List         = 588 ; 
                Uint832_List         = 589 ; 
                Sint832_List         = 590 ; 
                Uint896_List         = 591 ; 
                Sint896_List         = 592 ; 
                Uint960_List         = 593 ; 
                Sint960_List         = 594 ; 
                Uint1024_List        = 595 ; 
                Sint1024_List        = 596 ; 
     // Numbers beyond this size should use the Bytes type and some conversion....






         // Numbers with different floating point storage capabilities. 

                Float16        = 611 ;
                Float32        = 612 ;
         //     Float64        = 613 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
                Float80        = 614 ;
                Float128       = 615 ;
                Float256       = 616 ;
                Float384       = 617 ;
                Float512       = 618 ;
                Float768       = 619 ;
                Float1024      = 620 ;
                
                Float16_Pair        = 621 ;
                Float32_Pair        = 622 ;
                Float64_Pair        = 623 ;
                Float80_Pair        = 624 ;
                Float128_Pair       = 625 ;
                Float256_Pair       = 626 ;
                Float384_Pair       = 627 ;
                Float522_Pair       = 628 ;
                Float768_Pair       = 629 ;
                Float1024_Pair      = 630 ;

                Float16_Triple        = 631 ;
                Float32_Triple        = 632 ;
                Float64_Triple        = 633 ;
                Float80_Triple        = 634 ;
                Float128_Triple       = 635 ;
                Float256_Triple       = 636 ;
                Float384_Triple       = 637 ;
                Float532_Triple       = 638 ;
                Float768_Triple       = 639 ;
                Float1024_Triple      = 640 ;
                
                Float16_Quad         = 641 ;
                Float32_Quad         = 642 ;
                Float64_Quad         = 643 ;
                Float80_Quad         = 644 ;
                Float128_Quad        = 645 ;
                Float256_Quad        = 646 ;
                Float384_Quad        = 647 ;
                Float542_Quad        = 648 ;
                Float768_Quad        = 649 ;
                Float1024_Quad       = 650 ;
                
                Float16_List        = 651 ;
                Float32_List        = 652 ;
         //     Float64_List        = 653 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
                Float80_List        = 654 ;
                Float128_List       = 655 ;
                Float256_List       = 656 ;
                Float384_List       = 657 ;
                Float552_List       = 658 ;
                Float768_List       = 659 ;
                Float1024_List      = 660 ;
                
                
        ////////////////  Texts and Sequences                
                
        //      ByteSequence    = 701 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
        //      Text            = 702 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
                Text_UTF8       = 702 ;  // By default UTF-8 Maps to same ID as Text
                Text_7bit       = 703 ; 
                Text_6bit       = 704 ;
                Text_5bit       = 705 ;
                Text_4bit       = 706 ; 
                Text_3bit       = 707 ;
                Text_2bit       = 708 ;
                Text_1bit       = 709 ;
                
                ByteSequence_Pair    = 711 ;
                Text_Pair            = 712 ;        // By default UTF-8
                Text_UTF8_Pair       = 712 ;        // Maps to same ID as Text
                Text_7bit_Pair       = 713 ; 
                Text_6bit_Pair       = 714 ;
                Text_5bit_Pair       = 715 ;
                Text_4bit_Pair       = 716 ; 
                Text_3bit_Pair       = 717 ;
                Text_2bit_Pair       = 718 ;
                Text_1bit_Pair       = 719 ;
                
                ByteSequence_Triple     = 721 ;
                Text_Triple             = 722 ;        // By default UTF-8
                Text_UTF8_Triple        = 722 ;        // Maps to same ID as Text
                Text_7bit_Triple        = 723 ; 
                Text_6bit_Triple        = 724 ;
                Text_5bit_Triple        = 725 ;
                Text_4bit_Triple        = 726 ; 
                Text_3bit_Triple        = 727 ;
                Text_2bit_Triple        = 728 ;
                Text_1bit_Triple        = 729 ;
                
                ByteSequence_Quad    = 731 ;
                Text_Quad            = 732 ;        // By default UTF-8
                Text_UTF8_Quad       = 732 ;        // Maps to same ID as Text
                Text_7bit_Quad       = 733 ; 
                Text_6bit_Quad       = 734 ;
                Text_5bit_Quad       = 735 ;
                Text_4bit_Quad       = 736 ; 
                Text_3bit_Quad       = 737 ;
                Text_2bit_Quad       = 738 ;
                Text_1bit_Quad       = 739 ;
                
      //        ByteSequence_List    = 741 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
      //        Text_List            = 742 ;  //   == Designated FrequentlyUsed => Near the Top with smaller number
                Text_UTF8_List       = 742 ;  // By default UTF-8 Maps to same ID as Text
                Text_7bit_List       = 743 ; 
                Text_6bit_List       = 744 ;
                Text_5bit_List       = 745 ;
                Text_4bit_List       = 746 ; 
                Text_3bit_List       = 747 ;
                Text_2bit_List       = 748 ;
                Text_1bit_List       = 749 ;
                
                
        
        // No LastEnum Needed for Iterations, as
        // ProtoBuff allows Iterations for all Enums
        // Max Enum = 2^31 bit.
        
        
        
        }
                         






--------------------------------------------------------------------------------    
--------------------------------------------------------------------------------    
--------------------------------------------------------------------------------    





See  EDDDc721-LibC++-ProtocolBuffers-HowToUse)


Summary of Tag Numbers in ProtoBuff
--------------------------------------------------------------------------------    

    1 - 15 
        For superfast and frequent use: take only one byte to encode.
        Reserve the tags 1 through 15 for very frequently occurring 
        message elements. Remember to leave some room for frequently occurring 
        elements that might be added in the future.
        
        Here are some reservations recommended in that group fro Evolvix:
        
        No need to specify the absence of a field; ProtoBuff does that
        by indicating there is nothing there by other means.
        
    1   SemanticState_ID_Enumeration_Message
        Important Compiler Status flag 
        
    16 - 2047 
        take two bytes and are hence faster than bigger bytes.

    19000 - 19999
        Reserved for ProtocolBuffers Internal Use.
        FieldDescriptor::kFirstReservedNumber through 
        FieldDescriptor::kLastReservedNumber
        

    536 870 911
        = 2^29 - 1, the largest tag number that can be specified (hard limit)

See EDDDc721-LibC++-ProtocolBuffers-HowToUse for more details and the 
Authoritative version.





Summary of Enum Numbers in ProtoBuff
--------------------------------------------------------------------------------    

    Whatever the name of an EnumDef , they shall end with 
        "..._EnumMsg" or
        "..._EnumerationMessage"
        


    Maximal Enum Values == 2^31 bit = 2billion...:
        Do not use Negative (are possible, but inefficient)
        Reserved the following Enum Items (=Phantom-Types) throughout all
        Evolvix Messages, CompactTypes, Enumerations:
        

        Invalid         = 0 ; // All map to the same ID...
        Valid           = 1 ; //  
        
        Type_is_KO      = 0 ; // Invalid == False == HasTooManyErrors...
        Type_is_OK      = 1 ; // Valid   == Consistent   == True  == AllPerfect, No need to spell out; details are stored elsewhere ...
        Type_is_OKO     = 2 ; // Between OK and KO; hard to decide; Inconsistent Conflicting Integrity Info.
        
        Type_is_Unknown = 3 ; // = Undefined = Could be AnyType, or known Type or Invalid
        AnyType         = 4 ; // Known to be AnyType

        DefaultType     = 5 ; 
            // Important for later extensions, where older messages will be assumed to have this value.



        
        // No LastEnum Needed for Iterations, as
        // ProtoBuff allows Iterations for all Enums
        // Max Enum = 2^31 bit.
        
        
        
        Enumerator constants must be in the range of a 32-bit integer. 
        Since enum values use varint encoding on the wire, negative values are 
        inefficient and thus not recommended. You can define enums within a message 
        definition, as in the above example, or outside – these enums can be reused 
        in any message definition in your .proto file. You can also use an enum type 
        declared in one message as the type of a field in a different message, 
        using the syntax MessageType.EnumType.



Recommended Field Rules for Evolvix Messages in ProtoBuff
--------------------------------------------------------------------------------    

Only Use:

    optional        Don't use Required. 
        a well-formed message can have zero or one of this field (but not more than one).
        Required Is Forever You should be very careful about marking fields as required. 
        If at some point you wish to stop writing or sending a required field, it will 
        be problematic to change the field to an optional field – old readers will 
        consider messages without this field to be incomplete and may reject or drop 
        them unintentionally. You should consider writing application-specific custom 
        validation routines for your buffers instead. Some engineers at Google have 
        come to the conclusion that using required does more harm than good; 
        they prefer to use only optional and repeated. 
        However, this view is not universal.

    
    repeated        with option [packed=true]
        this field can be repeated any number of times (including zero) 
        in a well-formed message. The order of the repeated values will be preserved.
        For historical reasons, repeated fields of basic numeric types aren't 
        encoded as efficiently as they could be. New code should use the 
        special option [packed=true] to get a more efficient encoding. 
        For example:         repeated int32 samples = 4 [packed=true];



