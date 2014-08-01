******************************************************************************************
Issues resolved in this release of Evolvix
******************************************************************************************

    
    
Issues resolved in this release
------------------------------------------------------------------------------------------
    
1.  Resolved: TimeSeries can now use the  "Ignore above..." or "Ignore below..." syntax.

    Problem: The TimeSeries "Ignore" clause can lead to early stops.
    At the moment you cannot yet use the "Ignore above..." or "Ignore below..." clauses in 
    the TimeSeries statement with the deterministic simulator. This combination will lead
    to an early stop of the whole simulation, whenever any of the parts actually would be 
    crossing that boundary. 
    Internally, this is caused by a function analyzing 
    roots that is not yet implemented properly. 
    
2.  Resolved: The parser for TimeSeries can now handle comments inside of the TimeSeries syntax.

    Problem: Do not use comments of any type inside of the TimeSeries statement. 
    A known deficiency in the parser will handle some of these comments in the wrong way. 
    Thus, no convenient commenting out of single lines of the TimeSeries statement.  
    
