#include <cctype>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <fstream>
#include <sstream>
#include <tuple>
#include <vector>
#include <stdexcept>
#include <iostream>
#include <string>
#include "nlamonta_p4.h"
using namespace std;

//worst case: O(V)
void Graph::ENTITY(string ID, string name, string type){
    //if exists
    for(int i = 0; i < vertices.size(); i++){
        if(vertices[i] == nullptr){
            continue;
        }
        if(vertices[i]->getid() == ID){
            vertices[i]->setname(name);
            vertices[i]->setlabel(type);
            cout << "success" << endl;
            return;
        }
    }

    //if doesnt exist
    num_vertices = num_vertices + 1;
    vertices.push_back(new GraphNode(ID, name, type));
    cout << "success" << endl;
}

void Graph::ENTITY_SILENT(string ID, string name, string type){
    //if exists
    for(int i = 0; i < vertices.size(); i++){
        if(vertices[i] == nullptr){
            continue;
        }
        if(vertices[i]->getid() == ID){
            vertices[i]->setname(name);
            vertices[i]->setlabel(type);
            return;
        }
    }

    //if doesnt exist
    num_vertices = num_vertices + 1;
    vertices.push_back(new GraphNode(ID, name, type));
    //cout << "success" << endl;
}

void Graph::RELATIONSHIP(string Source_ID, string label, string Destination_ID, double weight){
    GraphNode* source = exists(Source_ID);
    GraphNode* dest = exists(Destination_ID);
    //no self edges, and both hv to be existing vertices
    if(source == nullptr || dest == nullptr||source == dest){
        cout << "failure" << endl;
        return;
    }
    // bool s = false;
    // bool d = false;
    // for(int i = 0; i < vertices.size(); i++){
    //     GraphNode* vert = vertices[i];
    //     if(vert == nullptr){
    //         continue;
    //     }

    //     //since undirected,

    //     //set edge in source node
    //     if(vert->getid() == Source_ID){
    //         vert->addadj(dest,weight,label);
    //         s = true;
    //     }
    //     //set edge in destination node
    //     if(vert->getid() == Destination_ID){
    //         vert->addadj(source,weight,label);
    //         d = true;
    //     }
    // }
    // //if edge has been completely set
    // if(s&&d){
    //     cout << "success" << endl;
    //     return;
    // }else{
    //     cout << "failure" << endl;
    // }
    // undirected graph: add edge both ways
    source->addadj(dest, weight, label);
    dest->addadj(source, weight, label);

    cout << "success" << endl;
}

void Graph::RELATIONSHIP_SILENT(string Source_ID, string label, string Destination_ID, double weight){
    GraphNode* source = exists(Source_ID);
    GraphNode* dest = exists(Destination_ID);
    //no self edges, and both hv to be existing vertices
    if(source == nullptr || dest == nullptr||source == dest){
        //cout << "failure" << endl;
        return;
    }
    // bool s = false;
    // bool d = false;
    // for(int i = 0; i < vertices.size(); i++){
    //     GraphNode* vert = vertices[i];
    //     if(vert == nullptr){
    //         continue;
    //     }

    //     //since undirected,

    //     //set edge in source node
    //     if(vert->getid() == Source_ID){
    //         vert->addadj(dest,weight,label);
    //         s = true;
    //     }
    //     //set edge in destination node
    //     if(vert->getid() == Destination_ID){
    //         vert->addadj(source,weight,label);
    //         d = true;
    //     }
    //     //if edge has been completely set
    //     if(s&&d){
    //         //cout << "success" << endl;
    //         return;
    //     }
    // }
    source->addadj(dest, weight, label);
    dest->addadj(source, weight, label);
}

void Graph::LOAD(string filename, string type){
    
    std::ifstream infile(filename);

    if (!infile.is_open()) {
        // Spec says LOAD prints "success" regardless of what happens
        std::cout << "success" << std::endl;
        return;
    }

    std::string line;
    //read each line from the file 
    while (std::getline(infile, line)) {
        // Remove trailing '\r' if needed
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        // Skip blank lines
        if (line == "") continue;

        if(type == "entities"){
            string ID, name, la;

            stringstream ss(line); // parse it
            ss >> ID >> name >> la;
            ENTITY_SILENT(ID,name, la);
        }else{
            string SourceID, label, destination_ID;
            double w;

            stringstream ss(line); // parse it
            ss >> SourceID >> label >> destination_ID >> w;
            RELATIONSHIP_SILENT(SourceID, label, destination_ID, w);
        }

    }

    //success after inserting all lines
    std::cout << "success" << std::endl;
}

void Graph::PRINT(string ID){
    if(!isValidID(ID)){
        throw illegal_exception();
    }

    //find vertice
    for(int i=0; i<vertices.size(); i++){
        if(vertices[i]==nullptr){
            continue;
        }
        if(vertices[i]->getid() == ID){
            vertices[i]->printadj();
            return;
        }
    }

    //not found
    cout << "failure" << endl;

}

