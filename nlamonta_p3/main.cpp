#include "ece250_socket.h"
#include "nlamonta_p3.h"
#include <iostream>
#include <sstream> //new include!

// int main()
// {
// 	//Just for fun, let's reclassify "Dog"
// 	std::string text_to_classify = "Dog";
// 	std::string candidate_labels = "animal,plant,technology,no thing";
// 	std::cout << labelText(text_to_classify,candidate_labels) << std::endl;

// 	//OK, now let's split a string. In fact, let's split candidate_labels
	
// 	//step 1: make a new stringstring with the contents of our candidate_labels 
// 	std::istringstream stream(candidate_labels); //I could have named it anything, like stringin or something
	
// 	//step 2: make a temporary string that we will use to store the extracted parts
// 	std::string single_label;
	
// 	//step 3: use the getline function with the comma sent in as a delimiter to read the string parts
// 	while(std::getline(stream,single_label,',')){
// 		std::cout << single_label << std::endl; //and let's print it just to make sure it worked
// 	}
	
// 	return 0;
// }


int main() {
    TrieRoot trie;

    std::string command;
    while (std::cin >> command) {

        try {
            if (command == "INSERT") {
                std::string classification;
                //std::cin >> classification;    // read the rest of the argument, but stops at first white space

                std::getline(std::cin, classification);       // read rest of the line
                // strip leading space if present
                if (!classification.empty() && classification[0] == ' ') {
                    classification.erase(0, 1);
                }
                trie.INSERT(classification);
            }
            else if (command == "CLASSIFY") {
                std::string input;
                //std::cin >> input;// read the rest of the argument, but stops at first white space
                std::getline(std::cin, input);       // read rest of the line
                // strip leading space if present
                if (!input.empty() && input[0] == ' ') {
                    input.erase(0, 1);
                }
                trie.CLASSIFY(input);
            }else if (command == "LOAD"){
				std::string filename;
				cin >> filename;
				trie.LOAD(filename);
			}else if (command == "ERASE") {
                std::string classification;
                //std::cin >> classification;    // read the rest of the argument, but stops at first white space

                std::getline(std::cin, classification);       // read rest of the line
                // strip leading space if present
                if (!classification.empty() && classification[0] == ' ') {
                    classification.erase(0, 1);
                }
                trie.ERASE(classification);
            }else if(command == "PRINT"){
                trie.PRINT();
            }else if(command == "CLEAR"){
                trie.CLEAR();
            }else if(command == "SIZE"){
                trie.SIZE();
            }else if(command == "EMPTY"){
                trie.EMPTY();
            }else if(command == "EXIT"){
                break;
            }else{
                break;
            }
            // other commands: PRINT, LOAD, EMPTY, SIZE, CLEAR, EXIT...
        }
        catch (illegal_exception&) {
            std::cout << "illegal argument" << std::endl;
            // continue loop normally — do NOT exit program
        }
    }
}