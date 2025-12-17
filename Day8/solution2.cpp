#include <fstream>
#include <algorithm>
#include "tools.cpp"
#include <iostream>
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
	for(Pair& p: pairs){
	  int aRoot = dsu.find(p.a);
	  int bRoot = dsu.find(p.b);
    if(aRoot != bRoot){
      boxesToConnect--;
      dsu.unite(p.a, p.b);
      if(boxesToConnect == 1){
        cout << "Last 2 boxes to merge:\n";
        boxes[p.a].pos.print();
        cout << endl;
        boxes[p.b].pos.print();
        cout << endl;
        long long product =  (long long) boxes[p.a].pos.x * (long long) boxes[p.b].pos.x ;
        cout << "Product = " << product << endl;
      }
    }
	}
}
