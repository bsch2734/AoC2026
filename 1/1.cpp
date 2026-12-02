#include <algorithm>
#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <unordered_set>

//#include "../AocHelpers.h"

using namespace std;

string inputName = "input.txt";

int main(int argc, char** argv) {
	long long part1ans = 0;
	long long part2ans = 0;

	fstream inputFile;
	
	std::map<int, int> counts;

	string line;
	inputFile.open(inputName, ios::in);
	while (getline(inputFile, line)) {
		//for each input line
		counts[stoi(line)]++;
	}

	std::vector<std::pair<int, int>> sortedCounts(counts.begin(), counts.end());
	std::sort(sortedCounts.begin(), sortedCounts.end(), [](const auto& a, const auto& b) {
		return a.second > b.second;
		});

	part1ans = sortedCounts[0].first * sortedCounts[1].first * sortedCounts[2].first;

	std::sort(sortedCounts.begin(), sortedCounts.end(), [](const auto& a, const auto& b) {
		return a.second < b.second;
		});

	part2ans = sortedCounts[0].first * sortedCounts[1].first * sortedCounts[2].first;
	

	cout << "part one:" << part1ans << endl;
	cout << "part two:" << part2ans << endl;
	return 0;
}

//not 252