void Graph::DELETE(string ID){
    if(!isValidID(ID)){
        throw illegal_exception();
    }

    //failure
    GraphNode* ToDel = exists(ID);
    if(ToDel == nullptr){
        cout <<"failure" << endl;
        return;
    }
    //remove from all adjacency lists
    for(int i = 0; i < vertices.size(); i++){
        if (vertices[i] != nullptr) {
            vertices[i]->remove_adj(ID);
        }
    }
    //remove from vertice list
    for(int i = 0; i < vertices.size(); i++){
        if(vertices[i]->getid()==ID){
            delete vertices[i];
            vertices.erase(vertices.begin()+ i);
            num_vertices = num_vertices -1;
            cout << "success" << endl;
            return;
        }
    }
}
//only keys
//ID_1 will be my start
//finding longest path and printing it out
//using dijkstra's
void Graph::PATH(string ID_1, string ID_2){
    if(!isValidID(ID_1)||!isValidID(ID_2)){
        throw illegal_exception();
    }
    if(num_vertices == 0){
        cout << "failure" << endl;
        return;
    }
    GraphNode* start = exists(ID_1);
    GraphNode* dest = exists(ID_2);
    //no self edges, and both hv to be existing vertices
    if(start == nullptr || dest == nullptr){
        cout << "failure" << endl;
        return;
    }
    if(start == dest){
        cout << ID_1 << ' ' << ID_2 << " 0" <<endl;
        return;
    }

    //priority queue from a max heap, prioritizes max d in a node
    PriorityQueue Q;
    for(int i= 0; i < vertices.size(); i++){
        if (vertices[i] == nullptr) continue;
        //-1 : infinity since only positive edges
        vertices[i]->setd(-1);
        vertices[i]->setparent(nullptr);
        vertices[i]->setcolor(0);    
        Q.push(vertices[i]);
    }
    //so it will be extracted first from Q
    start->setd(0);
    Q.modifyKey(start);
    vector<GraphNode*> S;
    S.clear();

    while(!Q.empty()){
        GraphNode* u = Q.pop();
        //set to black
        u->setcolor(2);
        S.push_back(u);
        // for(int i = 0; i < u->num_edges(); i++){
            
        //     GraphNode* v = get<0>(u->getadj(i));
        //     if(v->getcolor()==2){
        //         continue;
        //     }
        //     relax(u,v);
        //     //v not reall neded for modifykey
        //     Q.modifyKey(v);
        //     //set visited adjacent node to grey
        //     v->setcolor(1);

        // }
        for(int i = 0; i < u->num_edges(); i++){
            auto edge = u->getadj(i);
            GraphNode* v = get<0>(edge);
            double w = get<1>(edge);
            if(v->getcolor()==2){
                continue;
            }
            if(u->getd()<0){continue;}

           // Use relax with known weight
            double old_d = v->getd();
            relax(u, v, w);                     // O(1)
            //only fix head if d was updated.
            if (v->getd() > old_d) {
                Q.modifyKey(v);                 // fix heap position
                v->setcolor(1);                 // set to grey
            }

        }

    }

    double W = -1;
    int i = 0;
    //int max_ind;
    for(i  = 0; i < S.size(); i++){
        if(S[i]==nullptr){continue;}
        string dest_id = S[i]->getid();
        if(dest_id==ID_2){
            
            W = S[i]->getd();
            //max_ind = i;
            break;
            
        }
    }
    //no path exists
    if(W == -1){
        cout << "failure" << endl;
        return;
    }
    //print id_2
    cout << S[i]->getid() << " ";
    GraphNode* p = S[i]->getparent();
    while(p!=nullptr){
        cout << p->getid() << " ";
        p = p->getparent();
    }
    cout << W << endl;

    
   
}

void Graph::FINDALL(string Field_type, string Field_string){
    bool found = false;
    if(Field_type == "name"){
        for(int i = 0; i < vertices.size(); i++){
            if((vertices[i]!=nullptr) && ((vertices[i])->getname() == Field_string)){
                found = true;
                cout << vertices[i]->getid() << " ";
            }
        }
        if(!found){
            cout << "failure" << endl;
            return;
        }else{
            cout << endl;
        }
    }
    if(Field_type == "type"){
        for(int i = 0; i < vertices.size(); i++){
            if((vertices[i]!=nullptr) && ((vertices[i])->getlabel() == Field_string)){
                found = true;
                cout << vertices[i]->getid() << " ";
            }
        }
        if(!found){
            cout << "failure" << endl;
            return;
        }else{
            cout << endl;
        }
    }
}


