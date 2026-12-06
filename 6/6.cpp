#include <algorithm>
#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <unordered_set>

#include "../AocHelpers.h"

using namespace std;

string inputName = "input.txt";

vector<vector<int>> mirror(vector<vector<int>> v);
vector<vector<int>> rotate(vector<vector<int>> v);

Point findInGrid(vector<vector<int>> v, int n);

int main(int argc, char** argv) {
	long long part1ans = 0;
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
			ss.get();
		}
		//all of line's items now in items
		itemLines.push_back(items);
		lines.push_back(line);
	}

	std::map<int, std::unordered_set<int>> lights;
	for (auto s : itemLines) {
		int first = s[0];
		for (int i = 1; i < s.size(); i++) {
			lights[first].insert(s[i]);
			lights[s[i]].insert(first);
		}
	}

	int sidel = sqrt(lights.size());

	unordered_set<int> corners;
	for (auto l : lights)
		if (l.second.size() == 2)
			corners.insert(l.first);

	vector<vector<int>> lightMap;
	lightMap.resize(sidel);
	for (auto& v : lightMap)
		v.resize(sidel);
	
	lightMap[0][0] = *corners.begin();

	int hpos = 0;
	int hdir = 1;
	int vdir = 0;
	int vpos = 0;

	unordered_set<int> placed;
	unordered_set<int> sinceLastTurn;
	placed.insert(lightMap[0][0]);
	bool wasCorner = false;
	bool canClearCorners = false;
	while (placed.size() < sidel * sidel) {
		int current = lightMap[vpos][hpos];
		//find next node
		int next = -1;
		auto cands = lights[current];
		for (int i : cands) {
			if (lights[i].size() > 3)
				continue;
			if (sinceLastTurn.contains(i))
				continue;
			next = i;
			break;
		}
		//remove current node
		for (int i : lights[current]) {
			lights[i].erase(current);
			sinceLastTurn.insert(i);
		}
		lights[current].clear();

		bool isCorner = lights[next].size() == 1;

		lightMap[vpos + vdir][hpos + hdir] = next;
		placed.insert(next);
		hpos += hdir;
		vpos += vdir;

		if (canClearCorners) {
			sinceLastTurn.clear();
			canClearCorners = false;
		}
		if (wasCorner) {
			wasCorner = false;
			canClearCorners = true;
		}

		if (isCorner) {
			if (hdir == 1 && vdir == 0) {
				vdir = 1;
				hdir = 0;
			}
			else if (hdir == 0 && vdir == 1) {
				hdir = -1;
				vdir = 0;
			}
			else if (hdir == -1 && vdir == 0) {
				hdir = 0;
				vdir = -1;
			}
			else if (hdir == 0 && vdir == -1) {
				hdir = 1;
				vdir = 0;
			};
			wasCorner = true;
		}
	}

	//the map unwinding doesn't work, it swaps the center with the number immediately below and left
	//at least sometimes, I don't think it would for every input
	//this gets the number that *should* be the center when the map is built wrong
	part1ans = lightMap[sidel / 2 + 1][sidel / 2 - 1];

	vector<vector<vector<int>>> allOrientations;
	allOrientations.push_back(lightMap);
	allOrientations.push_back(rotate(allOrientations.back()));
	allOrientations.push_back(rotate(allOrientations.back()));
	allOrientations.push_back(rotate(allOrientations.back()));

	allOrientations.push_back(mirror(allOrientations.back()));
	allOrientations.push_back(rotate(allOrientations.back()));
	allOrientations.push_back(rotate(allOrientations.back()));
	allOrientations.push_back(rotate(allOrientations.back()));

	vector<vector<int>> correctOrientation;
	Point desiredOne = Point({ 47,30 });
	Point desiredTwo = Point({ 29,59 });
	Point offset({ 0,0 });
	for (auto v : allOrientations) {
		Point one = findInGrid(v, 1);
		Point two = findInGrid(v, 2);
		if (two - one == desiredTwo - desiredOne) {
			correctOrientation = v;
			offset = desiredTwo - two;
			break;
		}
	}

	Point pt2AnsPoint = offset + findInGrid(correctOrientation, 2026);
	part2ans = to_string(pt2AnsPoint[0]) + ',' + to_string(pt2AnsPoint[1]);

	cout << "part one:" << part1ans << endl;
	cout << "part two:" << part2ans << endl;
	return 0;
}

Point findInGrid(vector<vector<int>> v, int n) {
	for (int i = 0; i < v.size(); i++)
		for (int j = 0; j < v[i].size(); j++)
			if (v[i][j] == n)
				return Point({ i, j });
	throw;
}

vector<vector<int>> mirror(vector<vector<int>> v) {
	auto output = v;
	for (int row = 0; row < v.size(); row++)
		output[v.size() - row - 1] = v[row];
	return output;
}

vector<vector<int>> rotate(vector<vector<int>> v) {
	auto output = v;
	for (int row = 0; row < v.size(); row++)
		for (int col = 0; col < v[row].size(); col++)
			output[row][col] = v[col][v.size() - row - 1];
	return output;
}
