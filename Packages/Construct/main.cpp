#include <iostream>
#include "Construct.hpp"
#include <fstream>
#include "gtest/gtest.h"
#include <string>
#include <map>

using namespace std;

// Test Construct Insert
#ifdef ALLTESTS
TEST(ConstructInsert, String) {
	// To test the string insert in Construct
	Construct testConstruct;

	int len;
	ifstream file("words.txt", std::ifstream::in);
	ASSERT_TRUE(file.is_open());

	// now read the file to insert into Construct
	uintptr_t line = 1;
	string inLine;
	uintptr_t result;
	uint8_t* key_ptr;

	while(getline(file, inLine)) {
		key_ptr = (uint8_t*)inLine.c_str();
		// length + 1 is to include the NULL added at the end of the string.
		std::cout << "trying to insert " << key_ptr << " and value: " << line << std::endl;
		result = testConstruct.Insert(key_ptr, inLine.length()+1, (uintptr_t)line);
		ASSERT_EQ(nullptr, (void*)result);
		line++;
	}

	file.clear();
	// Seek to begining the file
	file.seekg(0, file.beg);
	// now search for each line
	line = 1;
	while(getline(file, inLine)) {
		key_ptr = (uint8_t *)inLine.c_str();
		//std::cout << "read from file " << key_ptr << "\n" ;
		result = testConstruct.Search(key_ptr, inLine.length()+1);
		//std::cout << "result: " << result << std::endl;
		ASSERT_EQ(line, result);
		line++;
	}

}

TEST(ConstructInsert, GetFirstElementAndLastElement) {
	Construct testConstruct;

		int len;
		ifstream file("words.txt", std::ifstream::in);
		ASSERT_TRUE(file.is_open());

		// now read the file to insert into Construct
		uintptr_t line = 1;
		string inLine;
		uintptr_t result;
		uint8_t* key_ptr;

		while(getline(file, inLine)) {
			key_ptr = (uint8_t*)inLine.c_str();
			// length + 1 is to include the NULL added at the end of the string.
			std::cout << "trying to insert " << key_ptr << " and value: " << line << std::endl;
			result = testConstruct.Insert(key_ptr, inLine.length()+1, (uintptr_t)line);
			ASSERT_EQ(nullptr, (void*)result);
			line++;
		}

		Node* first_element = testConstruct.GetFirstElement();
		std::cout << "first element value: " << first_element->GetValue() << "\n";
		ASSERT_EQ(1, first_element->GetValue());
		Node* last_element = testConstruct.GetLastElement();
		ASSERT_EQ(line-1, last_element->GetValue());

}

TEST(ConstructInsert, GetNextElement) {
	Construct testConstruct;

	std::string first ("first");
	uintptr_t firstValue = 1;
	std::cout << "trying to insert " << first << " and value: " << firstValue << std::endl;
	testConstruct.Insert((uint8_t*)first.c_str(), first.length() + 1, firstValue);
	std:string second ("second");
	uintptr_t secondValue = 2;
	std::cout << "trying to insert " << second << " and value: " << secondValue << std::endl;
	testConstruct.Insert((uint8_t*)second.c_str(), second.length() + 1, secondValue);
	std::string last ("last");
	uintptr_t lastValue = 5;
	std::cout << "trying to insert " << last << " and value: " << lastValue << std::endl;
	testConstruct.Insert((uint8_t*)last.c_str(), last.length() + 1, lastValue);
	std::string fourth ("lad");
	uintptr_t fourthValue = 4;
	std::cout << "trying to insert " << fourth << " and value: " << fourthValue << std::endl;
	testConstruct.Insert((uint8_t*)fourth.c_str(), fourth.length() + 1, fourthValue);
	std::string third ("lost");
	uintptr_t thirdValue = 3;
	std::cout << "trying to insert " << third << " and value: " << thirdValue << std::endl;
	testConstruct.Insert((uint8_t*)third.c_str(), third.length() + 1, thirdValue);


	Node* firstElement = testConstruct.GetFirstElement();
	std::cout << "firstElement Value: " << firstElement->GetValue() << std::endl;
	ASSERT_EQ(firstValue, firstElement->GetValue());
	std::cout << "-------------------------------------\n";
	Node* nextElt = firstElement->GetNextElement();
	ASSERT_EQ(fourthValue, nextElt->GetValue());
	std::cout << "-------------------------------------\n";
	nextElt = nextElt->GetNextElement();
	ASSERT_EQ(lastValue, nextElt->GetValue());
	std::cout << "-------------------------------------\n";
	nextElt = nextElt->GetNextElement();
	ASSERT_EQ(thirdValue, nextElt->GetValue());
	std::cout << "-------------------------------------\n";
	nextElt = nextElt->GetNextElement();
	ASSERT_EQ(secondValue, nextElt->GetValue());
	std::cout << "-------------------------------------\n";
}