//returns weight of max path
void Graph::MAX_PATH_FOR(string ID_1, vector<tuple<GraphNode*, GraphNode*, double >>&out){
    //double W = -1;
    if(num_vertices == 0){
        //cout << "failure" << endl;
        //return make_tuple(nullptr,nullptr,-1);
        return;
    }
    GraphNode* start = exists(ID_1);
    
    //no self edges, and both hv to be existing vertices
    if(start == nullptr|| start->num_edges() == 0){
        //cout << "failure" << endl;
        //return make_tuple(nullptr,nullptr,-1);
        return;
    }

    //priority queue from a max heap, prioritizes max d in a node
    PriorityQueue Q;
    for(int i= 0; i < vertices.size(); i++){
        if (vertices[i] == nullptr) continue;
        //-1 : infinity since only positive edges
        vertices[i]->setd(-1);
        vertices[i]->setparent(nullptr);
        vertices[i]->setcolor(0);    
        Q.push(vertices[i]);
    }
    //so it will be extracted first from Q
    start->setd(0);
    Q.modifyKey(start);
    vector<GraphNode*> S;
    S.clear();

    // while(!Q.empty()){
    //     GraphNode* u = Q.pop();
    //     //set to black
    //     u->setcolor(2);
    //     S.push_back(u);
    //     for(int i = 0; i < u->num_edges(); i++){
    //         GraphNode* v = get<0>(u->getadj(i));
    //         if(v->getcolor()==2){
    //             continue;
    //         }
    //         relax(u,v);
            
    //         Q.modifyKey(v);
    //         //set visited adjacent node to grey
    //         v->setcolor(1);

    //     }

    // }

    while(!Q.empty()){
        GraphNode* u = Q.pop();
        //set to black
        u->setcolor(2);
        S.push_back(u);
        // for(int i = 0; i < u->num_edges(); i++){
            
        //     GraphNode* v = get<0>(u->getadj(i));
        //     if(v->getcolor()==2){
        //         continue;
        //     }
        //     relax(u,v);
        //     //v not reall neded for modifykey
        //     Q.modifyKey(v);
        //     //set visited adjacent node to grey
        //     v->setcolor(1);

        // }
        for(int i = 0; i < u->num_edges(); i++){
            auto edge = u->getadj(i);
            GraphNode* v = get<0>(edge);
            double w = get<1>(edge);
            if(v->getcolor()==2){
                continue;
            }
            if(u->getd()<0){continue;}

           // Use relax with known weight
            double old_d = v->getd();
            relax(u, v, w);                     // O(1)
            //only fix head if d was updated.
            if (v->getd() > old_d) {
                Q.modifyKey(v);                 // fix heap position
                v->setcolor(1);                 // set to grey
            }

        }

    }

    //double W = -1;
    double max_w = -1;
    GraphNode* dest_max{nullptr};
    int i = 0;
    for(i  = 0; i < S.size(); i++){
        if (S[i] == start) continue;
        if(S[i]->getd()==-1) continue;

        if(S[i]->getd() > max_w){
            max_w = S[i]->getd();
            dest_max = S[i];
        }
    }
    //no path exists
    if(dest_max == nullptr){
        //cout << "failure" << endl;
        //return make_tuple(nullptr,nullptr,-1);
        return;
    }
    
    out.push_back(make_tuple(start,dest_max,max_w));
    //return make_tuple(start,dest_max,max_w);
    
   
}

// void Graph::HIGHEST(){
//     if(num_vertices == 0){
//         cout << "failure" << endl;
//         return;
//     }
//     double max_w = -1;
//     int i =0;
//     int b = 0;
//     GraphNode* max_start{nullptr};
//     GraphNode* max_dest{nullptr};
//     //maybe if (i == b) continue; to ignore self paths
//     for(i=0; i< vertices.size();i++){
//         if(vertices[i] == nullptr) continue;
//         for(b=0; b< vertices.size(); b++){
//             if(vertices[b]==nullptr) continue;
//             if (i == b) continue;
//             double w = PATH_SILENT(vertices[i]->getid(),vertices[b]->getid());
//             if(w>max_w){
//                 max_w = w;
//                 max_start = vertices[i];
//                 max_dest = vertices[b];
//             }
//         }
//     }
//     if (max_w == -1){
//         cout << "failure" << endl;
//         return;
//     }
//     //PATH(max_start->getid(),max_dest->getid());
//     cout << max_start->getid() << " " << max_dest->getid() << " " << max_w << endl;
// }
void Graph::HIGHEST(){
    if(num_vertices == 0){
        cout << "failure" << endl;
        return;
    }
    double max_w = -1;
    int i =0;
    int b = 0;
    GraphNode* max_start{nullptr};
    GraphNode* max_dest{nullptr};
    //maybe if (i == b) continue; to ignore self paths
    vector<std::tuple<GraphNode*, GraphNode*, double>> maxes;
    maxes.clear();
    for(i=0; i< vertices.size();i++){
        if(vertices[i] == nullptr) continue;
        if (vertices[i]->num_edges() == 0) continue;   
        MAX_PATH_FOR(vertices[i]->getid(),maxes);
    }
    if (maxes.empty()){
        cout << "failure" << endl;
        return;
    }
    tuple<GraphNode*, GraphNode*, double > MAX = make_tuple(nullptr, nullptr, -1);
    for(int i = 0; i < maxes.size(); i++){
        if(get<2>(maxes[i])>get<2>(MAX)){
            MAX = maxes[i];
        }

    }
    if(get<0>(MAX)==nullptr||get<1>(MAX)==nullptr||get<2>(MAX)==-1){
        cout << "failure" << endl;
        return;
    }
    //PATH(max_start->getid(),max_dest->getid());
    cout << get<0>(MAX)->getid() << " " << get<1>(MAX)->getid() << " " << get<2>(MAX) << endl;
}


void Graph::EXIT(){

}