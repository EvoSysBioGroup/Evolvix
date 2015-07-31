// standard C++ library
#include <cassert>
#include <climits>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

// LLVM
#include <llvm/ExecutionEngine/ExecutionEngine.h>
#include <llvm/ExecutionEngine/GenericValue.h>
#include <llvm/ExecutionEngine/MCJIT.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/Support/TargetSelect.h>

using namespace llvm;
using namespace std;


// native C++ type used to represent Devolvix integers;
// can change this to use int32_t, int64_t, etc.
typedef int DevolvixIntegerType;


// implementations of built-in Devolvix functions
namespace builtin
{
    // simple built-in for demo purposes: print an integer
    static void print(DevolvixIntegerType value)
    {
        outs() << "*** inside execution engine, printing computed value: " << value << '\n';
    }
}


// convert a textual representation of an integer into Devolvix's
// native integer type
static DevolvixIntegerType parseInteger(const string &text)
{
    istringstream stream { text };
    DevolvixIntegerType result;
    stream >> result;
    assert(stream && stream.eof());
    return result;
}


// the main event: parse a Devolvix program, convert it into LLVM
// bitcode, then run that bitcode in an LLVM virtual machine

int main(int argc, char *argv[])
{
    // set up various LLVM singletons for the module we will build, the
    // virtual machine execution engine, etc.
    InitializeNativeTarget();
    LLVMContext& context { getGlobalContext() };
    IRBuilder<> builder { context };
    Module * const module { new Module { "devolvix", context } };
    const unique_ptr<ExecutionEngine> engine { EngineBuilder(module).create() };
    
    // construct a few standard types that we know we will use below
    enum { DevolvixIntegerBits = CHAR_BIT * sizeof(DevolvixIntegerType) };
    IntegerType * const intType { builder.getIntNTy(DevolvixIntegerBits) };
    Type * const voidType { builder.getVoidTy() };
    
    // declare (but do not define) a "print" function, and tell
    // execution engine where to find its real implementation
    FunctionType * const printFunctionType { FunctionType::get(voidType, { intType }, false) };
    Function * const printFunction { Function::Create(printFunctionType, Function::ExternalLinkage, "print", module) };
    engine->addGlobalMapping(printFunction, reinterpret_cast<void *>(builtin::print));
    
    // At this point, the standard Devolvix run-time environment is set
    // up, both in terms of declarations added to the module as well as
    // mappings registered with the execution engine.  Nothing done up
    // to this point is specific to the program we will be reading from
    // the command line; we've simply been establishing the standard
    // environment.  From this point forward, though, we start doing
    // things that are specific to the program we will be running.
    
    // parse Devolvix "program" straight out of the command line; real
    // implementation would be loading or building an AST here
    assert(argc == 4);
    const DevolvixIntegerType left { parseInteger(argv[1]) };
    const string operand { argv[2] };
    assert(operand == "+" || operand == "-");
    const DevolvixIntegerType right { parseInteger(argv[3]) };
    
    // create an empty "main" function into which we will generate code
    // for the Devolvix program to be run, and reset the builder to
    // point here for any code generation that follows
    FunctionType * const mainFunctionType { FunctionType::get(voidType, false) };
    Function * const mainFunction { Function::Create(mainFunctionType, Function::ExternalLinkage, "main", module) };
    BasicBlock * const body { BasicBlock::Create(context, "entry", mainFunction) };
    builder.SetInsertPoint(body);
    
    // create the two constants to manipulate, and then either an add or
    // a subtract instruction as the actual "program"; real
    // implementation would be *far* more complex here
    ConstantInt * const leftValue { builder.getIntN(DevolvixIntegerBits, left) };
    ConstantInt * const rightValue { builder.getIntN(DevolvixIntegerBits, right) };
    Value * const computedResult {
        operand == "+"
        ? builder.CreateAdd(leftValue, rightValue)
        : builder.CreateSub(leftValue, rightValue)
    };
    
    // remainder of code generation for the Devolvix program: print the
    // computed result, then return from Devolvix main function
    builder.CreateCall(printFunction, computedResult);
    builder.CreateRetVoid();
    
    // module is now complete, so show its contents for demo purposes
    static const string separator { '\n' + string(32, '-') + "\n\n" };
    outs() << "about to call " << mainFunction->getName() << "() in the following module:\n"
    << separator << *module << separator;
    
    // all the code is ready, so ... go do it!
    engine->runFunction(mainFunction, {});
    
    return 0;
}
