#include <algorithm>
#include <vector>
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct range{
  long long min;
  long long max;
  range(string r) {
    min = stoll(r.substr(0, r.find('-')));
    max = stoll(r.substr(r.find('-') + 1));
  }
};

// Merges r2 into r1 if possible.
bool mergeRange(range& r1, const range& r2) {
  if(r1.max < r2.min || r1.min > r2.max) return false;
  long long min = std::min(r1.min, r2.min);
  long long max = std::max(r1.max, r2.max);

  r1.min = min;
  r1.max = max;

  return true;
}

int main(int argc, char* argv[]){
  ifstream input(argv[1], ios::in);

  bool whitespace = false;

  vector<range> ranges;
  vector<string> ids;

  string line;
  while (getline(input, line) && !whitespace) {
    whitespace = line.empty();
    if(!whitespace) ranges.push_back(range(line));
  }
  while(getline(input, line)){
    ids.push_back(line);
  }

  int freshCount = 0;

  bool merged = true;

  cout << "Ranges.size(" << ranges.size() << ")" << endl;
  while(merged){
    merged = false;
    for(int i = 0; i < ranges.size(); i++){
      for(int j = 0; j < ranges.size(); j++){
        if(j != i && mergeRange(ranges[i], ranges[j])){
          ranges.erase(ranges.begin() + j);
          merged = true;
          break;
        }
      }
    }
  }

  cout << "Ranges.size(" << ranges.size() << ") post merge" << endl;

  long long total = 0;

  for_each(ranges.begin(), ranges.end(), [&total](range r){
    total += r.max - r.min + 1;
  });
  for(auto r: ranges){
    cout << r.min << "-" << r.max << endl;
  }
  cout << "Total fresh: " << total << endl;
  return 0;
}
