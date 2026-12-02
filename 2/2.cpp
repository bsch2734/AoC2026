#include <algorithm>
#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <unordered_set>

using namespace std;

string inputName = "input.txt";

int jumpd(char from, char to);

int main(int argc, char** argv) {
	long long part1ans = 0;
	long long part2ans = 0;

	fstream inputFile;

	string line;
	vector<string> lines;
	vector<vector<int>> itemLines;
	inputFile.open(inputName, ios::in);
	while (getline(inputFile, line)) {
		//for each input line
		vector<int> items;
		std::stringstream ss(line);
		int item;
		while (ss >> item) {
			items.push_back(item);
		}
		//all of line's items now in items
		itemLines.push_back(items);
		lines.push_back(line);
	}

	char last = 'r';
	for (char c : lines[0]) {
		part1ans += jumpd(last, c);
		last = c;
	}

	string p2line = lines[0];
	last = 'r';
	while (p2line.size()){
		int maxd = 0;
		int cidx = 0;
		for (int j = 0; j < p2line.size(); j++) {
			char c = p2line[j];
			int t = jumpd(last, c);
			if (t > maxd) {
				maxd = t;
				cidx = j;
			}
		}
		last = p2line[cidx];
		part2ans += maxd;
		p2line.erase(p2line.begin() + cidx);
	}

	cout << "part one:" << part1ans << endl;
	cout << "part two:" << part2ans << endl;
	return 0;
}


int jumpd(char from, char to) {
	string order = "roygbvroygbv";
	int s = order.find(from);
	int e = order.find(to, s + 1);
	return e - s;
}
