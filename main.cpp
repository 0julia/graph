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
edge* esearch(vector<edge*>* edges, vector<vertex*>* vertecies, string start, string end);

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

    //add vertex
    if(action == 'v'){
      vertex* node = new vertex;
      cout << "What is the name you would like to give the vertex? ";
      cin >> node->name;
      vertecies->push_back(node);//push into vector
      
      //ad edge
    }else if(action == 'e'){
      if(vertecies->size() > 1){//requrires multiple vertecies
	edge* path = new edge;
	//get edge info
	cout << "What is the weight you would like to give the edge? ";
	cin >> path->weight;
	while(true){//force user to input valid info
	  string temp;
	  cout << "What is the starting node for your edge? ";
	  cin >> temp;
	  path->start = search(vertecies, temp);
	  if(path->start){
	    break;
	  }
	  print(vertecies, NULL);//let user know the correct info
	}
	while(true){//force user to input valid info
	  string temp;
	  cout << "What is the ending node for your edge? ";
	  cin >> temp;
	  path->end = search(vertecies, temp);
	  if(path->end && path->end != path->start){
	    break;
	  }
	  print(vertecies, NULL);
	}
	edges->push_back(path);//push into vector
      }else{
	cout << "Please at least 2 nodes before adding a vertex!"<<endl;
      }
      
    }else if(action == 'x'){//delete node
      cout<< "you have removed a vertex!" <<endl;
      string name;
      cout << "What is the name of the vertex you would like to remove? ";
      cin >> name;
      //find deleted node
      vertex* tempv = search(vertecies, name);
      if (tempv){//delte all edges attached to that node
	for(int i=0;i<edges->size(); i++){
	  if(edges->at(i)->end == tempv || edges->at(i)->start == tempv){
	    edge* tempE = edges->at(i);
	    edges->erase(edges->begin() + i);
	    delete tempE;
	    i--;
	  }
	}
	//delete node itself
	for(int i=0;i<vertecies->size(); i++){
	  if(vertecies->at(i)==tempv){
	    vertecies->erase(vertecies->begin() + i);
	    break;
	  }
	}
	delete tempv;
      }
      //delete edge
    }else if(action == 'd'){
      cout<< "you have deleted an edge!" <<endl;
      string start;
      string end;
      cout <<"What is the starting vertex for the deleted edge? ";
      cin >> start;
      cout <<"What is the ending vertex for the deleted edge? ";
      cin >> end;
      edge* tempEdge = esearch(edges, vertecies, start, end);
      if(tempEdge){//go thru all the nodes
	for(int i=0;i<edges->size(); i++){
	  if(edges->at(i) == tempEdge){
	    edges->erase(edges->begin() + i);
	  }
	}
	delete tempEdge;
      }
      //leave
    }else if(action == 'q'){
      running=false;
    }else if(action == 'p'){//print!
      print(vertecies, edges);
    }else{//input actuall command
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


//print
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
	 << edges->at(i)->start->name << " Ending at: " << edges->at(i)->end->name <<endl;
  }
}

//find vertex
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

//find edge
edge* esearch(vector<edge*>* edges, vector<vertex*>* vertecies, string start, string end){
  if(edges->size() == 0){return NULL;}
  vertex* from = search(vertecies, start);
  vertex* to = search(vertecies, end);
  for(int i=0;i<edges->size(); i++){
    if(edges->at(i)->start == from && edges->at(i)->end == to){
      cout << "Edge was found" <<endl;
      return edges->at(i);
    }
  }
  cout<< "No such edge"<<endl;
  return NULL;
  
}
