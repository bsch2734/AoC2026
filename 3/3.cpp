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

	for (int i = 0; i < lines.size(); i++)
		for (int j = 0; j < lines[i].size(); j++)
			if (lines[i][j] == '.')
				continue;
			else
				for (int ur = j + 1; ur < lines[i].size(); ur++)
					if (lines[i][ur] == '.')
						continue;
					else
						//found a top
						for (int b = i + 1; b < lines.size(); b++)
							if (lines[b][j] == '#' && lines[b][ur] == '#')
								if (b - i == ur - j)
									part1ans++;
	
	std::vector<Point> allPoints;
	for (int i = 0; i < lines.size(); i++)
		for (int j = 0; j < lines[i].size(); j++)
			if(lines[i][j] == '#')
				allPoints.push_back(Point({ i, j }));

	int jSize = lines[0].size();
	int iSize = lines.size();

	for (Point a : allPoints)
		for (Point b : allPoints) {
			if (a == b)
				continue;
			Point i = b - a;
			Point c(a + Point({ i[1], -i[0] }));
			if (c[0] < 0 || c[0] >= iSize || c[1] < 0 || c[1] >= jSize)
				continue;
			if (lines[c[0]][c[1]] != '#')
				continue;
			Point d = b + c - a;
			if (d[0] < 0 || d[0] >= iSize || d[1] < 0 || d[1] >= jSize)
				continue;
			if (lines[d[0]][d[1]] != '#')
				continue;
			part2ans++;
		}

	part2ans /= 4;

	cout << "part one:" << part1ans << endl;
	cout << "part two:" << part2ans << endl;
	return 0;
}
