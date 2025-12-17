#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

int getMax(string bank){
	int largest;
	for(int i = 0; i < bank.size(); i++){
		for(int j = i + 1; j < bank.size(); j++){
			int num = (bank[i] - '0') * 10 + (bank[j] - '0');
			largest = num > largest ? num : largest;
		}
	}
	return largest;
}


int main(int argc, char* argv[]){
	ifstream file(argv[1], ios::in);
	string line;
	vector<string> banks;
	while(getline(file, line)){
		banks.push_back(line);
	}
	int totalJoltage = 0;
	for(string bank : banks){
		int joltage = getMax(bank);
		totalJoltage += joltage;
		cout << bank << "-> " << joltage << ", sum(" << totalJoltage << ")\n";
	}
}