#endif

TEST(ConstructIterate, NextElement) {
	// To test the string insert in Construct
	Construct testConstruct;
	std::map<std::string,uintptr_t> testMap;

	int len;
	ifstream file("words.txt", std::ifstream::in);
	ASSERT_TRUE(file.is_open());

	// now read the file to insert into Construct
	uintptr_t line = 1;
	string inLine;
	uintptr_t result;
	uint8_t* key_ptr;

	while(getline(file, inLine)) {
		key_ptr = (uint8_t*)inLine.c_str();
		// length + 1 is to include the NULL added at the end of the string.
		std::cout << "trying to insert " << key_ptr << " and value: " << line << std::endl;
		result = testConstruct.Insert(key_ptr, inLine.length()+1, (uintptr_t)line);
		ASSERT_EQ(nullptr, (void*)result);
		testMap[inLine] = (uintptr_t)line;
		line++;
	}

	Node* firstElement = testConstruct.GetFirstElement();
	uintptr_t value = firstElement->GetValue();
	Node* elt = firstElement;
	// now iterate the map to get the sorted elements
	for (std::map<std::string, uintptr_t>::iterator it = testMap.begin() ; it != testMap.end(); ++it ) {
		std::cout << "-------------------------------------------------------\n";
		std::cout << "checking for key: " << it->first << " got: (" << it->second << " , " << value << " ) \n";
		ASSERT_EQ(it->second, value);
		if (value == testConstruct.GetLastElement()->GetValue())
			break;
		elt = elt->GetNextElement();
		value = elt->GetValue();
	}

}

TEST(ConstructIterate, PrevElement) {
	// To test the string insert in Construct
	Construct testConstruct;
	std::map<std::string,uintptr_t> testMap;

	int len;
	ifstream file("words.txt", std::ifstream::in);
	ASSERT_TRUE(file.is_open());

	// now read the file to insert into Construct
	uintptr_t line = 1;
	string inLine;
	uintptr_t result;
	uint8_t* key_ptr;

	while(getline(file, inLine)) {
		key_ptr = (uint8_t*)inLine.c_str();
		// length + 1 is to include the NULL added at the end of the string.
		std::cout << "trying to insert " << key_ptr << " and value: " << line << std::endl;
		result = testConstruct.Insert(key_ptr, inLine.length()+1, (uintptr_t)line);
		ASSERT_EQ(nullptr, (void*)result);
		testMap[inLine] = (uintptr_t)line;
		line++;
	}

	Node* lastElement = testConstruct.GetLastElement();
	uintptr_t value = lastElement->GetValue();
	Node* elt = lastElement;
	// now iterate the map to get the sorted elements
	std::map<std::string, uintptr_t>::iterator it = testMap.end();
	do {
		--it;
		std::cout << "-------------------------------------------------------\n";
		std::cout << "checking for key: " << it->first << " got: (" << it->second << " , " << value << " ) \n";
		ASSERT_EQ(it->second, value);
		if (value == testConstruct.GetFirstElement()->GetValue())
			break;
		elt = elt->GetPreviousElement();
		value = elt->GetValue();
	} while (it != testMap.begin());
}
