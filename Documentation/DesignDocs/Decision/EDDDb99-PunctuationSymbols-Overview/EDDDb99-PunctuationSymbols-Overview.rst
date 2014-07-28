********************************************************************************
Evolvix Punctuation Symbols Overview
********************************************************************************


Laurence Loewe


DesignDoc Scope :
    List and define all Symbols that can be used in Punctuation Sequences.
        
Filename        : EDDDb99-PunctuationSymbols-Overview.rst     
Version         : v0r2c1 (SemanticVersion)
Date            : 2014-07-27
Stability       : Experimental
Superseded by   : None 
Supersedes      : None  
Updated by      : NextVersion
Updates         : LastVersion


ChangeLog:

Modified  by Laurence Loewe   on 2014-07-27 version v0r2c1 "Finalized Names"
Created   by Laurence Loewe   on 2014-07-16 version v0r2c0 "Started Brief Overview"

TODO: 

* add links
* auto-construct one day?







Annotating the Evolvix Punctuation Symbols List
********************************************************************************

We name Symbols following 

 - UniCode 7.0  http://www.unicode.org/charts/PDF/U0000.pdf   or
   http://www.unicode.org/Public/7.0.0/ucd/UnicodeData.txt
 - http://en.wikipedia.org/wiki/ASCII

Escaping Symbols
================================================================================

All Symbols can be accessed using the following mechanisms:
*    \U10  for LineFeed 
*    \U_LF for LineFeed   ???  Underscore (Tag) or Colon (Type)??? but do not do as in C: \n ....
*    \\ for \ 
*    \" for " 
*    \' for '



BEST Names for Punctuation Symbols
================================================================================

BEST Names version are defined for these Symbols because of their importance:

