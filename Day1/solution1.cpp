#include <iostream>
#include <fstream>
#include <string>
int main(int argc, char* argv[]){
	std::ifstream file(argv[1], std::ios_base::in);
	std::vector<std::string> moves;
	std::string temp;
	if(file.is_open()){
		while(std::getline(file, temp)){
			moves.push_back(temp);
	}
	
	}
	int dial = 50;
	int zeroCount = 0;
	for(int i = 0; i < moves.size(); i++){
		int sign = 1;
		if(moves[i][0] == 'L') sign = -1;
		std::cout << dial << " -> ";
		int delta = std::stoi(moves[i].substr(1));
		dial += delta*sign;
		if(dial < 0) {
			dial = 100 + dial;
		}
		dial = dial % 100;

		std::cout << dial << " (" << moves[i] << ")\n";
		if(dial == 0) zeroCount ++;
	}
	std::cout << "There are a total of " << zeroCount << " zeroes in the sequence.\n";
}
