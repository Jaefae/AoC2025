#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

long long getMax(string bank){
        int offset = 0;
		std::vector<int> batteries;
		while(batteries.size() != 12){
			int largest = 0;
			for(int i = offset; i < bank.size()-(11 - batteries.size()); i++){
				int num = bank[i] - '0';
				if(num > largest){
					largest = num;
					offset = i+1;
				}
        	}
			batteries.push_back(largest);
		}
	long long sum = 0;
	for(int power = 0; power < batteries.size(); power++){
		sum += batteries[11-power] * pow(10, power);
	}
	return sum;
}


int main(int argc, char* argv[]){
        ifstream file(argv[1], ios::in);
        string line;
        vector<string> banks;
        while(getline(file, line)){
                banks.push_back(line);
        }
        long long totalJoltage = 0;
        for(string bank : banks){
                long long joltage = getMax(bank);
                totalJoltage += joltage;
                cout << bank << "-> " << joltage << ", sum(" << totalJoltage << ")\n";
        }
}
