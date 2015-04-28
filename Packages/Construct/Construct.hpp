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
//#include "Node.hpp"
#include "ConstructInternalNode.hpp"
#include "ConstructLeafNode.hpp"
#include "ConstructInternalTextNode.hpp"

class Node;
class ConstructInternalNode;
class ConstructLeafNode;

typedef std::shared_ptr<Node> Node_ptr;

typedef std::uint8_t KeyType;
typedef std::uint32_t KeyLenType;

enum TYPES { String, UInt32, Int32, UInt64, Int64, Float, Double };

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

	//TODO: expand the bitmap into bool or some other data type
	uint8_t BitMap;

	// Number of keys
	uint64_t NumberOfKeys;
	// Number of Values
	uint64_t NumberOfValues;
	// Construct Truth Function ID
	int64_t ConstructTruthFunction;
	// Number of ConstructInternalNodes
	uint64_t NumberOfConstructInternalNode;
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
    Node* RootNode;
    // Type of the Construct
    TYPES Type;
    
    Construct(TYPES Type);
    ~Construct();

    uint8_t FlipSign(uint8_t KeyByte);
	unsigned countZeros(uint16_t bitField);
	uintptr_t Insert(KeyType key[], KeyLenType keyLength, uintptr_t value);
	uintptr_t Search(KeyType key[], KeyLenType keyLen);
	uintptr_t GetFirstElement();
	uintptr_t GetLastElement();
	uintptr_t GetNextElement();
	uintptr_t GetPrevElement();

	//uintptr_t Delete(uint8_t key[], uint32_t keyLen);
	//void PrintStatistics();
protected:
	uintptr_t _insert(Node** node_ptr, KeyType key[], KeyLenType keyLength, size_t depth, uintptr_t value, bool &isPresent_ptr);
private:
	Node* firstElement;
	Node* lastElement;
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
