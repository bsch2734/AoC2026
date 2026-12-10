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

string reverse(string s);

long long firstTriNLargerThan(long long i);

long long tri(int n);

long long stepBack(long long n, int seedl);

char charAt(long long pos, const string& seed);

int main(int argc, char** argv) {
	string part1ans;
	string part2ans;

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

	string seed = lines[0].substr(6);
	int start = stoi(lines[1].substr(16));
	int len = stoi(lines[2].substr(17));

	string extended = seed;
	int i = 1;
	while (extended.size() < start + len) {
		extended += reverse(extended.substr(i - 1, i));
		i++;
	}

	part1ans = extended.substr(start - 1, len);

	long long p2start = 100000000000000 + start;

	for (int i = 0; i < len; i++)
		part2ans += charAt(i + p2start, seed);

	cout << "part one:" << part1ans << endl;
	cout << "part two:" << part2ans << endl;
	return 0;
}

long long tri(int n) {
	static vector<long long> tris({0, 1});
	if (tris.size() - 1 >= n)
		return tris[n];
	else
		for (int i = tris.size(); i <= n; i++)
			tris.push_back(tris.back() + i);
	return tris.back();
}

long long firstTriNLargerThan(long long i) {
	int answer = 0;
	while (tri(++answer) < i);
	return answer;
}

long long stepBack(long long n, int seedl) {
	n -= seedl;
	long long n2 = firstTriNLargerThan(n);
	long long offset = n - tri(n2 - 1) - 1;	
	return n2 * 2 - offset - 1;
}

char charAt(long long pos, const string& seed) {
	while (pos > seed.size())
		pos = stepBack(pos, seed.size());
	return seed[pos - 1];
}

string reverse(string s) {
	std::reverse(s.begin(), s.end());
	return s;
}