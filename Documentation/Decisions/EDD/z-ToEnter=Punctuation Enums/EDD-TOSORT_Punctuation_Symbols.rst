================================================================================
Evolvix Punctuation Symbols
================================================================================

Laurence Loewe


Filename : EDD-??????            
Version  : va0ra2ca0
Date     : 2014-07-16
Superseded by : None Supersedes: none  
Updated by: none Updates: none..... (see RFC)


Evolvix Punctuation Symbol Enum
===============================

All can be accessed via
\U10 for LineFeed , \\ for \ and \" for " and \' for '

// Do BEST Names version for these due to their importance:

enum Punct {
enum PunctSymbol {
enum Evolvix_Punctuation_Symbol {
enum Evolvix_Punctuation_Symbol_Semantics {


    Dot_Item
    PunctSymbol_Dot_ItemName_U46
    Punctuation_Symbol_Dot_ItemName_PointingTo_Content_U46
    Evolvix_Punctuation_Symbol_DOT_ItemName_PointingTo_Content_U46

    Null_NA
    PunctSymbol_Null_NotAvailable_U0
    Punctuation_Symbol_NULL_AbsentNonExistentNothing_U0   
    Evolvix_Punctuation_Symbol_NULL_AbsentNonExistentNothingIllegalNoOperation_U0

    SOH_StartHead
    PunctSymbol_SOH_StartOfHeading_U1
    Punctuation_Symbol_NULL_TransmissionHeadingStarted_U1   
    Evolvix_Punctuation_Symbol_NULL_AbsentNonExistentNothingIllegal_U1


############ Consider make the following Key words, so I can encode them efficiently!!!!!!

Dec                     Symbol          Description context
1	001	01	00000001	SOH	&#001;	 	Start of Heading
    PunctSymbol_SOH_StartOfHeading_U1

2	002	02	00000010	STX	&#002;	 	Start of Text
    PunctSymbol_STX_StartOfText_U2

3	003	03	00000011	ETX	&#003;	 	End of Text
    PunctSymbol_ETX_EndOfText_U3

4	004	04	00000100	EOT	&#004;	 	End of Transmission
    PunctSymbol_EOT_EndOfTransmission_U4

5	005	05	00000101	ENQ	&#005;	 	Enquiry
    PunctSymbol_ENQ_StartOfHeading_U1

6	006	06	00000110	ACK	&#006;	 	Acknowledgment
    PunctSymbol_SOH_StartOfHeading_U1

7	007	07	00000111	BEL	&#007;	 	Bell
    PunctSymbol_SOH_StartOfHeading_U1

8	010	08	00001000	 BS	&#008;	 	Back Space
    PunctSymbol_SOH_StartOfHeading_U1

9	011	09	00001001	 HT	&#009;	 	Horizontal Tab
    PunctSymbol_SOH_StartOfHeading_U1

10	012	0A	00001010	 LF	&#010;	 	Line Feed
    PunctSymbol_SOH_StartOfHeading_U1

11	013	0B	00001011	 VT	&#011;	 	Vertical Tab
    PunctSymbol_SOH_StartOfHeading_U1

12	014	0C	00001100	 FF	&#012;	 	Form Feed
    PunctSymbol_SOH_StartOfHeading_U1

13	015	0D	00001101	 CR	&#013;	 	Carriage Return
    PunctSymbol_SOH_StartOfHeading_U1

14	016	0E	00001110	 SO	&#014;	 	Shift Out / X-On
    PunctSymbol_SOH_StartOfHeading_U1

15	017	0F	00001111	 SI	&#015;	 	Shift In / X-Off
    PunctSymbol_SOH_StartOfHeading_U1

16	020	10	00010000	DLE	&#016;	 	Data Line Escape
    PunctSymbol_SOH_StartOfHeading_U1

17	021	11	00010001	DC1	&#017;	 	Device Control 1 (oft. XON)
    PunctSymbol_SOH_StartOfHeading_U1

18	022	12	00010010	DC2	&#018;	 	Device Control 2
    PunctSymbol_SOH_StartOfHeading_U1

19	023	13	00010011	DC3	&#019;	 	Device Control 3 (oft. XOFF)
    PunctSymbol_SOH_StartOfHeading_U1

20	024	14	00010100	DC4	&#020;	 	Device Control 4
    PunctSymbol_SOH_StartOfHeading_U1

21	025	15	00010101	NAK	&#021;	 	Negative Acknowledgement
    PunctSymbol_SOH_StartOfHeading_U1

22	026	16	00010110	SYN	&#022;	 	Synchronous Idle
    PunctSymbol_SOH_StartOfHeading_U1

23	027	17	00010111	ETB	&#023;	 	End of Transmit Block
    PunctSymbol_SOH_StartOfHeading_U1

24	030	18	00011000	CAN	&#024;	 	Cancel
    PunctSymbol_SOH_StartOfHeading_U1

25	031	19	00011001	 EM	&#025;	 	End of Medium
    PunctSymbol_SOH_StartOfHeading_U1

26	032	1A	00011010	SUB	&#026;	 	Substitute
    PunctSymbol_SOH_StartOfHeading_U1

27	033	1B	00011011	ESC	&#027;	 	Escape
    PunctSymbol_SOH_StartOfHeading_U1

28	034	1C	00011100	 FS	&#028;	 	File Separator
    PunctSymbol_SOH_StartOfHeading_U1

29	035	1D	00011101	 GS	&#029;	 	Group Separator
    PunctSymbol_SOH_StartOfHeading_U1

30	036	1E	00011110	 RS	&#030;	 	Record Separator
    PunctSymbol_SOH_StartOfHeading_U1

31	037	1F	00011111	 US	&#031;	 	Unit Separator
    PunctSymbol_SOH_StartOfHeading_U1








