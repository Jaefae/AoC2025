#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <unordered_set>

using namespace std;

struct vec3{
	int x,y,z;
	vec3(int x, int y, int z) : x(x), y(y), z(z) {}
	float getDist(const vec3& other){
		return sqrt(pow(x-other.x, 2) + pow(y-other.y,2) + pow(z-other.z, 2));
	}
	void print(){
		cout << "(" << x << ", " << y << ", " << z << ")";
	}
};

struct box{
	vec3 pos;
	vector<box*> connections;
	box(int x, int y, int z) : pos(x, y, z){}
	bool connected(const box& other){
		for(auto connection: connections){
			if(connection == &other) return true;
		}
		return false;
	}
	void connect(box& other){
		if(!this->connected(other)) connections.push_back(&other);
		if(!other.connected(*this)) other.connections.push_back(this);
	}
};

struct junction{
	vector<box*> boxes;

	bool contains(const box& other){
		for(box* b: boxes){
			if(b == &other) return true;
		}
		return false;
	}
	void print(){
		cout << "Junction(" << boxes.size() << ")\n";
		for(box* b: boxes){
			cout << '\t';
			b->pos.print();
			cout << endl;
		}
	}
};

void collect(box* b, junction& j, unordered_set<box*>& visited){
	if(visited.find(b) != visited.end()) return;
	j.boxes.push_back(b);
	visited.insert(b);

	for(box* c : b->connections){
		collect(c, j, visited);
	}
}

box lineToBox(string& line){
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
	return box(location[0], location[1], location[2]);
}

int main(int argc, char* argv[]){
	ifstream input(argv[1], ios::in);
	if(!input.is_open()){
		cout << "Couldn't open file!" << endl;
		return 1;
	}
	vector<box> boxes;
	string line;
	while(getline(input, line)){
		if(!line.empty())
			boxes.push_back(lineToBox(line));
	}
	for(box& b1: boxes){
		box* closest = nullptr;
		for(box& b2: boxes){
			if(&b1 == &b2) continue;
			if(closest == nullptr){
				closest = &b2;
				continue;
			}
			float dist = b1.pos.getDist(b2.pos);
			if(dist < b1.pos.getDist(closest->pos)) closest = &b2;
		}
		b1.connect(*closest);
		cout << "Connecting box ";
		b1.pos.print();
		cout << " and box ";
		closest->pos.print();
		cout << endl;
	}
	// We now have a vector of boxes with public vector<box*> connections
	// We want to iterate through and collect our junctions
	vector<junction> junctions;
	unordered_set<box*> visited;
	for(box& b: boxes){
		if(visited.find(&b) != visited.end()) continue;
		junction newJunc;
		collect(&b, newJunc, visited);
		junctions.push_back(newJunc);
	}
	cout << "Junctions collected.\n";
	cout << "3 biggest junctions:\n";
	vector<junction*> big3;
	for(auto& j: junctions){
		if(big3.size() < 3) {big3.push_back(&j); continue;}
		for(junction*& big: big3){
			if(j.boxes.size() > big->boxes.size()){
				big = &j;
				break;
			}
		}
	}
	cout << "big3.size(" << big3.size() << ")\n";
	for(junction* j: big3){
		j->print();
	}
}
