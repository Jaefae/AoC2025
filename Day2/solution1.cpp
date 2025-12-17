#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

bool isValid(long long);

long long invalidSum(string idStart, string idEnd){
	long long start = stoll(idStart);
	long long end = stoll(idEnd);
	long long sum = 0;
	for(long long i = start; i <= end; i++){
		if(!isValid(i))
			sum += i;
	}
	return sum;
}

bool isValid(long long id){
	string idWord = to_string(id);
	string first = idWord.substr(0, idWord.size()/2);
	string last = idWord.substr(idWord.size()/2);
	if(idWord.size() % 2 == 1) return true;
	if(first == last){
		cout << "Invalid id(" << idWord << ")\n";
		return false;
	}
	return true;
}

int main(int argc, char* argv[]){
	ifstream file(argv[1], ios::in);
	string idStream;
	vector<string> ids;
	if(file.is_open()){
		getline(file, idStream);
	}
	int starting = idStream.size();
	while(idStream.size() > 0){
		cout << "Stream (" << idStream.size() << " bytes) (" << ((starting-idStream.size())/(float)starting)*100 << "\% finished)\n";
		auto commaPos = idStream.find(',');
		auto dashPos = idStream.find('-');
		string numWord;
		if(dashPos == string::npos){
			ids.push_back(idStream);
			cout << "EOF stream reached.\n";
			break;
		}
		if(dashPos < commaPos){
			numWord = idStream.substr(0,dashPos);
			idStream = idStream.substr(dashPos+1);
		} else {
			numWord = idStream.substr(0,commaPos);
			idStream = idStream.substr(commaPos+1);
		}
		ids.push_back(numWord);
	}
	for(int i = 0; i < ids.size(); i++){
		cout << "Id[" << i << "]-> " << ids[i] << endl;
	}
	long long total = 0;
	for(int i = 1; i < ids.size(); i += 2){
		total += invalidSum(ids[i-1], ids[i]);
	}
	std::cout << "Total invalid sum = " << total << '\n';
}