    PunctSymbol_SOH_StartOfHeading_U1

32	040	20	00100000	 	&#32;	 	Space
    PunctSymbol_Space_BreakPunctSequence_U32           

33	041	21	00100001	!	&#33;	 	Exclamation mark
    PunctSymbol_ExclamationMark_InfoOrComment_U33           !

34	042	22	00100010	"	&#34;	&quot;	Double quotes (or speech marks)
    PunctSymbol_QuoteDouble_TextStartEndMark_U34           "

35	043	23	00100011	#	&#35;	 	Number
    PunctSymbol_Hash_LinkReference_U35           #

36	044	24	00100100	$	&#36;	 	Dollar
    PunctSymbol_Dollar_TryCostLimit_U36           $

37	045	25	00100101	%	&#37;	 	Procenttecken
    PunctSymbol_Percent_VirtualMachineMetaInfo_U37   %

38	046	26	00100110	&	&#38;	&amp;	Ampersand
    PunctSymbol_AND_Modifier_U38                          &  

39	047	27	00100111	'	&#39;	 	Single quote
    PunctSymbol_QuoteSingle_TextStartEndMark_U39         '

40	050	28	00101000	(	&#40;	 	Open parenthesis (or open bracket)
    PunctSymbol_BracketRoundOpen_CodeBlockBeginScopeOpen_U40

41	051	29	00101001	)	&#41;	 	Close parenthesis (or close bracket)
    PunctSymbol_BracketRoundClose_CodeBlockEndScopeOpen_U40

42	052	2A	00101010	*	&#42;	 	Asterisk
    PunctSymbol_Star_Multiply_Product_Repeat_0orMore_Wildcard_AnyOrder_U42

43	053	2B	00101011	+	&#43;	 	Plus
    PunctSymbol_Plus_Addition_Sum_Positive_1orMore_AlternateOptions_Stimulating_ZoomIn_U43

44	054	2C	00101100	,	&#44;	 	Comma
    PunctSymbol_Comma_ListElementSeparator_U44

45	055	2D	00101101	-	&#45;	 	Hyphen
    PunctSymbol_Hyphen_Minus_Sum_Negative_Inhibiting_ZoomOut_U45

46	056	2E	00101110	.	&#46;	 	Period, dot or full stop
    PunctSymbol_Dot_ItemName_U46

47	057	2F	00101111	/	&#47;	 	Slash or divide
    PunctSymbol_Slash_Divide_Product_PathElementSeparator_U47

    PunctSymbol_Digit0to9_PositiveInteger_UserIndex__U48to57
48	060	30	00110000	0	&#48;	 	Zero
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

59	073	3B	00111011	;	&#59;	 	Semicolon
    PunctSymbol_Semicolon_SeparatorSentenceSection_U59   //;1; Heading ;1; ;2; ...

60	074	3C	00111100	<	&#60;	&lt;	Less than (or open angled bracket)
    PunctSymbol_LessThan_RelationComparison_U60

61	075	3D	00111101	=	&#61;	 	Equals
    PunctSymbol_Equals_RelationComparisonEquals_U61

62	076	3E	00111110	>	&#62;	&gt;	Greater than (or close angled bracket)
    PunctSymbol_GreaterThan_RelationComparison_U62

63	077	3F	00111111	?	&#63;	 	Question mark
    PunctSymbol_QuestionMark_TestSemanticStateLogic_U63

64	100	40	01000000	@	&#64;	 	At symbol
    PunctSymbol_AtSymbol_ContextInGraphOrSpaceOrTime_U64



    PunctSymbol_UpperCase_A_to_Z_KeywordIfLeading_Identifier__U65to90

65	101	41	01000001	A	&#65;	 	Uppercase A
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

92	134	5C	01011100	\	&#92;	 	Backslash
    PunctSymbol_Backslash_SelectLanguageDialectEncoding_U92

93	135	5D	01011101	]	&#93;	 	Closing bracket
    PunctSymbol_BracketSquareClose_CodeBlockEnd_U93

94	136	5E	01011110	^	&#94;	 	Caret - circumflex
    PunctSymbol_Caret_Exponent_Power_U94

95	137	5F	01011111	_	&#95;	 	Underscore
    PunctSymbol_Underscore_Tags_U95

96	140	60	01100000	`	&#96;	 	Grave accent
    PunctSymbol_AccentGrave_ReportBeginEnd_U96



    

PunctSymbol_UpperCase_a_to_z_KeywordIfLeading_Identifier__U97to122

97	141	61	01100001	a	&#97;	 	Lowercase a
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

124	174	7C	01111100	|	&#124;	 	Vertical bar
    PunctSymbol_VerticalBar_SelectAllElementsSuchThatConditionHolds_U124

125	175	7D	01111101	}	&#125;	 	Closing brace
    PunctSymbol_BracketCurlyOpen_CodeBlockBeginScopeClosed_U125

126	176	7E	01111110	~	&#126;	 	Equivalency sign - tilde
    PunctSymbol_Tilde_UncertaintyApproximationProbabilityProofKnowledge_U126

127	177	7F	01111111		&#127;	 	Delete
    PunctSymbol_Delete_DeleteCharacterInString_U127





} // End Evolvix_Punctuation_Symbol

