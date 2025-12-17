#include <vector>
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

bool inRange(const string& id, const string& range) {
  long long min = stoll(range.substr(0, range.find('-')));
  long long max = stoll(range.substr(range.find('-') + 1));
  long long val = stoll(id);
  return val >= min && val <= max;
}

int main(int argc, char* argv[]){
  ifstream input(argv[1], ios::in);

  bool whitespace = false;

  vector<string> ranges;
  vector<string> ids;

  string line;
  while (getline(input, line) && !whitespace) {
    cout << line << endl;
    whitespace = line.empty();
    if(!whitespace) ranges.push_back(line);
  }
  while(getline(input, line)){
    ids.push_back(line);
  }

  int totalFresh = 0;
  for(const auto& id : ids){
    for(const auto& range : ranges){
      if(inRange(id, range)){
        totalFresh++;
        break;
      }
    }
  }

  cout << "Total fresh: " << totalFresh << endl;
  return 0;
}
