#include <iostream>
#include <cstring>
#include <vector>
using namespace std;

struct vertex{
  string name;
};

struct edge{
  vertex* from = NULL;
  vertex* to = NULL;
  int weight;
};

int main(){
  vector<vertex> vertecis;
  vector<edge> edges;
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
      cout<<"add vertex"<<endl;
      //vertecies.pushback(
      //getline(cin, fullName);
      
    }else if(action == 'e'){
      cout<< "you have added an edge!" <<endl;
    }else if(action == 'x'){
      cout<< "you have removed a vertex!" <<endl;
    }else if(action == 'd'){
      cout<< "you have deleted an edge!" <<endl;
    }else if(action == 'q'){
      running=false;
    }else{
      cout<< "That is not a valic command, try again! " <<endl;
      //instructions
      cout << "Commands are:" <<endl << "     v to add vertex" <<endl
	   << "     e to add edge" <<endl << "     x to delete vertex"
	   <<endl << "     d to delete edge" <<endl << "     q to quit "<<endl;

    }
  }
  cout<< "you have quit!" <<endl;
  return 0;
}
