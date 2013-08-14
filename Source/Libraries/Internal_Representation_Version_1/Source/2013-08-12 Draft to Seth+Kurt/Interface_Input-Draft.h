






////////// DRAFT INTERFACE /////////////








#include "Evolvix_Headers/Internal_Rep.hpp"

namespace EIR = Evolvix::Internal_Rep;
namespace EPB = Evolvix::Internal_Rep::Protobuf;



/////// Interface SubClasses??? or are all methods in the EIR class???? //////
    Potential subclasses:
        - Input         Any Add/Set methods
        - Output        Any Get/Search methods
        - Transform     Any Transform methods - read-transform-write.. (for all transformers!) uses in/out
        - Import        Any more complex import of other file formats (should that be other parsers?)
        - Export        Any complex coordinated exports from a quest
        - Save          
        - Load
    
    If these subclasses exist, they will 
        - all ONLY be accessible as part of an EIR object
        - all have a pointer to the EIR Protobuf object so they can access everything
          AND this pointer is initialized at Constructor time and never changed. 
        - not clear if that leads to clutter  (EIR.Input.Add_Item... vs EIR.Add_Item)
        
    If all are part of the big EIR class, 
        - will it be OK to have hundreds of methods in a class...?? eventually...
    


    Questions:
        - What is the better name for a local scope block:   
                Namespace  or  SymbolTableLocal  ? 
        - 
          



/////////////////   Input methods  ////


    Symbol_ID  Start_Item_Definition (
    
        Symbol_ID           Namespace_Parent , // The namespace in which this item is defined
        ItemCategory_ID     ItemCategory     , // selected by parser, specific for this Item
        String_Basic        UserIndex        , 
        String_Basic        UserIndex        
        
    )
        // 1. checks if item exists, if not, it makes a new one 
        //    (simple merges now, leave complicated merges to Transformer)
        // 2. return the newly generated / found Symbol_ID to enable quoting it back
        // 3. update Symbol in  EIR { Symbol*  Namespace_Current }
    ;  

    Symbol_ID  Start_Field_Definition (
    
        Symbol_ID           Namespace_Parent , // The namespace in which this item is defined
        FieldCategory_ID    FieldCategory    , // selected by parser, specific for this Field
        String_Basic        UserIndex        , 
        String_Basic        UserIndex        
        
    )
        // 1. checks if field exists, if not, it makes a new one 
        //    (simple merges now, leave complicated merges to Transformer)
        // 2. return the newly generated / found Symbol_ID to enable quoting it back
        // 3. update Symbol in  EIR { Symbol*  Namespace_Current }
    ;  



    /////// Add here more specific methods for adding more details to fields and items
    /////// Since there will be many Fields and many Items, there could be a large number
    /////// of methods here. 
    /////// 
    /////// Break it down into more specific units. e.g. by having:
    /////// 
    ///////     1 interface class for Item  general data
    ///////     1 interface class for Field general data
    ///////       
    ///////     // make separate classes for specifics of each category:
    
    ///////     1 interface class for specifics of ItemCategory Part
    ///////     1 interface class for specifics of ItemCategory Action
    ///////     ...
    ///////     1 interface class for specifics of FieldCategory Float64
    ///////     1 interface class for specifics of FieldCategory Expression
    ///////     1 interface class for specifics of FieldCategory Equation
    ///////     ...
    /////// 
    /////// Then the general input class will only have to deal with general stuff.





    Symbol_ID  End_Field_Definition (
        // maybe there is nothing more to add than signaling the end    
    )
        // 1. Do all cleanup etc that is needed at the end of a definition
        // 2. return the parental Symbol_ID to enable quoting it back
        // 3. update Symbol in  EIR { Symbol*  Namespace_Current } to parent
    ;  


    Symbol_ID  End_Item_Definition (
        // maybe there is nothing more to add than signaling the end    
    )
        // 1. Do all cleanup etc that is needed at the end of a definition
        // 2. return the parental Symbol_ID to enable quoting it back
        // 3. update Symbol in  EIR { Symbol*  Namespace_Current } to parent
    ;  