enum Punct {
enum PunctSymbol {
enum Evolvix_Punctuation_Symbol {
enum Evolvix_Punctuation_Symbol_Semantics {

System of composition (quoting what needs to be replaced, removing quotes, 3 Brief names):
    
B1: 'BriefEvolvixName'_'AsciiAbbreviation' 
B2: 'BriefEvolvixName'_'AsciiAbbreviation'_U'UnicodeDecimalCodePoint'
B3:                    'AsciiAbbreviation'_U'UnicodeDecimalCodePoint'
E:  PunctSymbol_'ExplicitName'_'AddB3'
S:  Evolvix_Punctuation_Symbol_'SpeakingName'_'AddB3'  
T:  Evolvix_Punctuation_Symbol_'TechnicalEvolvixName'_Unicode_'UNICODE_NAME_IN_CAPS'_Brief_'AddB3'

Same without the quotes:

B1: BriefEvolvixName_AsciiAbbreviation
B2: BriefEvolvixName_AsciiAbbreviation_UUnicodeDecimalCodePoint
B3:                  AsciiAbbreviation_UUnicodeDecimalCodePoint
E:  PunctSymbol_ExplicitName_AddB3
S:  Evolvix_Punctuation_Symbol_SpeakingName_AddB3  
T:  Evolvix_Punctuation_Symbol_TechnicalEvolvixName_Unicode_UNICODE_NAME_IN_CAPS_Brief_AddB3

Examples:

B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_NotAvailable_NUL_U0
S:  Evolvix_Punctuation_Symbol_NothingAvailable_Null_NUL_U0
T:  Evolvix_Punctuation_Symbol_NotAvailable_NoData_NoCode_Unicode_NULL_Brief_NUL_U0


B1: Item_DOT 
B2: Item_DOT_U46
B3:      DOT_U46
E:  PunctSymbol_DotNameOfItem_DOT_U46
S:  Evolvix_Punctuation_Symbol_DotNamePointingToContentOfItem_or_FullStop_DOT_U46
T:  Evolvix_Punctuation_Symbol_DotNamePointingToContentOfItem_or_FullStop_Unicode_FULL_STOP_Brief_DOT_U46

B1: StartHead_SOH 
B2: StartHead_SOH_U1
B3:           SOH_U1
E:  PunctSymbol_StartOfHeading_SOH_U1
S:  Evolvix_Punctuation_Symbol_StartTransmissionOfHeading_SOH_U1 
T:  Evolvix_Punctuation_Symbol_StartTransmissionOfHeading_Unicode_START_OF_HEADING_Brief_SOH_U1 



For CopyPast preparing below and porting to ANTLR...

B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3



Evolvix Punctuation Symbols List
********************************************************************************

Structure of the list below::

Dec                     Symbol          Description context
1	001	01	00000001	SOH	&#001;	 	Start of Heading


Here are the Evolvix Punctuation Symbols recognized by the Lexer/Parser.
These are ready for copy/pasting/adapting into multiple contexts::


//  Careful with C-strings that are terminated by NULL in C: \0
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_NotAvailable_NUL_U0
S:  Evolvix_Punctuation_Symbol_NothingAvailable_Null_NUL_U0
T:  Evolvix_Punctuation_Symbol_NotAvailable_NoData_NoCode_Unicode_NULL_Brief_NUL_U0


//  Automatically Starts a Transmission or ends previous Text or Heading if in a Transmission
B1: StartHead_SOH 
B2: StartHead_SOH_U1
B3:           SOH_U1
E:  PunctSymbol_StartOfHeading_SOH_U1
S:  Evolvix_Punctuation_Symbol_StartTransmissionOfHeading_SOH_U1 
T:  Evolvix_Punctuation_Symbol_StartTransmissionOfHeading_Unicode_START_OF_HEADING_Brief_SOH_U1 


//  Starting Text automatically ends previous Heading or starts a Transmission if none was started yet.
B1: StartText_STX 
B2: StartText_STX_U2
B3:           STX_U2
E:  PunctSymbol_StartText_STX_U2
S:  Evolvix_Punctuation_Symbol_Start_of_Text_STX_U2
T:  Evolvix_Punctuation_Symbol_Start_of_Text_Unicode_START_OF_TEXT_Brief_STX_U2


//  Automatically also ends Text and Heading (but not Transmission)
B1: EndText_ETX 
B2: EndText_ETX_U3
B3:         ETX_U3
E:  PunctSymbol_EndText_ETX_U3
S:  Evolvix_Punctuation_Symbol_End_of_Text_ETX_U3
T:  Evolvix_Punctuation_Symbol_End_of_Text_Unicode_END_OF_TEXT_Brief_ETX_U3


//  End of Transmission automatically also ends Heading and Text
//  Is also used as EOF = End of File in Unix.  (=== different from EndOfTransmissionBlock = ETB or FS = FileSeparator)
//  Could also be the End of Transmissions of a WorkUnit...
B1: EndTransmit_EOT 
B2: EndTransmit_EOT_U4
B3:             EOT_U4
E:  PunctSymbol_EndOfTransmission_EOT_U4
S:  Evolvix_Punctuation_Symbol_EndOfTransmission_EOT_U4
T:  Evolvix_Punctuation_Symbol_EndOfTransmission_Unicode_END_OF_TRANSMISSION_Brief_EOT_U4


//  Used at the end of a Message or Question to elicit a response from the receiving end to 
//  see if everything is OK and the previous transmission was received.   Expected Replies:  ACK   or NAK
B1: Enquire_ENQ 
B2: Enquire_ENQ_U5
B3:         ENQ_U5
E:  PunctSymbol_Enquire_ENQ_U5
S:  Evolvix_Punctuation_Symbol_Ask_ForAnswerToPreceedingQuestion_or_IfTransmissionOfDataWasOK_ENQ_U5
T:  Evolvix_Punctuation_Symbol_Ask_ForAnswerToPreceedingQuestion_or_IfTransmissionOfDataWasOK_or_Enquire_Unicode_ENQUIRY_Brief_ENQ_U5


//  ASCII Acknowledgment = Positive Acknowledgment. It pairs with Negative Acknowledgment to give
//     Yes - No    or  Data is OK  - KO    or    Agree - Disagree   ....(could be Keywords)
//  As one of two answers to a previous Enquire_ENQ_U5 Question. Do Not Use For True-False encoding
B1: Yes_ACK 
B2: Yes_ACK_U6
B3:     ACK_U6
E:  PunctSymbol_Yes_OK_Agree_ACK_U6
S:  Evolvix_Punctuation_Symbol_Yes_OK_Agree_Positive_Acknowledgment_ACK_U6
T:  Evolvix_Punctuation_Symbol_Yes_OK_Agree_Positive_Acknowledgment_Unicode_ACKNOWLEDGE_Brief_ACK_U6


//  Alert User (Acoustic or other configured Signal for getting a users attention) in  C: \a
B1: Alert_BEL 
B2: Alert_BEL_U7
B3:       BEL_U7
E:  PunctSymbol_AlertUser_BEL_U7
S:  Evolvix_Punctuation_Symbol_GetUserAttention_BySendingConfiguredAlert_DefaultBell_BEL_U7
T:  Evolvix_Punctuation_Symbol_GetUserAttention_BySendingConfiguredAlert_DefaultBell_Unicode_BELL_Brief_BEL_U7



//  Experimental:  DelNext, DelPrev
//  BackSpace Reinterpretation in Evolvix as equivalent to "CANCEL CHARACTER" U148 (CCH)
//  Since BackSpace for combined symbols is not really in use today any more, 
//  Do NOT support the deprecated function of "move back to super-impose accents".
//  (If ever we really need a true "BackSpace" to interpret some old Char Encodings, then a special
//   importer for that encoding shall be used to convert it to UniCode, where it causes no more trouble. )
//
//  Instead reinterpret BS in Evolvix as "BackwardsDelete" = DeletePreviousSymbol_And_ShiftRestOfLine_ToLeftBy1Char
//  This could counter balance with      "ForwardsDelete"  = DeleteNextSymbol_And_ShiftRestOfLine_ToLeftBy1Char
//  which we could get by reinterpreting "Del" = U127 which is mapped to the same function as BS on VT100 terminals, 
//  but the "Del" key on PCs is a ForwardsDelete. 
//  Recommended Decision:    Make BS Narrower to DelPrevious === CancelCharacter (U148) (Narrow) (we will not support superimposition...)
//  Experimental Decision:   Reinterpret  DEL DelNext in Evolvix (go with PC DelKey vs VT100 terminals...).
//     See http://en.wikipedia.org/wiki/Delete_key and  http://en.wikipedia.org/wiki/C0_and_C1_control_codes
//  BS in  C: \b 
B1: DelPrev_BS 
B2: DelPrev_BS_U8
B3:         BS_U8
E:  PunctSymbol_DeletePreviousSymbol_BS_U8
S:  Evolvix_Punctuation_Symbol_DeletePreviousSymbol_BS_U8
T:  Evolvix_Punctuation_Symbol_DeletePreviousSymbol_And_ShiftRestOfLine_ToLeftBy1Char_Unicode_BACKSPACE_Brief_BS_U8




//  Horizontal Tab (Move Implied)  in   C: \t  
//  TODO: Decide on default interpretation in output  (= 4 Spaces?)
B1: TabHoriz_HT 
B2: TabHoriz_HT_U9
B3:          HT_U9
E:  PunctSymbol_TabHoriz_HT_U9
S:  Evolvix_Punctuation_Symbol_Horizontal_Tab_HT_U9
T:  Evolvix_Punctuation_Symbol_Horizontal_Tab_Unicode_CHARACTER_TABULATION_Brief_HT_U9


//  New Line = Line Feed in   C: \n   always implies "CR" as well to be consistent between Unix and Windows
B1: NewLine_LF 
B2: NewLine_LF_U10
B3:         LF_U10
E:  PunctSymbol_NewLine_LF_U10
S:  Evolvix_Punctuation_Symbol_NewLine_LF_U10
T:  Evolvix_Punctuation_Symbol_NewLine_LineFeed_Unicode_LINE_FEED_LF_Brief_LF_U10


//  Vertical Tab (Evolvix: Move implied; Position in Line after VT is at Start) in   C: \v  
//  http://stackoverflow.com/questions/3380538/what-is-a-vertical-tab
//  TODO: Decide how to interpret default VT  (= 3 empty lines?)
B1: TabVert_VT 
B2: TabVert_VT_U11
B3:         VT_U11
E:  PunctSymbol_TabVert_VT_U11
S:  Evolvix_Punctuation_Symbol_Vertical_Tab_VT_U11
T:  Evolvix_Punctuation_Symbol_Vertical_Tab_Unicode_LINE_TABULATION_Brief_VT_U11


//  New Form (could be online or anything, not necessarily next page)  Form Feed in   C: \f  
B1: NewForm_FF 
B2: NewForm_FF_U12
B3:         FF_U12
E:  PunctSymbol_NewForm_FF_U12
S:  Evolvix_Punctuation_Symbol_NewForm_FF_U12
T:  Evolvix_Punctuation_Symbol_NewForm_FormFeed_Unicode_FORM_FEED_FF_Brief_FF_U12


//  Goto Start of the *Same* Line  =  Carriage Return *without* NewLine in   C: \r   
//  allows interesting progress-bar semantics. 
B1: GotoStartOfLine_CR
B2: GotoStartOfLine_CR_U13
B3:                 CR_U13
E:  PunctSymbol_GotoStartOfLine_CR_U13
S:  Evolvix_Punctuation_Symbol_Goto_the_Start_of_the_Same_Line_CR_U13
T:  Evolvix_Punctuation_Symbol_GotoStartOfSameLine_Unicode_CARRIAGE_RETURN_CR_Brief_CR_U13


//  Shift Out  (away with the blackribbon, so the following text is red)  =  X-On
//  Shift_Out_X_On reinterpreted in Evolvix as "Default Emphasis On" for following Text (see in Evolvix: XYZ!!) 
//  See http://en.wikipedia.org/wiki/Shift_Out_and_Shift_In_characters
B1: EmOn_SO
B2: EmOn_SO_U14
B3:      SO_U14
E:  PunctSymbol_EmphasisOn_SO_U14
S:  Evolvix_Punctuation_Symbol_Default_Emphasis_On_SO_U14
T:  Evolvix_Punctuation_Symbol_Default_Highlighting_Start_X_on_ShiftOut_Unicode_SHIFT_OUT_Brief_SO_U14

//  Shift In  (put back in the blackribbon, away with the red, so the following text is black)  =  X-Off
//  Shift_In_X_Off reinterpreted in Evolvix as "Default Emphasis Off" for following Text (see in Evolvix: XYZ!!)
B1: EmOff_SI 
B2: EmOff_SI_U15
B3:       SI_U15
E:  PunctSymbol_EmphasisOff_SI_U15
S:  Evolvix_Punctuation_Symbol_Default_Emphasis_Off_SI_U15
T:  Evolvix_Punctuation_Symbol_Default_Highlighting_End_X_off_ShiftIn_Unicode_SHIFT_OUT_Brief_SI_U15


//  Experimental Semantics for transmitting raw data in Evolvix:
//  see http://en.wikipedia.org/wiki/Data_Link_Escape#DLE
//  Cause the following 8bit-bytes to be interpreted as raw data, not as control codes or graphic characters etc
//  To Return to normal usage in Evolvix we MUST specify how many bytes will follow.
//  This MUST be done as follows using TWO DLE characters that encapsulate an integer in ascii digits (Max size limited by Quest)
//     DLE239DLErawByteSequence...for239moreBytes ..... at the end of the precise number of bytes repeat:DLE239DLE
//  The encapsulation provided above allows a controllable length specification (See Boxes in Grammars...)
B1: DataLinkEscape_DLE 
B2: DataLinkEscape_DLE_U16
B3:                DLE_U16
E:  PunctSymbol_DataLinkEscape_DLE_U16
S:  Evolvix_Punctuation_Symbol_DataLinkEscape_RawDataBoxSizeMarker_DLE_U16
T:  Evolvix_Punctuation_Symbol_DataLinkEscape_RawDataBoxSizeMarker_Unicode_DATA_LINK_ESCAPE_Brief_DLE_U16




//  Recommended: Following the most common interpretation of DC1 as XON
//  DC1 XON  = Resume Transmission = Continue after SoftInterrupt = Continue
B1: Continue_DC1
B2: Continue_DC1_XON_U17
B3:          DC1_XON_U17
E:  PunctSymbol_Continue_After_Pause_DC1_XON_U17
S:  Evolvix_Punctuation_Symbol_Continue_After_Pause_or_Resume_Transmission_DC1_XON_U17
T:  Evolvix_Punctuation_Symbol_Continue_After_Pause_or_Resume_Transmission_Unicode_DEVICE_CONTROL_ONE_Brief_DC1_XON_U17



//  Experimental in Evolvix:
//  DC2 Reset and Start from Beginning = Start
B1: Start_DC2
B2: Start_DC2_ON_U18
B3:       DC2_ON_U18
E:  PunctSymbol_Start_FromBeginning_DC2_ON_U18
S:  Evolvix_Punctuation_Symbol_Reset_and_Start_FromBeginning_DC2_ON_U18
T:  Evolvix_Punctuation_Symbol_Reset_and_Start_FromBeginning_DEVICE_CONTROL_TWO_Brief_DC2_ON_U18



//  Recommended: Following the most common interpretation of DC3 as XOFF
//  DC3 XOFF = Pause Transmission = SoftInterrupt = Interrupt with a view to continue = Pause
B1: Pause_DC3
B2: Pause_DC3_XOFF_U19
B3:       DC3_XOFF_U19
E:  PunctSymbol_Pause_And_PlanToContinue_DC3_XOFF_U19
S:  Evolvix_Punctuation_Symbol_Pause_Transmission_or_Work_And_PlanToContinue_DC3_XOFF_U19
T:  Evolvix_Punctuation_Symbol_Pause_Transmission_or_Work_And_PlanToContinue_Unicode_DEVICE_CONTROL_THREE_Brief_DC3_XOFF_U19



//  Experimental in Evolvix:
//  DC4 HardInterrupt = Interrupt Terminally and Report Intermediate Results = Stop
B1: Stop_DC4
B2: Stop_DC4_ON_U20
B3:      DC4_ON_U20
E:  PunctSymbol_HardInterrupt_DC4_ON_U20
S:  Evolvix_Punctuation_Symbol_Interrupt_Terminally_and_Report_Intermediate_Results_DC4_ON_U20
T:  Evolvix_Punctuation_Symbol_Interrupt_Terminally_and_Report_Intermediate_Results_DEVICE_CONTROL_FOUR_Brief_DC4_ON_U20



//  ASCII Negative Acknowledgment pairs with Positive Acknowledgment to give
//     Yes - No    or  Data is OK  - KO    or    Agree - Disagree   ....(could be Keywords)
//  As one of two answers to a previous Enquire_ENQ_U5 Question. Do Not Use For True-False encoding
B1: No_NAK 
B2: No_NAK_U21
B3:    NAK_U21
E:  PunctSymbol_No_KO_Disagree_NAK_U21
S:  Evolvix_Punctuation_Symbol_No_KO_Disagree_Negative_Acknowledgment_NAK_U21
T:  Evolvix_Punctuation_Symbol_No_KO_Disagree_Negative_Acknowledgment_Unicode_NEGATIVE_ACKNOWLEDGE_Brief_NAK_U21



//  SynchronousIdle  Experimental Evolvix Semantics:  I'm Ready to accept New WorkUnits
//  see also: http://en.wikipedia.org/wiki/Synchronous_idle
B1: Idle_SYN 
B2: Idle_SYN_U22
B3:      SYN_U22
E:  PunctSymbol_SynchronousIdle_SYN_U22
S:  Evolvix_Punctuation_Symbol_SynchronousIdle_And_ReadyTo_Accept_NewWorkUnits_SYN_U22
T:  Evolvix_Punctuation_Symbol_SynchronousIdle_And_ReadyTo_Accept_NewWorkUnits_Unicode_SYNCHRONOUS_IDLE_Brief_SYN_U22



//  Experimental in Evolvix: End_Transmission_Block   if the end of transmission has no semantic meaning
//  Could be used to indicate that the end of an Expression_Message is not its real end and that the next will have more...
//  see http://en.wikipedia.org/wiki/End_Transmission_Block_character
B1: EndTransmitBlock_ETB 
B2: EndTransmitBlock_ETB_U23
B3:                  ETB_U23
E:  PunctSymbol_End_Transmission_Block_ETB_U23
S:  Evolvix_Punctuation_Symbol_End_Transmission_Block_ETB_U23
T:  Evolvix_Punctuation_Symbol_End_Transmission_Block_Unicode_END_OF_TRANSMISSION_BLOCK_Brief_ETB_U23




//  CAN is used to indicate that the data (or scheduled operation) with which it is associated are in error or are to be disregarded.
B1: Cancel_CAN 
B2: Cancel_CAN_U24
B3:        CAN_U24
E:  PunctSymbol_Cancel_CAN_U24
S:  Evolvix_Punctuation_Symbol_Cancel_Scheduled_Operation_Data_Is_Wrong_CAN_U24
T:  Evolvix_Punctuation_Symbol_Cancel_Scheduled_Operation_Data_Is_Wrong_Unicode_CANCEL_Brief_CAN_U24



//  End of Medium = No more space to store output/a recieved file/ result ...
//  Evolvix Semantics: Put this at the end of a file, if not everything could be written.
//  Medium is unspecified in Evolvix and defined by context:  it could be 
//  EIR file, the Protobuf part of a file, ... the buffer receiving a transmission, ... etc
//  See http://en.wikipedia.org/wiki/End_of_Medium#EM   
B1: ErrNoSpace_EM
B2: ErrNoSpace_EM_U25
B3:            EM_U25
E:  PunctSymbol_Error_No_Space_for_Writing_EM_U25
S:  Evolvix_Punctuation_Symbol_Error_No_Space_for_Writing_EM_U25
T:  Evolvix_Punctuation_Symbol_Error_No_Space_for_Writing_Unicode_END_OF_MEDIUM_Brief_EM_U25





//  Lots of different uses : see:  http://en.wikipedia.org/wiki/Substitute_character
26	032	1A	00011010	SUB	&#026;	 	Substitute
    PunctSymbol_SOH_StartOfHeading_U1
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3





27	033	1B	00011011	ESC	&#027;	 	Escape
    PunctSymbol_SOH_StartOfHeading_U1
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


28	034	1C	00011100	 FS	&#028;	 	File Separator
    PunctSymbol_SOH_StartOfHeading_U1
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


29	035	1D	00011101	 GS	&#029;	 	Group Separator
    PunctSymbol_SOH_StartOfHeading_U1
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


30	036	1E	00011110	 RS	&#030;	 	Record Separator
    PunctSymbol_SOH_StartOfHeading_U1
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


31	037	1F	00011111	 US	&#031;	 	Unit Separator
    PunctSymbol_SOH_StartOfHeading_U1
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3









