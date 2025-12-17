#include <fstream>
#include <vector>
#include <string>
#include <iostream>

using namespace std;


  int main(const int argc, char* arv[]){
  ifstream file(arv[1], ios::in);
  string line;
  vector<string> rows;
  vector<vector<int>> splitMap;
  while(getline(file, line)){
    vector<int> mapRow(line.size(), -1);
    splitMap.push_back(mapRow);
    rows.push_back(line);
  }
  vector<long long> states(rows[0].size(), 0);
    for(size_t x{0}; x < rows[0].size(); x++){
      if(rows[0][x] == 'S') states[x] = 1;
    }
    for(size_t y{1}; y < rows.size(); y++){
      const string& row = rows[y];
      vector<long long> newState = states;
      for(size_t x{0}; x < states.size(); x++){
        if(row[x] == '^'){
          newState[x - 1] += states[x];
          newState[x + 1] += states[x];
          newState[x] = 0;
        }
      }
      for(auto n: states){
        cout << n << "  ";
      } cout << endl;
      states = newState;
    }

  long long totalStates{0};
  for(auto n: states){
    totalStates += n;
  }
  cout << "Total states: " << totalStates << endl;
}
