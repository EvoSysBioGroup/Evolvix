#include <iostream>
#include "Construct.hpp"
#include <fstream>
#include "gtest/gtest.h"
#include <string>

using namespace std;

// Test Construct Insert
#ifdef ALLTESTS
TEST(ConstructInsert, String) {
	// To test the string insert in Construct
	Construct testConstruct(String);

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
#endif

TEST(ConstructInsert, GetFirstElementAndLastElement) {
	Construct testConstruct(String);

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

		uintptr_t first_element = testConstruct.GetFirstElement();
		std::cout << "first element value: " << first_element << "\n";
		ASSERT_EQ(1, first_element);
		uintptr_t last_element = testConstruct.GetLastElement();
		ASSERT_EQ(line-1, last_element);

}