    PunctSymbol_SOH_StartOfHeading_U1

32	040	20	00100000	 	&#32;	 	Space
    PunctSymbol_Space_BreakPunctSequence_U32           
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


33	041	21	00100001	!	&#33;	 	Exclamation mark
    PunctSymbol_ExclamationMark_InfoOrComment_U33           !
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


34	042	22	00100010	"	&#34;	&quot;	Double quotes (or speech marks)
    PunctSymbol_QuoteDouble_TextStartEndMark_U34           "
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


35	043	23	00100011	#	&#35;	 	Number
    PunctSymbol_Hash_LinkReference_U35           #
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


36	044	24	00100100	$	&#36;	 	Dollar
    PunctSymbol_Dollar_TryCostLimit_U36           $
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


37	045	25	00100101	%	&#37;	 	Procenttecken
    PunctSymbol_Percent_VirtualMachineMetaInfo_U37   %
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


38	046	26	00100110	&	&#38;	&amp;	Ampersand
    PunctSymbol_AND_Modifier_U38                          &  
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


39	047	27	00100111	'	&#39;	 	Single quote
    PunctSymbol_QuoteSingle_TextStartEndMark_U39         '
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


40	050	28	00101000	(	&#40;	 	Open parenthesis (or open bracket)
    PunctSymbol_BracketRoundOpen_CodeBlockBeginScopeOpen_U40
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


41	051	29	00101001	)	&#41;	 	Close parenthesis (or close bracket)
    PunctSymbol_BracketRoundClose_CodeBlockEndScopeOpen_U40
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


42	052	2A	00101010	*	&#42;	 	Asterisk
    PunctSymbol_Star_Multiply_Product_Repeat_0orMore_Wildcard_AnyOrder_U42
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


43	053	2B	00101011	+	&#43;	 	Plus
    PunctSymbol_Plus_Addition_Sum_Positive_1orMore_AlternateOptions_Stimulating_ZoomIn_U43
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


44	054	2C	00101100	,	&#44;	 	Comma
    PunctSymbol_Comma_ListElementSeparator_U44
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


45	055	2D	00101101	-	&#45;	 	Hyphen
    PunctSymbol_Hyphen_Minus_Sum_Negative_Inhibiting_ZoomOut_U45
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


B1: Item_DOT 
B2: Item_DOT_U46
B3:      DOT_U46
E:  PunctSymbol_DotNameOfItem_DOT_U46
S:  Evolvix_Punctuation_Symbol_DotNamePointingToContentOfItem_or_FullStop_DOT_U46
T:  Evolvix_Punctuation_Symbol_DotNamePointingToContentOfItem_or_FullStop_Unicode_FULL_STOP_Brief_DOT_U46



47	057	2F	00101111	/	&#47;	 	Slash or divide
    PunctSymbol_Slash_Divide_Product_PathElementSeparator_U47
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


