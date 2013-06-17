// See README.txt for information and build instructions.

#include <iostream>
#include <fstream>
#include <string>
//#include "Evolvix_Proto_Full_Model_Action.pb.h"
using namespace std;

/*

// This function fills in an action name  based on user input.
void PromptForName(Evolvix_Proto::Evolvix_Full_Model_Action* Action_rpar) {
  cout << "Enter name of action: ";
  getline(cin, * Action_rpar->mutable_action_username());

}

// Iterates though all action in the container and prints their name.
void ListActions(const Evolvix_Proto::Evolvix_Full_Model_Actions_Container& Actions_Container) {
  for (int i = 0; i < Actions_Container.action_size(); i++) {
    const Evolvix_Proto::Evolvix_Full_Model_Action& action = Actions_Container.action(i);

    cout << "Action_UserName() : " << action.action_username() << endl;

  }
}




// Main function:  Reads the entire address book from a file,
//   adds one person based on user input, then writes it back out to the same
//   file.
int main(int argc, char* argv[]) {
  // Verify that the version of the library that we linked against is
  // compatible with the version of the headers we compiled against.
  GOOGLE_PROTOBUF_VERIFY_VERSION;

  if (argc != 2) {
    cerr << "Usage:  " << argv[0] << " ADDRESS_BOOK_FILE" << endl;
    return -1;
  }

  Evolvix_Proto::Evolvix_Full_Model_Actions_Container Actions_Container;

  {
    // Read the existing Actions_Container.
    fstream input(argv[1], ios::in | ios::binary);
    if (!input) {
      cout << argv[1] << ": File not found.  Creating a new file." << endl;
    } else if (!Actions_Container.ParseFromIstream(&input)) {
      cerr << "Failed to parse Actions_Container." << endl;
      return -1;
    }
  }

  // Add an action.
  PromptForName(Actions_Container.add_action());
  
  
  
  
    ListActions(Actions_Container);

  
  

  {
    // Write the new Actions_Container back to disk.
    fstream output(argv[1], ios::out | ios::trunc | ios::binary);
    if (!Actions_Container.SerializeToOstream(&output)) {
      cerr << "Failed to write Actions_Container." << endl;
      return -1;
    }
  }

  // Optional:  Delete all global objects allocated by libprotobuf.
  google::protobuf::ShutdownProtobufLibrary();

  return 0;
}

*/
