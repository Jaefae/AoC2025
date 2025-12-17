#include <fstream>
#include <algorithm>
#include "tools.cpp"
#include <map>

using namespace std;

int main(int argc, char* argv[]){
	ifstream input(argv[1], ios::in);
	if(!input.is_open()){
		cout << "Couldn't open file!" << endl;
		return 1;
	}
	// Collect boxes
	cout << "Collecting boxes...\n";
	vector<Box> boxes;
	string line;
	while(getline(input, line)){
		if(!line.empty()){
		  Box newBox = lineToBox(line);
		  boxes.push_back(newBox);
		}
	}
	// Collect pairs
	cout << "Collecting pairs...\n";
	vector<Pair> pairs;
	for(int i = 0; i < boxes.size(); i++){
	  for(int j = i + 1; j < boxes.size(); j++){
		  Pair newPair(
				i,
				j,
				boxes[i].pos.getDist(boxes[j].pos)
			);
			pairs.push_back(newPair);
		}
	}
	// Sort pairs by dist ascending
	sort(pairs.begin(), pairs.end(), [](const Pair& p1, const Pair& p2){
	  return p1.dist < p2.dist;
	});
	// Connect pairs until 1000
	cout << "Connecting pairs...\n";
	int boxesToConnect = boxes.size();
	DSU dsu(boxes.size());
	for(int connections{0}; connections < 1000; connections++){
    Pair& p = pairs[connections];
	  dsu.unite(p.a, p.b);
	}
	sort(dsu.size.begin(), dsu.size.end());
	cout << "Top 3 largest circuits:\n";


	// Count size of each circuit
  map<int,int> counts;
  for(int i=0;i<boxes.size();i++){
      counts[dsu.find(i)]++;
  }

  // Get three largest
  vector<int> sizes;
  for(auto &p: counts) sizes.push_back(p.second);
  sort(sizes.rbegin(), sizes.rend());

	for(int i = 0; i < 3; i++){
	  cout << "#" << i+1 << '\t' << "Circuit(" << sizes[i] << ")\n";
	}
}