    PunctSymbol_Digit0to9_PositiveInteger_UserIndex__U48to57
48	060	30	00110000	0	&#48;	 	Zero
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

49	061	31	00110001	1	&#49;	 	One
50	062	32	00110010	2	&#50;	 	Two
51	063	33	00110011	3	&#51;	 	Three
52	064	34	00110100	4	&#52;	 	Four
53	065	35	00110101	5	&#53;	 	Five
54	066	36	00110110	6	&#54;	 	Six
55	067	37	00110111	7	&#55;	 	Seven
56	070	38	00111000	8	&#56;	 	Eight
57	071	39	00111001	9	&#57;	 	Nine
 

58	072	3A	00111010	:	&#58;	 	Colon
    PunctSymbol_Colon_TypeName_U58
    PunctSymbol_Colon_TypeOfThisNameAppliesAlso_U58
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


59	073	3B	00111011	;	&#59;	 	Semicolon
    PunctSymbol_Semicolon_SeparatorSentenceSection_U59   //;1; Heading ;1; ;2; ...
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


60	074	3C	00111100	<	&#60;	&lt;	Less than (or open angled bracket)
    PunctSymbol_LessThan_RelationComparison_U60
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


61	075	3D	00111101	=	&#61;	 	Equals
    PunctSymbol_Equals_RelationComparisonEquals_U61
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


62	076	3E	00111110	>	&#62;	&gt;	Greater than (or close angled bracket)
    PunctSymbol_GreaterThan_RelationComparison_U62
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


63	077	3F	00111111	?	&#63;	 	Question mark
    PunctSymbol_QuestionMark_TestSemanticStateLogic_U63
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


64	100	40	01000000	@	&#64;	 	At symbol
    PunctSymbol_AtSymbol_ContextInGraphOrSpaceOrTime_U64
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3




