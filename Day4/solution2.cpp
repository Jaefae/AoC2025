#include <string>
#include <vector>
#include <fstream>
#include <iostream>


using namespace std;

int getNeighbors(const int x, const int y, vector<string>& rows){
        int totalRolls = 0;
        for(int dy = -1; dy <= 1; dy++){
                if(y + dy < 0 || y + dy >= rows.size()) continue;
                for(int dx = -1; dx <= 1; dx++){
                        if(x + dx < 0 || x + dx >= rows[y + dy].size() || (dy == 0 && dx == 0)) continue;
                        if(rows[y+dy][x+dx] == '@') totalRolls++;
                }
        }
        return totalRolls;
}

int main(int argc, char* argv[]){
        ifstream file(argv[1], ios::in);
        vector<string> rows;
        if(file.is_open()){
                string row;
                while(getline(file, row)){
                        rows.push_back(row);
                }
        }

        int totalRemoved = 0;
		bool oneRemoved = true;
		while(oneRemoved){
			oneRemoved = false;
			for(int y = 0; y < rows.size(); y++){
					for(int x = 0; x < rows[y].size(); x++){
							if(getNeighbors(x, y, rows) < 4 && rows[y][x] == '@'){
								rows[y][x] = '.';
								oneRemoved = true;
								totalRemoved++;
							}
					}
			}
		}

        for(auto row: rows) {
                cout << row << '\n';
        }

        cout << "Total removed rolls: " << totalRemoved << ".\n";
}
