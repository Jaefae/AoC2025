#include <cmath>
#include <utility>
#include <vector>
#include <string>
#include <iostream>

using namespace std;

struct Vec3{
	int x,y,z;
	Vec3(int x, int y, int z) : x(x), y(y), z(z) {}
	float getDist(const Vec3& other){
		return sqrt(pow(x-other.x, 2) + pow(y-other.y,2) + pow(z-other.z, 2));
	}
	void print(){
		cout << "(" << x << ", " << y << ", " << z << ")";
	}
};

struct Box{
	Vec3 pos;
	Box(int x, int y, int z) : pos(x, y, z){}
};

Box lineToBox(string& line){
	size_t nextComma = line.find(',');
	vector<int> location;
	// Get leading x, y;
	while(nextComma != string::npos){
		int num = stoi(line.substr(0, nextComma));
		location.push_back(num);
		line = line.substr(nextComma+1);
		nextComma = line.find(',');
	}
	// Get trailing z
	location.push_back(stoi(line));
	return Box(location[0], location[1], location[2]);
}

struct Pair{
  int a, b;
  float dist;
  Pair(int a, int b, float dist) : a(a), b(b), dist(dist) {}
};

struct DSU {
  vector<int> size, parent;
  DSU(int n) : parent(n), size(n, 1){
    for(int i{0}; i < n; i++) parent[i] = i;
  }
  int find(int x){
    if(parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
  }
  void unite(int a, int b){
    a = find(a);
    b = find(b);
    if(a==b) return;
    if(size[a] < size[b]) swap(a, b);
    parent[b] = a;
    size[a] += size[b];
  }
};
