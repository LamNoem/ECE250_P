#ifndef NLAMONTA_P3_H
#define NLAMONTA_P3_H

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

        //if we have reached a leaf, we now have one full path
        // if(node->isTerminal()||node->get_insert_as_class()){
        //     out.push_back(current);
        // }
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
    //will not delete that heighest level node it is originally called on
    void clear_helper(TrieNode* node){
        //if node is terminal itself something went wrong
        for(int i = 0; i < 15; i++){
            if(node->getchild(i)==nullptr){
                continue;
            }
            if(node->getchild(i)->isTerminal()){
                TrieNode* to_del = node->getchild(i);
                //dont leave behind dangling pointer
                node->setchild_i(nullptr, i);
                
                delete to_del;
                to_del = nullptr;
                // if(node->check_is_terminal()){
                   
                //      node->setisterminal(1);
                // }
            }else{//deeper child not terminal
                //recursion as this non terminal child becomes a starter node itself that has children to be deleted
                clear_helper(node->getchild(i));
                //first cleared children (of the child), now can delete child
                TrieNode* to_del = node->getchild(i);
                //dont leave behind dangling pointer
                node->setchild_i(nullptr, i);
                
                delete to_del;
                to_del = nullptr;
                

            }
        }
        //all its children should be deleted by now
        node->setisterminal(1);
        

    }

    void INSERT(string classification);
    void INSERT_SILENT(string classification);

    void LOAD(string filename);
    void CLASSIFY(std::string input);
    void ERASE(string classification);
    void PRINT();
    void EMPTY();
    void CLEAR_works_but_overcomplicated();
    void CLEAR();
    void SIZE(){
        cout << "number of classifications is " << size << endl;
    }

    
};






#endif
