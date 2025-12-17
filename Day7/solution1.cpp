#include <fstream>
#include <vector>
#include <string>
#include <iostream>

using namespace std;


int exploreDown(vector<string>& rows, size_t x, size_t y){
  int totalSplits{0};
  for(size_t dy{0}; y+dy < rows.size(); dy++){
    char state = rows[y+dy][x];
    if(state == '.') rows[y+dy][x] = '|';
    else if(state == '^'){
      totalSplits += exploreDown(rows, x+1, y + dy);
      totalSplits += exploreDown(rows, x-1, y + dy);
      totalSplits++;
      break;
    } else if (state == '|') {
      break;
    }
  }
  return totalSplits;
}

int main(const int argc, char* arv[]){
  ifstream file(arv[1], ios::in);
  string line;
  vector<string> rows;
  while(getline(file, line)){
    rows.push_back(line);
  }
  int totalSplits;
  for(size_t x{0}; x < rows[0].size(); x++){
    if(rows[0][x] == 'S'){
      totalSplits = exploreDown(rows, x, 0);
    }
  }
  cout << "Total splits: " << totalSplits << endl;
}
