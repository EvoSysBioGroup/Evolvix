#include <iostream>
#include "Construct.hpp"
#include <fstream>
#include "gtest/gtest.h"
#include <string>

using namespace std;

// Test Construct Insert
TEST(ConstructInsert, String) {
	// To test the string insert in Construct
	Construct testConstruct;

	int len;
	ifstream file;
	file.open("words.txt");
	EXPECT_TRUE(file.is_open());
	// now read the file to insert into Construct
	uintptr_t line = 1;
	string inLine;
	uintptr_t result;
	uint8_t* key_ptr;
	while ( getline(file, inLine) ) {
		key_ptr = (uint8_t*)inLine.c_str();
		// length + 1 is to include the NULL added at the end of the string.
		result = testConstruct.Insert(key_ptr, inLine.length()+1, (uintptr_t)line);
		ASSERT_TRUE(result == NULL);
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
		ASSERT_TRUE(result == line);
		line++;
	}
	// close the file.
	file.close();
}


int main(int argc, char* argv[])
{
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}
