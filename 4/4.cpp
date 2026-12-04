#include <algorithm>
#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <unordered_set>
#include <cmath>

using namespace std;

string inputName = "input.txt";

int p1min(string s);

int main(int argc, char** argv) {
	long long part1ans = 0;
	long long part2ans = 0;

	fstream inputFile;

	string line;
	vector<string> lines;
	inputFile.open(inputName, ios::in);
	string p2s;
	while (getline(inputFile, line)) {
		std::stringstream ss(line);
		lines.push_back(line);
		p2s += line;
	}

	for (string s : lines)
		part1ans += p1min(s);

	part2ans = p1min(p2s);

	cout << "part one:" << part1ans << endl;
	cout << "part two:" << part2ans << endl;
	return 0;
}


int p1min(string s) {
	for (int l = 1; l <= s.size(); l++) { //try the len l
		//check if each char can be propigated
		for (int i = 0; i < l; i++) {
			std::unordered_set<char> found;
			
			for (int j = i; j < s.size(); j+=l)
				found.insert(s[j]);

			if(!(found.size() == 1 || (found.size() == 2 && found.contains('?'))))
				goto nogo;
		}
		return l;
	nogo:
		l;
	}
	return s.size();
}
