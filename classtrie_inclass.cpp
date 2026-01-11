#include <cctype>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;



class illegal_exception {};
// Node in the tree
// Each node represents a single class label 
// A classification is represented by a path from some root node down to a terminal node.
//up to 15 children
//isterminal == true means leaf node that represents a classification
class TrieNode {
    private:
        string classname;
        bool isterminal;
        TrieNode* children[15]{nullptr};
        TrieNode* parent{nullptr};
        //Used in ERASE to stop pruning when a node has been inserted as a class.
        bool inserted_as_class{0};

    public:
        TrieNode(string cl, bool term, TrieNode* p){
            classname = cl;
            isterminal = term;
            for(int i= 0; i< 15; i++){
                children[i] = nullptr;
            }
            parent = p;

        }

        ~TrieNode(){
            for(int i= 0; i< 15; i++){
                if(children[i] == nullptr){
                    continue;
                }
                delete children[i];
                children[i] = nullptr;
            }
            
        }
        
        bool check_is_terminal(){
            for(int i= 0; i< 15; i++){
                if(children[i] == nullptr){
                    continue;
                }
                return 0;
            }
            return 1;
        }

        string getclass(){
            return classname;
        }
        void setclass(string cl){
            classname = cl;
        }
        bool isTerminal(){
            return isterminal;
        }
        void setisterminal(bool term){
            isterminal = term;
        }
        TrieNode* getchild(int i){
            return children[i];
        }
        void setchild(TrieNode* child){
            for(int i = 0; i < 15; i++){
                if(children[i]==nullptr){
                    children[i] = child;
                    if (child) child->setparent(this);
                    return;
                }
            }
        }
         // Set the child pointer at a specific index.
        // Used when deleting or nulling a specific slot.
        void setchild_i(TrieNode* child, int idx){
            for(int i = 0; i < 15; i++){
                if(idx == i){
                    children[i] = child;
                }
            }
        }
        // Set child to `child` for the slot where the child's class label matches `label`.
        // Primarily used in ERASE when pruning parents: we find the child with a given
        // label and null it
        void setchild_label(TrieNode* child, string label){
            for(int i = 0; i < 15; i++){
                if(children[i] == nullptr){
                    continue;
                }
                if(children[i]->getclass() == label){
                    children[i] = child;
                    return;
                }
            }
        }
        TrieNode* getparent(){
            return parent;
        }
        void setparent(TrieNode* p){
            parent = p;
        }
        void set_insert_as_class(int i){
            inserted_as_class = i;
        }
        int get_insert_as_class(){
            return inserted_as_class;
        }

        


};

//Manages an array of up to 15 root-level nodes and tracks the number of
// classifications using size
class TrieRoot {
private:    
    
    TrieNode* roots[15]{nullptr};
    
    int size{0};


public:
    TrieRoot(){
        
        for(int i= 0; i< 15; i++){
            roots[i] = nullptr;
        }
    }
    ~TrieRoot(){
        for(int i= 0; i< 15; i++){
            if(roots[i] == nullptr){
                continue;
            }
            delete roots[i];
            roots[i] = nullptr;
        }    
    }


    TrieNode* getroot(int i){
        return roots[i];
    }
    void setroot(TrieNode* root){
        for(int i = 0; i < 15; i++){
            if(roots[i]==nullptr){
                roots[i] = root;
                return;
            }
        }
    }
    //given a starting node and path (prefix or starting phrase), recursively collect all the paths to the reachable terminal leaves
    //Helper used by PRINT
    //Builds current by appending node->classname to prefix.
    //If node->isTerminal() is true, pushes current into out. one complete path stored
    //Recursively visits each non-null child to continue growing the path/prefix
    void collect_paths(TrieNode* node, string prefix, vector<string>& out){

        if(node == nullptr){
            return;
        }
        //extend the path with this node's label
        string current;
        if(prefix.empty()){
            current = node->getclass();
        }else{
            current = prefix + "," + node->getclass();
        }

        if(node->isTerminal()){
            out.push_back(current);
        }

        //recurse on children
        for(int i = 0; i < 15; i++){
            if(node->getchild(i) != nullptr){
                collect_paths(node->getchild(i), current, out);
            }
        }

    }

