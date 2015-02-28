/** Construct header defines the MACROS and debug information needed for the
 * class 
 */
#ifndef CONSTRUCT_HPP
#define CONSTRUCT_HPP
#include <iostream>
#include <memory>
#include <stdlib.h>
#include <string.h>
#include <cstdint>
#include <algorithm>
#include <emmintrin.h>
#include <vector>

#include "ConstructInternalNode.hpp"
#include "ConstructLeafNode.hpp"
#include "ConstructInternalTextNode.hpp"

// enumerated adaptive ConstructInternalNodes used in the Adaptive Radix Tree
// in the implementation of Constructs.
const uint8_t NodeType4     = 0;
const uint8_t NodeType16    = 1;
const uint8_t NodeType48    = 2;
const uint8_t NodeType256   = 3;
const uint8_t NodeTypeError = 255;

const uint8_t NodeSize4   = 4;
const uint8_t NodeSize16  = 16;
const uint8_t NodeSize48  = 48;
const uint8_t NodeSize256 = 256;
const uint8_t NodeSizeError = 0;

enum void {INCREMENT_NODE, DECREMENT_NODE, SAME_NODE};

class Construct{
public:
    // Construct header packs all the information about it. 
	// bitMap which is used to store the state of the Construct
	// bit 0 - Speed  = Access speed to this node: 
	//                  Design is optimized tp be one of:
	// 0 * Slow = Everything else that is not that urgent is kept away here.
	//     = Default
	//   * Fast (later) = Only the most important info;
	//                    keep small to save cache lines
	// bit 1 - Consistency = Original or CacheCopy
	// 0 * (nothing) = Original data
	//   * Cache  =  Cache copy that might be out of date as it is managed 
	//               by another machine (can update on request).
	// bit 2 - Permissions:
	// 0 = Default permission
	// 1 = Need to check (i.e. require key for every access)

	//TODO: expand the bitmap into bools or some other data type
	uint8_t BitMap;

	// Number of keys
	uint64_t NumberOfKeys;
	// Number of Values
	uint64_t NumberOfValues;
	// Construct Truth Function ID
	int64_t ConstructTruthFunction;
	// Number of ConstructInternalNode4
	uint64_t NumberOfConstructInternalNode4;
	// Number of ConstructInternalNode16
	uint64_t NumberOfConstructInternalNode16;
	// Number of ConstructInternalNode48
	uint64_t NumberOfConstructInternalNode48;
	// Number of ConstructInternalNode256
	uint64_t NumberOfConstructInternalNode256;
	// Number of ConstructInternalTextNode
	uint64_t NumberOfConstructInternalTextNode;
	// Number of ConstructLeafNode1
	uint64_t NumberOfConstructLeafNode1;
	// Number of ConstructLeafNode2
	uint64_t NumberOfConstructLeafNode2;
	// Number of ConstructLeafNode4
	uint64_t NumberOfConstructLeafNode4;
	// Number of ConstructLeafNode8
	uint64_t NumberOfConstructLeafNode8;
    // Root of the Construct
	//TODO: use a smart pointer instead, such as std::unique_ptr
    ConstructInternalNode* RootNode;
    
    Construct();

    uint8_t FlipSign(uint8_t KeyByte);
	unsigned countZeros(uint16_t bitField);
	uintptr_t Insert(uint8_t key[], uint32_t keyLength, uintptr_t value);
	uintptr_t Search(uint8_t key[], uint32_t keyLen);
	//uintptr_t Delete(uint8_t key[], uint32_t keyLen);
	void PrintStatistics();
};
enum PRINT_LEVELS {FATAL, WARN, INFO, DEBUG};

struct ELOG
{
	bool print = false;
	ELOG(PRINT_LEVELS level)
	{
		switch(level){
		    case FATAL:
			#ifdef FATAL
		    	print = true;
			#endif
		    	break;
		    case WARN:
			#ifdef WARN
		    	print = true;
			#endif
		    	break;
		    case INFO:
			#ifdef INFO
		    	print true;
			#endif
		    	break;
		    case DEBUG:
			#ifdef DEBUG
		    	print = true;
			#endif
		    	break;
		}
	};
  template< class T >
  ELOG &operator<<(T val)
  {
	  	if (print)
	  		std::cout<<val;
    	return *this;
  }
};

#endif // CONSTRUCT_HPP
