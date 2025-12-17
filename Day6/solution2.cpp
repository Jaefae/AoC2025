#include <algorithm>
#include <string>
#include <vector>
#include <fstream>
#include <iostream>

using namespace std;

struct MathProblem{
  vector<string> rows;
  char op;
  MathProblem(vector<string> rows, char op) : rows(rows), op(op){
    for(size_t i{0}; i < rows.size(); i++){
      // cout << "Row[" << i << "]\t" << rows[i] << '\n';
    }
  };
  void transposeRows(){
    // Get max len
    size_t maxLen{0};
    for(const auto& r: rows) maxLen = max(maxLen, r.size());
    // Transpose
    vector<string> cols;
    for(int x = (int) rows[0].size()-1; x >= 0; x--){
      string col;
      for(int y{0}; y < rows.size(); y++){
        col += rows[y][x];
      }
      cols.push_back(col);
    }
    rows = cols;
  }
  long long getTotal(){
    long long total{0};
    for(const string& r: rows){
      if(op == '*'){
        if(total == 0) total = 1;
        total *= stoi(r);
      } else total += stoi(r);
    }
    return total;
  }
  void printProblem(){
    for(const string& r: rows){
      cout << r << endl;
    }
    cout << op << " = " << getTotal() << endl;
  }
};

size_t nextOffset(const size_t& oldOffset, const string& ops){
  for(size_t x{oldOffset+1}; x < ops.size(); x++){
      if(ops[x] != ' ') return x;
  }
  return ops.size()+1;
}

int main(int argc, char* argv[]){
  ifstream input(argv[1], ios::in);

  string line;
  vector<string> rows;
  while(getline(input, line)){
    rows.push_back(line);
  }
  string& ops = rows[rows.size()-1];
  vector<MathProblem> problems;
  for(size_t offset{0}; offset < ops.size(); offset = nextOffset(offset, ops)){
    vector<string> problemRows;
    char op = ops[offset];
    size_t maxLen{0};
    // Get max row size
    for(const auto& r: rows) maxLen = max(r.size(), maxLen);
    // Add padding to rows so each equal in size
    for(string& r: rows) r.resize(maxLen, ' ');
    // Extract problem rows
    for(size_t i{0}; i < rows.size()-1; i++){
      problemRows.push_back(rows[i].substr(offset, nextOffset(offset, ops) - offset-1));
    }
    MathProblem newProblem(problemRows, op);
    problems.push_back(newProblem);
  }
  long long total{0};
  for(auto& p: problems){
    p.transposeRows();
    p.printProblem();
    total += p.getTotal();
  }
  cout << "Problems sum = " << total << '\n';
}