    PunctSymbol_UpperCase_A_to_Z_KeywordIfLeading_Identifier__U65to90

65	101	41	01000001	A	&#65;	 	Uppercase A
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

66	102	42	01000010	B	&#66;	 	Uppercase B
67	103	43	01000011	C	&#67;	 	Uppercase C
68	104	44	01000100	D	&#68;	 	Uppercase D
69	105	45	01000101	E	&#69;	 	Uppercase E
70	106	46	01000110	F	&#70;	 	Uppercase F
71	107	47	01000111	G	&#71;	 	Uppercase G
72	110	48	01001000	H	&#72;	 	Uppercase H
73	111	49	01001001	I	&#73;	 	Uppercase I
74	112	4A	01001010	J	&#74;	 	Uppercase J
75	113	4B	01001011	K	&#75;	 	Uppercase K
76	114	4C	01001100	L	&#76;	 	Uppercase L
77	115	4D	01001101	M	&#77;	 	Uppercase M
78	116	4E	01001110	N	&#78;	 	Uppercase N
79	117	4F	01001111	O	&#79;	 	Uppercase O
80	120	50	01010000	P	&#80;	 	Uppercase P
81	121	51	01010001	Q	&#81;	 	Uppercase Q
82	122	52	01010010	R	&#82;	 	Uppercase R
83	123	53	01010011	S	&#83;	 	Uppercase S
84	124	54	01010100	T	&#84;	 	Uppercase T
85	125	55	01010101	U	&#85;	 	Uppercase U
86	126	56	01010110	V	&#86;	 	Uppercase V
87	127	57	01010111	W	&#87;	 	Uppercase W
88	130	58	01011000	X	&#88;	 	Uppercase X
89	131	59	01011001	Y	&#89;	 	Uppercase Y
90	132	5A	01011010	Z	&#90;	 	Uppercase Z


91	133	5B	01011011	[	&#91;	 	Opening bracket
    PunctSymbol_BracketSquareOpen_CodeBlockBeginScopeOpen_U91
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


92	134	5C	01011100	\	&#92;	 	Backslash
    PunctSymbol_Backslash_SelectLanguageDialectEncoding_U92
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


93	135	5D	01011101	]	&#93;	 	Closing bracket
    PunctSymbol_BracketSquareClose_CodeBlockEnd_U93
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


94	136	5E	01011110	^	&#94;	 	Caret - circumflex
    PunctSymbol_Caret_Exponent_Power_U94
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


95	137	5F	01011111	_	&#95;	 	Underscore
    PunctSymbol_Underscore_Tags_U95
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


96	140	60	01100000	`	&#96;	 	Grave accent
    PunctSymbol_AccentGrave_ReportBeginEnd_U96
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3




    

PunctSymbol_UpperCase_a_to_z_KeywordIfLeading_Identifier__U97to122

97	141	61	01100001	a	&#97;	 	Lowercase a
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3

98	142	62	01100010	b	&#98;	 	Lowercase b
99	143	63	01100011	c	&#99;	 	Lowercase c
100	144	64	01100100	d	&#100;	 	Lowercase d
101	145	65	01100101	e	&#101;	 	Lowercase e
102	146	66	01100110	f	&#102;	 	Lowercase f
103	147	67	01100111	g	&#103;	 	Lowercase g
104	150	68	01101000	h	&#104;	 	Lowercase h
105	151	69	01101001	i	&#105;	 	Lowercase i
106	152	6A	01101010	j	&#106;	 	Lowercase j
107	153	6B	01101011	k	&#107;	 	Lowercase k
108	154	6C	01101100	l	&#108;	 	Lowercase l
109	155	6D	01101101	m	&#109;	 	Lowercase m
110	156	6E	01101110	n	&#110;	 	Lowercase n
111	157	6F	01101111	o	&#111;	 	Lowercase o
112	160	70	01110000	p	&#112;	 	Lowercase p
113	161	71	01110001	q	&#113;	 	Lowercase q
114	162	72	01110010	r	&#114;	 	Lowercase r
115	163	73	01110011	s	&#115;	 	Lowercase s
116	164	74	01110100	t	&#116;	 	Lowercase t
117	165	75	01110101	u	&#117;	 	Lowercase u
118	166	76	01110110	v	&#118;	 	Lowercase v
119	167	77	01110111	w	&#119;	 	Lowercase w
120	170	78	01111000	x	&#120;	 	Lowercase x
121	171	79	01111001	y	&#121;	 	Lowercase y
122	172	7A	01111010	z	&#122;	 	Lowercase z


123	173	7B	01111011	{	&#123;	 	Opening brace
    PunctSymbol_BracketCurlyOpen_CodeBlockBeginScopeClosed_U123
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


124	174	7C	01111100	|	&#124;	 	Vertical bar
    PunctSymbol_VerticalBar_SelectAllElementsSuchThatConditionHolds_U124
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


125	175	7D	01111101	}	&#125;	 	Closing brace
    PunctSymbol_BracketCurlyOpen_CodeBlockBeginScopeClosed_U125
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3


126	176	7E	01111110	~	&#126;	 	Equivalency sign - tilde
    PunctSymbol_Tilde_UncertaintyApproximationProbabilityProofKnowledge_U126
B1: Null_NUL 
B2: Null_NUL_U0
B3:      NUL_U0
E:  PunctSymbol_ ExplicitName _ Append_B3
S:  Evolvix_Punctuation_Symbol_ SpeakingName _ Append_B3
T:  Evolvix_Punctuation_Symbol_ TechnicalEvolvixName _Unicode_ UNICODE_NAME_IN_CAPS _Brief_ Append_B3





//  Experimental Semantics: See  DelPrev_BS_U8  for details.
//  Experimental Decision:   Reinterpret  DEL DelNext in Evolvix (go with PC DelKey vs VT100 terminals...).
//     See http://en.wikipedia.org/wiki/Delete_key and  http://en.wikipedia.org/wiki/C0_and_C1_control_codes
B1: DelNext_DEL 
B2: DelNext_DEL_U127
B3:         DEL_U127
E:  PunctSymbol_DeleteNextSymbol_DEL_U127
S:  Evolvix_Punctuation_Symbol_DeleteNextSymbol_And_ShiftRestOfLine_ToLeftBy1Char_DEL_U127
T:  Evolvix_Punctuation_Symbol_DeleteNextSymbol_And_ShiftRestOfLine_ToLeftBy1Char_Unicode_DELETE_Brief_DEL_U127


 













Punctuation Symbol Keywords for Control Characters --- TODO in Future
================================================================================

TODO: Develop this later.

Consider make the following Key words, so 
report ( text1 + text2 + SOH + Text3 + Text4 + ETX + ....) 
generates the sequence with the corresponding controls. 
Careful with NULL in C strings...             

The semantics of some of the ASCII or UNICODE controls is quite interesting:

See this list at beginning of UniCode Defs:
 - UniCode 7.0  http://www.unicode.org/charts/PDF/U0000.pdf   or
   http://www.unicode.org/Public/7.0.0/ucd/UnicodeData.txt
 - http://en.wikipedia.org/wiki/ASCII


0000;<control>;Cc;0;BN;;;;;N;NULL;;;;
0001;<control>;Cc;0;BN;;;;;N;START OF HEADING;;;;
0002;<control>;Cc;0;BN;;;;;N;START OF TEXT;;;;
0003;<control>;Cc;0;BN;;;;;N;END OF TEXT;;;;
0004;<control>;Cc;0;BN;;;;;N;END OF TRANSMISSION;;;;
0005;<control>;Cc;0;BN;;;;;N;ENQUIRY;;;;
0006;<control>;Cc;0;BN;;;;;N;ACKNOWLEDGE;;;;
0007;<control>;Cc;0;BN;;;;;N;BELL;;;;
0008;<control>;Cc;0;BN;;;;;N;BACKSPACE;;;;
0009;<control>;Cc;0;S;;;;;N;CHARACTER TABULATION;;;;
000A;<control>;Cc;0;B;;;;;N;LINE FEED (LF);;;;
000B;<control>;Cc;0;S;;;;;N;LINE TABULATION;;;;
000C;<control>;Cc;0;WS;;;;;N;FORM FEED (FF);;;;
000D;<control>;Cc;0;B;;;;;N;CARRIAGE RETURN (CR);;;;
000E;<control>;Cc;0;BN;;;;;N;SHIFT OUT;;;;
000F;<control>;Cc;0;BN;;;;;N;SHIFT IN;;;;
0010;<control>;Cc;0;BN;;;;;N;DATA LINK ESCAPE;;;;
0011;<control>;Cc;0;BN;;;;;N;DEVICE CONTROL ONE;;;;
0012;<control>;Cc;0;BN;;;;;N;DEVICE CONTROL TWO;;;;
0013;<control>;Cc;0;BN;;;;;N;DEVICE CONTROL THREE;;;;
0014;<control>;Cc;0;BN;;;;;N;DEVICE CONTROL FOUR;;;;
0015;<control>;Cc;0;BN;;;;;N;NEGATIVE ACKNOWLEDGE;;;;
0016;<control>;Cc;0;BN;;;;;N;SYNCHRONOUS IDLE;;;;
0017;<control>;Cc;0;BN;;;;;N;END OF TRANSMISSION BLOCK;;;;
0018;<control>;Cc;0;BN;;;;;N;CANCEL;;;;
0019;<control>;Cc;0;BN;;;;;N;END OF MEDIUM;;;;
001A;<control>;Cc;0;BN;;;;;N;SUBSTITUTE;;;;
001B;<control>;Cc;0;BN;;;;;N;ESCAPE;;;;
001C;<control>;Cc;0;B;;;;;N;INFORMATION SEPARATOR FOUR;;;;
001D;<control>;Cc;0;B;;;;;N;INFORMATION SEPARATOR THREE;;;;
001E;<control>;Cc;0;B;;;;;N;INFORMATION SEPARATOR TWO;;;;
001F;<control>;Cc;0;S;;;;;N;INFORMATION SEPARATOR ONE;;;;
0020;SPACE;Zs;0;WS;;;;;N;;;;;
0021;EXCLAMATION MARK;Po;0;ON;;;;;N;;;;;
0022;QUOTATION MARK;Po;0;ON;;;;;N;;;;;
0023;NUMBER SIGN;Po;0;ET;;;;;N;;;;;
0024;DOLLAR SIGN;Sc;0;ET;;;;;N;;;;;
0025;PERCENT SIGN;Po;0;ET;;;;;N;;;;;
0026;AMPERSAND;Po;0;ON;;;;;N;;;;;
0027;APOSTROPHE;Po;0;ON;;;;;N;APOSTROPHE-QUOTE;;;;
0028;LEFT PARENTHESIS;Ps;0;ON;;;;;Y;OPENING PARENTHESIS;;;;
0029;RIGHT PARENTHESIS;Pe;0;ON;;;;;Y;CLOSING PARENTHESIS;;;;
002A;ASTERISK;Po;0;ON;;;;;N;;;;;
002B;PLUS SIGN;Sm;0;ES;;;;;N;;;;;
002C;COMMA;Po;0;CS;;;;;N;;;;;
002D;HYPHEN-MINUS;Pd;0;ES;;;;;N;;;;;
002E;FULL STOP;Po;0;CS;;;;;N;PERIOD;;;;
002F;SOLIDUS;Po;0;CS;;;;;N;SLASH;;;;
0030;DIGIT ZERO;Nd;0;EN;;0;0;0;N;;;;;
0031;DIGIT ONE;Nd;0;EN;;1;1;1;N;;;;;
0032;DIGIT TWO;Nd;0;EN;;2;2;2;N;;;;;
0033;DIGIT THREE;Nd;0;EN;;3;3;3;N;;;;;
0034;DIGIT FOUR;Nd;0;EN;;4;4;4;N;;;;;
0035;DIGIT FIVE;Nd;0;EN;;5;5;5;N;;;;;
0036;DIGIT SIX;Nd;0;EN;;6;6;6;N;;;;;
0037;DIGIT SEVEN;Nd;0;EN;;7;7;7;N;;;;;
0038;DIGIT EIGHT;Nd;0;EN;;8;8;8;N;;;;;
0039;DIGIT NINE;Nd;0;EN;;9;9;9;N;;;;;
003A;COLON;Po;0;CS;;;;;N;;;;;
003B;SEMICOLON;Po;0;ON;;;;;N;;;;;
003C;LESS-THAN SIGN;Sm;0;ON;;;;;Y;;;;;
003D;EQUALS SIGN;Sm;0;ON;;;;;N;;;;;
003E;GREATER-THAN SIGN;Sm;0;ON;;;;;Y;;;;;
003F;QUESTION MARK;Po;0;ON;;;;;N;;;;;
0040;COMMERCIAL AT;Po;0;ON;;;;;N;;;;;

005B;LEFT SQUARE BRACKET;Ps;0;ON;;;;;Y;OPENING SQUARE BRACKET;;;;
005C;REVERSE SOLIDUS;Po;0;ON;;;;;N;BACKSLASH;;;;
005D;RIGHT SQUARE BRACKET;Pe;0;ON;;;;;Y;CLOSING SQUARE BRACKET;;;;
005E;CIRCUMFLEX ACCENT;Sk;0;ON;;;;;N;SPACING CIRCUMFLEX;;;;
005F;LOW LINE;Pc;0;ON;;;;;N;SPACING UNDERSCORE;;;;
0060;GRAVE ACCENT;Sk;0;ON;;;;;N;SPACING GRAVE;;;;

007B;LEFT CURLY BRACKET;Ps;0;ON;;;;;Y;OPENING CURLY BRACKET;;;;
007C;VERTICAL LINE;Sm;0;ON;;;;;N;VERTICAL BAR;;;;
007D;RIGHT CURLY BRACKET;Pe;0;ON;;;;;Y;CLOSING CURLY BRACKET;;;;
007E;TILDE;Sm;0;ON;;;;;N;;;;;
007F;<control>;Cc;0;BN;;;;;N;DELETE;;;;
0080;<control>;Cc;0;BN;;;;;N;;;;;
0081;<control>;Cc;0;BN;;;;;N;;;;;
0082;<control>;Cc;0;BN;;;;;N;BREAK PERMITTED HERE;;;;
0083;<control>;Cc;0;BN;;;;;N;NO BREAK HERE;;;;
0084;<control>;Cc;0;BN;;;;;N;;;;;
0085;<control>;Cc;0;B;;;;;N;NEXT LINE (NEL);;;;
0086;<control>;Cc;0;BN;;;;;N;START OF SELECTED AREA;;;;
0087;<control>;Cc;0;BN;;;;;N;END OF SELECTED AREA;;;;
0088;<control>;Cc;0;BN;;;;;N;CHARACTER TABULATION SET;;;;
0089;<control>;Cc;0;BN;;;;;N;CHARACTER TABULATION WITH JUSTIFICATION;;;;
008A;<control>;Cc;0;BN;;;;;N;LINE TABULATION SET;;;;
008B;<control>;Cc;0;BN;;;;;N;PARTIAL LINE FORWARD;;;;
008C;<control>;Cc;0;BN;;;;;N;PARTIAL LINE BACKWARD;;;;
008D;<control>;Cc;0;BN;;;;;N;REVERSE LINE FEED;;;;
008E;<control>;Cc;0;BN;;;;;N;SINGLE SHIFT TWO;;;;
008F;<control>;Cc;0;BN;;;;;N;SINGLE SHIFT THREE;;;;
0090;<control>;Cc;0;BN;;;;;N;DEVICE CONTROL STRING;;;;
0091;<control>;Cc;0;BN;;;;;N;PRIVATE USE ONE;;;;
0092;<control>;Cc;0;BN;;;;;N;PRIVATE USE TWO;;;;
0093;<control>;Cc;0;BN;;;;;N;SET TRANSMIT STATE;;;;
0094;<control>;Cc;0;BN;;;;;N;CANCEL CHARACTER;;;;
0095;<control>;Cc;0;BN;;;;;N;MESSAGE WAITING;;;;
0096;<control>;Cc;0;BN;;;;;N;START OF GUARDED AREA;;;;
0097;<control>;Cc;0;BN;;;;;N;END OF GUARDED AREA;;;;
0098;<control>;Cc;0;BN;;;;;N;START OF STRING;;;;
0099;<control>;Cc;0;BN;;;;;N;;;;;
009A;<control>;Cc;0;BN;;;;;N;SINGLE CHARACTER INTRODUCER;;;;
009B;<control>;Cc;0;BN;;;;;N;CONTROL SEQUENCE INTRODUCER;;;;
009C;<control>;Cc;0;BN;;;;;N;STRING TERMINATOR;;;;
009D;<control>;Cc;0;BN;;;;;N;OPERATING SYSTEM COMMAND;;;;
009E;<control>;Cc;0;BN;;;;;N;PRIVACY MESSAGE;;;;
009F;<control>;Cc;0;BN;;;;;N;APPLICATION PROGRAM COMMAND;;;;
00A0;NO-BREAK SPACE;Zs;0;CS;<noBreak> 0020;;;;N;NON-BREAKING SPACE;;;;
00A1;INVERTED EXCLAMATION MARK;Po;0;ON;;;;;N;;;;;
00A2;CENT SIGN;Sc;0;ET;;;;;N;;;;;
00A3;POUND SIGN;Sc;0;ET;;;;;N;;;;;
00A4;CURRENCY SIGN;Sc;0;ET;;;;;N;;;;;
00A5;YEN SIGN;Sc;0;ET;;;;;N;;;;;
00A6;BROKEN BAR;So;0;ON;;;;;N;BROKEN VERTICAL BAR;;;;
00A7;SECTION SIGN;Po;0;ON;;;;;N;;;;;
00A8;DIAERESIS;Sk;0;ON;<compat> 0020 0308;;;;N;SPACING DIAERESIS;;;;
00A9;COPYRIGHT SIGN;So;0;ON;;;;;N;;;;;
00AA;FEMININE ORDINAL INDICATOR;Lo;0;L;<super> 0061;;;;N;;;;;
00AB;LEFT-POINTING DOUBLE ANGLE QUOTATION MARK;Pi;0;ON;;;;;Y;LEFT POINTING GUILLEMET;;;;
00AC;NOT SIGN;Sm;0;ON;;;;;N;;;;;
00AD;SOFT HYPHEN;Cf;0;BN;;;;;N;;;;;
00AE;REGISTERED SIGN;So;0;ON;;;;;N;REGISTERED TRADE MARK SIGN;;;;
00AF;MACRON;Sk;0;ON;<compat> 0020 0304;;;;N;SPACING MACRON;;;;
00B0;DEGREE SIGN;So;0;ET;;;;;N;;;;;
00B1;PLUS-MINUS SIGN;Sm;0;ET;;;;;N;PLUS-OR-MINUS SIGN;;;;
00B2;SUPERSCRIPT TWO;No;0;EN;<super> 0032;;2;2;N;SUPERSCRIPT DIGIT TWO;;;;
00B3;SUPERSCRIPT THREE;No;0;EN;<super> 0033;;3;3;N;SUPERSCRIPT DIGIT THREE;;;;
00B4;ACUTE ACCENT;Sk;0;ON;<compat> 0020 0301;;;;N;SPACING ACUTE;;;;
00B5;MICRO SIGN;Ll;0;L;<compat> 03BC;;;;N;;;039C;;039C
00B6;PILCROW SIGN;Po;0;ON;;;;;N;PARAGRAPH SIGN;;;;
00B7;MIDDLE DOT;Po;0;ON;;;;;N;;;;;
00B8;CEDILLA;Sk;0;ON;<compat> 0020 0327;;;;N;SPACING CEDILLA;;;;
00B9;SUPERSCRIPT ONE;No;0;EN;<super> 0031;;1;1;N;SUPERSCRIPT DIGIT ONE;;;;
00BC;VULGAR FRACTION ONE QUARTER;No;0;ON;<fraction> 0031 2044 0034;;;1/4;N;FRACTION ONE QUARTER;;;;
00BD;VULGAR FRACTION ONE HALF;No;0;ON;<fraction> 0031 2044 0032;;;1/2;N;FRACTION ONE HALF;;;;
00BE;VULGAR FRACTION THREE QUARTERS;No;0;ON;<fraction> 0033 2044 0034;;;3/4;N;FRACTION THREE QUARTERS;;;;
00BF;INVERTED QUESTION MARK;Po;0;ON;;;;;N;;;;;









