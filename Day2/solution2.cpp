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
	for(int i = 1; i <= idWord.size()/2; i++){
		bool repeated = true;
		if(idWord.size() % i != 0) continue;
		string testFragment = idWord.substr(0, i);
		for(int j = 0; j < idWord.size(); j += i){
			if(idWord.substr(j, i) != testFragment) {
				repeated = false;
				break;
			}
		}
		if(repeated){
			cout << "Invalid id [" << idWord << "]\n";
			return false;
		}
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
                auto commaPos = idStream.find(',');
                auto dashPos = idStream.find('-');
                string numWord;
                if(dashPos == string::npos){
                        ids.push_back(idStream);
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
        long long total = 0;
        for(int i = 1; i < ids.size(); i += 2){
                total += invalidSum(ids[i-1], ids[i]);
        }
        cout << "Total invalid sum = " << total << '\n';
}
