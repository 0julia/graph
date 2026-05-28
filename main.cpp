#include <iostream>
#include <cstring>
#include <vector>
using namespace std;

struct vertex{
  string name;
};

struct edge{
  vertex* start = NULL;
  vertex* end = NULL;
  int weight;
};


vertex* search(vector<vertex*>* vertecies, string name);
void print(vector<vertex*>* vertecies, vector<edge*>* edges);

int main(){
  vector<vertex*>* vertecies= new vector<vertex*>();
  vector<edge*>* edges = new vector<edge*>();
  //instructions
  cout << "Commands are:" <<endl << "     v to add vertex" <<endl
       << "     e to add edge" <<endl << "     x to delete vertex"
       <<endl << "     d to delete edge" <<endl << "     q to quit "<<endl;

  //keep running till you decide to quit
  bool running=true;
  while(running){
    char action;
    //instructions
    cout<<endl << "What would you like to do? (v to add vertex, e to add edge, x to delete vertex, d to delete edge, q for quit) ";
    cin >> action;

    if(action == 'v'){
      vertex* node = new vertex;
      cout << "What is the name you would like to give the vertex? ";
      cin >> node->name;
      vertecies->push_back(node);
      
      
    }else if(action == 'e'){
      if(vertecies->size() > 1){
	edge* path = new edge;
	cout << "What is the weight you would like to give the edge? ";
	cin >> path->weight;
	while(true){
	  string temp;
	  cout << "What is the starting node for your edge? ";
	  cin >> temp;
	  path->start = search(vertecies, temp);
	  if(path->start){
	    break;
	  }
	  print(vertecies, NULL);
	}
	while(true){
	  string temp;
	  cout << "What is the ending node for your edge? ";
	  cin >> temp;
	  path->end = search(vertecies, temp);
	  if(path->end && path->end != path->start){
	    break;
	  }
	  print(vertecies, NULL);
	}
	edges->push_back(path);
      }else{
	cout << "Please at least 2 nodes before adding a vertex!"<<endl;
      }
      
    }else if(action == 'x'){
      cout<< "you have removed a vertex!" <<endl;
    }else if(action == 'd'){
      cout<< "you have deleted an edge!" <<endl;
    }else if(action == 'q'){
      running=false;
    }else if(action == 'p'){
      print(vertecies, edges);
    }else{
      cout<< "That is not a valic command, try again! " <<endl;
      //instructions
      cout << "Commands are:" <<endl << "     v to add vertex" <<endl
	   << "     e to add edge" <<endl << "     x to delete vertex"
	   <<endl << "     d to delete edge" <<endl << "     q to quit "<<endl;

    }
    cout <<endl;
  }
  cout<< "you have quit!" <<endl;
  return 0;
}

void print(vector<vertex*>* vertecies, vector<edge*>* edges){
  cout<< "Vertecies: " <<endl;
  if (!vertecies){return;}
  for(int i=0;i<vertecies->size(); i++){
    cout << "     " << vertecies->at(i)->name<<endl;
  }
  if (!edges){return;}
  cout<<endl<< "Edges: " <<endl;
  for(int i=0;i<edges->size(); i++){
    cout << "     " << edges->at(i)->weight << " Starting at: "
	 << edges->at(i)->start << " Ending at: " << edges->at(i)->end<<endl;
  }
}

vertex* search(vector<vertex*>* vertecies, string name){
  if(vertecies->size() == 0){return NULL;}
  for(int i=0;i<vertecies->size(); i++){
    if(vertecies->at(i)->name == name){
      cout << name << " was found" <<endl;
      return vertecies->at(i);
    }
  }
  cout<< name << " is not a vertex"<<endl;
  return NULL;
  
}