    void INSERT(string classification){
        //check for illegal argument, any uppercase
        for (char c : classification) {    
            if (std::isupper(static_cast<unsigned char>(c))) {
                throw illegal_exception();
            }
        }
        // First parse: count how many labels (number of comma-separated parts).
        std::istringstream stream(classification);
        std::string single_label;
        int num_labels = 0;
   
        while(std::getline(stream,single_label,',')){
            num_labels += 1;
        }
        // Second parse: actually insert/walk the trie.
        std::istringstream streams(classification);
    
        bool first_pass = 1;
        bool inserted = 0;
        TrieNode* curr = nullptr;
        int increase_size = 0;

        int loops = 0;
        while(std::getline(streams,single_label,',')){
            loops = loops + 1;
            bool found = 0;
       
            if(first_pass){
                for(int i=0; i<15; i++){
                    //if this level of classification exists already use it to move on
                    if(roots[i]!=nullptr && roots[i]->getclass() == single_label){
                        curr = roots[i];
                        first_pass = 0;
                        found = 1;
                        break;
                    }   
                }//doesnt already exist
                if(!found){
                    for(int i=0; i<15; i++){
                        //find free spot for new root
                        if(roots[i] == nullptr){
                            TrieNode* new_class = new TrieNode(single_label, 1, nullptr);
                            roots[i] = new_class;
                            curr = roots[i];
                            first_pass = 0;
                            increase_size = 1;
                            inserted = 1;
                            //if last node to be inserted, set this as an inserted class.
                            if(loops == num_labels){
                                curr->set_insert_as_class(1);
                            }
                            break;
                    
                        }
                    }
                }      
            }else{//not first pass
                for(int i = 0; i <15; i++){
                    //class already exists, use it to move on
                    if(curr->getchild(i)!= nullptr && curr->getchild(i)->getclass() == single_label){
                        curr = curr->getchild(i);
                        found = 1;
                        break;
                    }
                }//doesnt already exist
            
                if(!found){
                    for(int i = 0; i <15; i++){
                        // If current node was terminal (leaf) and we add a child,
                        // we are replacing one classification with another deeper one.
                        // Only count a new classification if we are extending a non-terminal node, creating a new branch
                        if(curr->getchild(i)== nullptr){
                            if(!(curr->isTerminal())){
                                //only increase size if label added to a non terminal node
                                increase_size = 1;
                            }
                            TrieNode* new_class = new TrieNode(single_label, 1, curr);
                            // This node now has a child, so it is no longer terminal.
                            curr->setisterminal(0);
                            curr->setchild(new_class);
                            inserted = 1;
                            curr = new_class;

                            //curr is now the new_class
                            // If we just added the last label in the chain, mark this node as
                            if(loops == num_labels){
                                curr->set_insert_as_class(1);
                            }
                        
                            break;
                        }
                    }
                }
            }
        }
        if(!increase_size){
            if(inserted){
                //we inserted a node, but extended an already existing class, did not create new branch, so size doesnt increase
                //trial, comment out the line below if u want the size to reflect the number of terminal nodes (not the number of explicitly inserted classes/nodes)
                size = size + 1;
                cout << "success" << endl;
            }else{
                // Exact duplicate classification
                cout << "failure" << endl;
            }
        
        }else{
            //new branch created
            size = size + 1;
            cout << "success" <<endl;
        }
    }

