#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <iostream>

using namespace std;

int main(int argc, char* argv[]){
  ifstream input(argv[1], ios::in);

  string line;
  vector<vector<int>> nums;
  vector<char> ops;
  while(getline(input, line)){
    istringstream lineStream(line);
    vector<int> row;
    string newWord;
    while(lineStream >> newWord){
      int relativeCode = newWord[0] - '0';
      if(0 <= relativeCode && relativeCode <= 9 ){
        row.push_back(stoi(newWord));
      } else ops.push_back(newWord.c_str()[0]);
    }
    if(row.size() != 0)
      nums.push_back(row);
  }
  // We now have a Table[y][x] of nums, and a Vector[x] of operands.
  long long total{0};
  for(size_t x{0}; x < nums[0].size(); x++){
    long long output{0};
    for(size_t y{0}; y < nums.size(); y++){
      if(ops[x] == '*'){
        if(y == 0){
          output = nums[y][x];
          cout << nums[y][x] << " ";
        }
        else{
          output *= nums[y][x];
          cout << "* " << nums[y][x] << " ";
        }
      } else {
        output += nums[y][x];
        if(y == 0){
          cout << nums[y][x] << " ";
        } else cout << "+ " << nums[y][x] << " ";
      }
    }
    cout << "= " << output << endl;
    total += output;
  }
  cout << "Operation total = " << total << endl;
}
