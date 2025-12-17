#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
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
		int sign = (moves[i][0] == 'L') ? -1 : 1;
		int delta = std::stoi(moves[i].substr(1));

		int newZeroes = std::abs(delta) / 100;
		int preDelta = dial;


		int remainder = std::abs(delta) % 100;

		if(sign == 1){
			if(remainder > (99 - preDelta) && preDelta != 0) newZeroes++;
		} else {
			if(remainder > preDelta && preDelta != 0) newZeroes++;
		}


		dial += delta*sign;
		dial = ((dial % 100) + 100) % 100;

		if(dial == 0 && sign == -1) newZeroes++;

		if(newZeroes > 1 || dial == 0){
			std::cout << preDelta << " -> ";
			std::cout << dial << " (" << moves[i] << " , " << newZeroes << " new zeroes.)\n";
		}

		zeroCount += newZeroes;
	}
	std::cout << "There are a total of " << zeroCount << " zeroes in the sequence.\n";
}
