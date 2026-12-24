#include <algorithm>
#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <unordered_set>
#include <queue>

#include "../AocHelpers.h"

using namespace std;

string inputName = "input.txt";

long long solveRegion(vector<string> region);
long long solveRegionPt2(vector<string> region);

const Point u({ -1, 0 });
const Point d({ 1, 0 });
const Point l({ 0, -1 });
const Point r({ 0, 1 });

unordered_set<Point> dirs{ u,d,l,r };

vector<vector<int>> ditka(vector<string> region, Point start);

vector<vector<int>> addDitkas(vector< vector<vector<int>>> ditkas);

int h(vector<vector<int>> distances, vector<Point> bots);

vector<Point> moveBots(vector<string> region, vector<Point> bots, Point dir);

vector<vector<Point>> reconstructPath(map<vector<Point>, vector<Point>> cameFrom, vector<Point> current);

vector<vector<Point>> aStar(vector<vector<int>> distances, vector<string> region, vector<Point> shelters, vector<Point> robots);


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

	vector<vector<string>> regions;
	regions.push_back({});
	for (string line: lines) {
		if (line.empty()) {
			regions.push_back({});
			continue;
		}
		regions.back().push_back(line);
	}

	part1ans = 1;
	for (auto r : regions)
		part1ans *= solveRegion(r);

	part2ans = 1;
	for (auto r : regions) {
		int i = solveRegionPt2(r);
		cout << i << endl;
		part2ans *= i;
	}

	cout << "part one:" << part1ans << endl;
	cout << "part two:" << part2ans << endl;
	return 0;
}


long long solveRegion(vector<string> region) {
	vector<Point> robots;
	vector<Point> shelters;
	for (int i = 0; i < region.size(); i++)
		for (int j = 0; j < region[i].size(); j++)
			if (region[i][j] == '#')
				continue;
			else {

				if (region[i][j] == '@')
					robots.push_back(Point({ i,j }));
				else if (region[i][j] == 'S')
					shelters.push_back(Point({ i,j }));
				region[i][j] = '.';
			}
	if (robots.size() != shelters.size())
		throw;
	long long answer = 0;
	for (int rnum = 0; rnum < robots.size(); rnum++) {
		auto dm = ditka(region, robots[rnum]);
		int dj = dm[shelters[rnum][0]][shelters[rnum][1]];
		answer += dj;
	}
	return answer;
}


vector<vector<int>> ditka(vector<string> region, Point start) {
	vector<vector<int>> distances;
	vector<Point> q;
	distances.resize(region.size());
	for (vector<int>& v : distances)
		v.resize(region[0].size());
	for (int i = 0; i < distances.size(); i++)
		for (int j = 0; j < distances[0].size(); j++) {
			if (region[i][j] == '.')
				q.push_back(Point({ i,j }));
			distances[i][j] = INT_MAX;
		}
	distances[start[0]][start[1]] = 0;
	while (q.size()) {
		int uIdx = -1;
		int uMin = INT_MAX;
		for (int i = 0; i < q.size(); i++) {
			if (distances[q[i][0]][q[i][1]] < uMin) {
				uIdx = i;
				uMin = distances[q[i][0]][q[i][1]];
			}
		}
		if (uIdx == -1)
			break; //the rest cannot be reaches, finished
		Point closest = q[uIdx];
		q.erase(q.begin() + uIdx);

		for (Point d : dirs) {
			Point neighbor = d + closest;
			if (region[neighbor[0]][neighbor[1]] != '.')
				continue;
			if (uMin + 1 < distances[neighbor[0]][neighbor[1]])
				distances[neighbor[0]][neighbor[1]] = uMin + 1;
		};
	}

	return distances;
}

long long solveRegionPt2(vector<string> region) {
	vector<Point> robots;
	vector<Point> shelters;
	for (int i = 0; i < region.size(); i++)
		for (int j = 0; j < region[i].size(); j++)
			if (region[i][j] == '#')
				continue;
			else {
				if (region[i][j] == '@')
					robots.push_back(Point({ i,j }));
				else if (region[i][j] == 'S')
					shelters.push_back(Point({ i,j }));
				region[i][j] = '.';
			}
	if (robots.size() != shelters.size())
		throw;

	vector<vector<vector<int>>> ditkaList;
	for (int i = 0; i < robots.size(); i++)
		ditkaList.push_back(ditka(region, shelters[i]));
	
	auto allDitkas = addDitkas(ditkaList);

	auto path = aStar(allDitkas, region, shelters, robots);
	return path.size() - 1;
}

vector<Point> moveBots(vector<string> region, vector<Point> bots, Point dir) {
	for (Point& bot : bots) {
		Point newPos = bot + dir;
		if (region[newPos[0]][newPos[1]] == '.')
			bot = newPos;
	}
	return bots;
}

int h(vector<vector<int>> distances, vector<Point> bots) {
	int worst = INT_MIN;

	for (auto bot : bots) {
		int worstCand = distances[bot[0]][bot[1]];
		if (worstCand > worst)
			worst = worstCand;
	}
	return worst;
}

vector<vector<int>> addDitkas(vector<vector<vector<int>>> ditkas) {
	vector<vector<int>> output = ditkas[0];
	for (int i = 0; i < ditkas[0].size(); i++)
		for (int j = 0; j < ditkas[0][i].size(); j++) {
			int lowest = INT_MAX;
			for (auto ditka : ditkas)
				if (ditka[i][j] < lowest)
					lowest = ditka[i][j];
			output[i][j] = lowest;
		}
	return output;
}

vector<vector<Point>> aStar(vector<vector<int>> distances, vector<string> region, vector<Point> shelters, vector<Point> robots) {
	auto cmp = [](const std::pair<vector<Point>, int>& a, const std::pair<vector<Point>, int>& b) {
		return a.second > b.second;
		};
	priority_queue<
		pair<vector<Point>, int>,
		vector<pair<vector<Point>, int>>,
		decltype(cmp)> 
		openSet;
	auto startH = h(distances, robots);
	openSet.push({ robots, h(distances, robots) });
	map<vector<Point>, vector<Point>> cameFrom;
	map<vector<Point>, int> gScore;
	gScore.insert({ robots, 0 });
	map<vector<Point>, int> fScore;
	fScore.insert({ robots, startH });
	while (openSet.size()) {
		vector<Point> current = openSet.top().first;
		if(openSet.top().second > fScore.at(current)){
			openSet.pop();
			continue;
		}
		if (current == shelters)
			return reconstructPath(cameFrom, current);
		openSet.pop();
		for (auto d : dirs) {
			auto neighbor = moveBots(region, current, d);
			if (neighbor == current)
				continue;

			int tentativeGScore = 1 + gScore.at(current);
			int neighborGScore;
			auto gs = gScore.find(neighbor);
			if (gs == gScore.end())
				neighborGScore = INT_MAX;
			else
				neighborGScore = gs->second;

			if (tentativeGScore < neighborGScore) {
				cameFrom[neighbor] = current;
				gScore[neighbor] = tentativeGScore;
				int neighborH = h(distances, neighbor);
				int neighborFScore = tentativeGScore + neighborH;
				fScore[neighbor] = neighborFScore;
				openSet.push({ neighbor, neighborFScore });
			}
		}
	}
	throw;
}

vector<vector<Point>> reconstructPath(map<vector<Point>, vector<Point>> cameFrom, vector<Point> current) {
	vector<vector<Point>> totalPath = { current };
	while (cameFrom.contains(current)) {
		current = cameFrom.at(current);
		totalPath.insert(totalPath.begin(), current);
	}
	return totalPath;
}