    void INSERT_SILENT(string classification){
        //parse classification once to count how many labels (num _labels)
        std::istringstream stream(classification);
        std::string single_label;
        int num_labels = 0;
   
        while(std::getline(stream,single_label,',')){
            num_labels += 1;
        }
        //second parse: actually walk and extend the trie with each label
        std::istringstream streams(classification);
    
        //tracks if processing the root level
        bool first_pass = 1;
        //true when we actually insert at least one new node
        bool inserted = 0;
        //current node in walk of tree
        TrieNode* curr = nullptr;
        //true if an inserted node actualy results in a size increase (branches, creates another leaf)
        int increase_size = 0;
        //counts how many labels processed so far
        int loops = 0;
        while(std::getline(streams,single_label,',')){
        
            loops = loops + 1;
            //true if label was found
            bool found = 0;
       
            if(first_pass){
                //handle the first label at the root level
                for(int i=0; i<15; i++){
                    //if this level of classification exists already, use it to move on
                    if(roots[i]!=nullptr && roots[i]->getclass() == single_label){
                        curr = roots[i];
                        first_pass = 0;
                        found = 1;
                        break;
                    }
                }//root label does not exist, so create a new root node
                if(!found){
                    for(int i=0; i<15; i++){
                        //first empty slot among roots becomes the new root for this label.
                        if(roots[i] == nullptr){
                            TrieNode* new_class = new TrieNode(single_label, 1, nullptr);
                            roots[i] = new_class;
                            curr = roots[i];
                            first_pass = 0;
                            //new classification created
                            increase_size = 1;
                            inserted = 1;
                            //if last node to be inserted, set this as an inserted class.
                            if(loops == num_labels){
                                curr->set_insert_as_class(1);
                            }
                            break;
                    
                        }
                    }
                }   
            }else{//not first pass, below root level
                //try to find an existing child with this label
                for(int i = 0; i <15; i++){
                    //class already exists, move on
                    if(curr->getchild(i)!= nullptr && curr->getchild(i)->getclass() == single_label){
                        curr = curr->getchild(i);
                        found = 1;
                        break;
                    }
                }
                //child with this label does not exist yet, create new child node
                if(!found){
                    for(int i = 0; i <15; i++){
                        //look for first empty child pointer to attach new node
                        if(curr->getchild(i)== nullptr){
                            //only increase size if we are extending a non-terminal node (creating a branch)
                            if(!(curr->isTerminal())){
                                //only increase size if label added to a non terminal node
                                increase_size = 1;
                            }
                            TrieNode* new_class = new TrieNode(single_label, 1, curr);
                            //make current node non-terminal since it now has a child
                            curr->setisterminal(0);
                            curr->setchild(new_class);
                            inserted = 1;
                            //current node is now node we just created curr <- new child
                            curr = new_class;

                            //curr is now the new_class
                            //if last node to be inserted, set this as an inserted class.
                            //if this is the last label, this node represents an inserted class
                            if(loops == num_labels){
                                curr->set_insert_as_class(1);
                            }
                        
                            break;
                        }
                    }
                }
            }
        }
        //adjust size only if we created a new terminal classification
        if(!increase_size){
            if(inserted){
                //cout << "success" << endl;
                //trial, comment out the line below for the logic to reflect the number of terminal nodes (instead of the number of nodes inserted as a class)
                size = size + 1;
            }else{
                //cout << "failure" << endl;
            }
        
        }else{
            size = size + 1;
            //cout << "success" <<endl;
        }
    }

    void LOAD(std::string filename) {
        std::ifstream infile(filename);

        if (!infile.is_open()) {
            // Spec says LOAD prints "success" regardless of what happens
            std::cout << "success" << std::endl;
            return;
        }

        std::string line;
        //read each line from the file as a separate class
        while (std::getline(infile, line)) {
            // Remove trailing '\r' if needed
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }

            // Skip blank lines
            if (line == "") continue;

            // Insert that line/class
            INSERT_SILENT(line);
        }
        //success after inserting all lines
        std::cout << "success" << std::endl;
    }

    void ERASE(string classification){
        //check for uppercase
        for (char c : classification) {    
            if (std::isupper(static_cast<unsigned char>(c))) {
                throw illegal_exception();
            }
        }
        //tree empty
        if(size == 0){
            cout << "failure"<< endl;
            return;
        }
        //first parse: count how many labels in class to erase
        std::istringstream stream(classification);
        std::string single_label;
        int num_labels = 0;
   
        while(std::getline(stream,single_label,',')){
            num_labels += 1;
        }

        //second parse: walk down path then remove
        std::istringstream streams(classification);
        //true if something was deleted
        int deleted = 0;
        //true if processing roots
        bool first_pass = 1;
        //current node in walk
        TrieNode* curr = nullptr;
        //labels processed so far
        int loops = 0;
        //to detect failure if unchanged
        int og_size = size;
        while(std::getline(streams,single_label,',')){
        
            loops = loops + 1;
            //if label found at this leve
            bool found = 0;
       
            if(first_pass){
                //handle root label
                for(int i=0; i<15; i++){
                    //if this level of classification exists already move on, unless terminal
                    //dont delete if not last label, in entire given classification
                    //only delete if loop number = num_labels
                    if(roots[i]!=nullptr && roots[i]->getclass() == single_label){
                        curr = roots[i];
                        first_pass = 0;
                        found = 1;
                        //if curr is terminal and this is the last label in the given class
                        //then we are at the end and start deleting, plus we are at root so only one delete
                        if(curr->isTerminal() && loops == num_labels ){
                            cout << "success" << endl;
                            delete curr;
                            curr = nullptr;
                            deleted = 1;
                            roots[i] = nullptr;
                            size = size -1;
                            return;
                        }
                        break;
                    }
                }//label doesnt exist can't erase
                if(!found){
                    cout << "failure" << endl;
                    return;
                }      
            }else{//not first pass, below root
                //look for the next label as a child of curr
                for(int i = 0; i <15; i++){
                    //delete if terminal, curr is the parent, the child is the one to delete
                    if(curr->getchild(i)!= nullptr && curr->getchild(i)->getclass() == single_label){
                    
                        found = 1;
                        //if we find and it is a terminal node we must delete, and we are at last label
                        //if this child, matches the label, is terminal, and this is the last label to process, then delete
                        if(curr->getchild(i)->isTerminal() && loops == num_labels){
                            //delete leaf
                            TrieNode* to_del = curr->getchild(i);
                            //dont leave behind dangling pointer in parent
                            curr->setchild_i(nullptr, i);
                            cout << "success" << endl;
                            //trial, comment out the line below if u want the size to reflect the number of terminal nodes (not the number of explicitly inserted classes/nodes)
                            size = size - 1;
                            delete to_del;
                            to_del = nullptr;
                            deleted = 1;
                        
                        
                            // After deleting the leaf, we may need to prune parents
                            // that no longer lead to any classification, unless they
                            // were explicitly inserted as classes.

                            //is there a branch to be pruned
                            //a child of curr has been deleted
                            while(curr != nullptr && curr->check_is_terminal()){
                                //move up to parent and delete curr

                                //cant delete if previously inserted as a class, stop pruning
                                if(curr->get_insert_as_class()){
                                    //size remains the same
                                    //success should still be printed
                                    //curr set to terminal
                                    curr->setisterminal(1);
                                    return;
                                }
                                //move up one level, delete the useless node
                                TrieNode* up = curr->getparent();
                                to_del = curr;
                                if(up != nullptr){
                                    // Remove current from its parent's children.
                                    up->setchild_label(nullptr, curr->getclass());
                                }else{
                                    // If there is no parent, curr is a root; clear that root.
                                    for(int i = 0; i < 15; i++){
                                        if(roots[i] == curr){
                                            roots[i] =nullptr;
                                        }
                                    }
                                }
                                delete to_del;
                                to_del = nullptr;
                                curr = up;
                            }
                            //if u get here either curr == nullptr or pruned an entire branch
                            //trial, uncomment out the line below if u want the size to reflect the number of terminal nodes (not the number of explicitly inserted classes/nodes)
                            //size = size -1;

                            return;
                        }
                    
                        //found child that matches current label, but not one to delete so move on with next label
                        //child matched but not the leaf we want, move deeper
                        curr = curr->getchild(i);
                        break;
                    }
                }//doesnt already exist, cannot delete
                if(!found){
                    cout << "failure" << endl;
                    return;
                }   
            }
        }
        //traversal ended without returning earlier, if size hasnt changed, failure
        //shouldnt reach here
        if(size == og_size){
            cout << "failure" << endl;
        }
        //if we get here curr may still be some node on the path
        //but we didnt find a terminal class matching the input
    }

    void PRINT(){
        if(size == 0){
            cout << "trie is empty" << endl;
            return;
        }
     
        vector<string> classes;

        //the roots are the possible starts of all paths
        //so collect paths from these nodes as original starts
        for(int i = 0; i < 15; i++){
            if(roots[i] != nullptr){
                collect_paths(roots[i], "", classes);
            }
        }
        //this shouldn't happen but still a safety
        if (classes.empty()) {
            cout << "trie is empty" << endl;
            return;
        }
        // Print all collected classifications, separated by underscores.
        for(int i = 0; i < classes.size(); i++){
            cout << classes[i] << "_";
        }   
        cout << endl;

    }
    void EMPTY(){
        if(size == 0){
            cout << "empty 1" << endl;
        }else{
            cout << "empty 0" << endl;
        }
    }

    void CLEAR(){
        if(size == 0){
            cout << "success" << endl;
            return;
        }
        for(int i = 0; i < 15; i++){
            if(roots[i]==nullptr){
                continue;
            }
        
            delete roots[i];
            roots[i] = nullptr;
        }
        //destructor will recursively delete all the children
        //to delete roots[i], you have to call delete on each child, and then on each child of those children and so on
        size = 0;
        cout << "success" << endl;
    }
    void SIZE(){
        cout << "number of classifications is " << size << endl;
    }

};


//the code near the comments "trial" can be changed to modify the size logic
//size can either reflect the number of terminal nodes
//or the number of classifications explicitly entered into the tree so far (as +1 per successful insert and -1 per successful erase)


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


