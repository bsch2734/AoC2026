#include <algorithm>
#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <set>

#include "../AocHelpers.h"

using namespace std;

string inputName = "input.txt";

bool needsConnectionApproachingFrom(char c, Point dir);
long long scoreBoard(map<int, map<int, char>> board, int rows, int cols);
bool canConnectFrom(char c, Point dir);

enum class conState {
	unknown,
	connected,
	disconnected
};

using conBoard = unordered_map<unordered_set<Point>, conState, PointSetHash>;

conState conStateForItems(char first, Point dir, char second);

conBoard conBoardFromBoard(map<int, map<int, char>> board, int rows, int cols);

map<int, map<int, char>> boardFromConBoard(conBoard conBoard, int rows, int cols);

char charForCons(unordered_set<Point> connectedDirs, unordered_set<Point> disconnectedDirs);

conBoard fillAllForced(conBoard board, int rows, int cols);

conBoard fillAll(conBoard board, int rows, int cols);

bool conBoardContainsUnknowns(conBoard board);

bool boardLoopsAt(conBoard board, unordered_set<Point> start);

unordered_set<unordered_set<Point>, PointSetHash> findAllUnknowns(conBoard board, int rows, int cols);

const Point u({ -1, 0 });
const Point d({ 1, 0 });
const Point l({ 0, -1 });
const Point r({ 0, 1 });

unordered_set<Point> dirs{ u,d,l,r };

char charForOpens(unordered_set<Point> ps);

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

	int rows = lines.size();
	int cols = lines[0].size();

	map<int, map<int, char>> board;
	map<int, char> headFoot;
	for (int i = -1; i <= (int) lines.size() + 1; i++)
		headFoot[i] = '#';
	board[-1] = headFoot;
	for (int row = 0; row < rows; row++) {
		board[row][-1] = '#';
		board[row][cols] = '#';
		for (int col = 0; col < cols; col++)
			board[row][col] = lines[row][col];
	}
	board[lines.size()] = headFoot;

	conBoard cb = conBoardFromBoard(board, rows, cols);
	auto v = cb[{Point({2, 1}), Point({ 3,1 })}];
	bool changed = false;
	do {
		changed = false;
		for (int row = 0; row < rows; row++)
			for (int col = 0; col < cols; col++) {
				if (board[row][col] != '.')
					continue;
				unordered_set<Point> opens;
				for (Point dir : dirs)
					if (canConnectFrom(board[row + dir[0]][col + dir[1]], dir))
						opens.insert(dir);

				unordered_set<Point> requireds;
				for (Point dir : dirs)
					if (needsConnectionApproachingFrom(board[row + dir[0]][col + dir[1]], dir))
						requireds.insert(dir);
				if (requireds.size() > 2)
					throw;
				if (requireds.size() == 2) {
					changed = true;
					board[row][col] = charForOpens(requireds);
					continue;
				}
				

				if (opens.size() != 2)
					continue;
				changed = true;
				board[row][col] = charForOpens(opens);
			}
	} while (changed);
	
	cb = fillAll(cb, rows, cols);
	auto board2 = boardFromConBoard(cb, rows, cols);
	part2ans = scoreBoard(board2, rows, cols);

	part1ans = scoreBoard(board, rows, cols);

	conBoard conBoard;

	cout << "part one:" << part1ans << endl;
	cout << "part two:" << part2ans << endl;
	return 0;
}

bool needsConnectionApproachingFrom(char c, Point dir) {
	if (c == '#' || c == '.')
		return false;
	if (c == '7')
		return dir == u || dir == r;
	if (c == 'F')
		return dir == u || dir == l;
	if (c == 'J')
		return dir == d || dir == r;
	if (c == 'L')
		return dir == d || dir == l;
	if (c == '-')
		return dir == l || dir == r;
	if (c == '|')
		return dir == u || dir == d;
	throw;
}

bool canConnectFrom(char c, Point dir) {
	if (c == '#')
		return false;
	if (c == '.')
		return true;
	if (c == '7')
		return dir == u || dir == r;
	if (c == 'F')
		return dir == u || dir == l;
	if (c == 'J')
		return dir == d || dir == r;
	if (c == 'L')
		return dir == d || dir == l;
	if (c == '-')
		return dir == l || dir == r;
	if (c == '|')
		return dir == u || dir == d;
	throw;
}

bool cannConnectTo(char c, Point dir) {
	if (c == '#')
		return false;
	if (c == '.')
		return true;
	if (c == '7')
		return dir == d || dir == l;
	if (c == 'F')
		return dir == d || dir == r;
	if (c == 'J')
		return dir == u || dir == l;
	if (c == 'L')
		return dir == u || dir == r;
	if (c == '-')
		return dir == l || dir == r;
	if (c == '|')
		return dir == u || dir == d;
	throw;
}

char charForOpens(unordered_set<Point> ps) {
	if (ps.size() != 2)
		throw;

	if (ps.contains(u) && ps.contains(d))
		return '|';
	if (ps.contains(u) && ps.contains(r))
		return 'L';
	if (ps.contains(l) && ps.contains(d))
		return '7';
	if (ps.contains(u) && ps.contains(l))
		return 'J';
	if (ps.contains(d) && ps.contains(r))
		return 'F';
	if (ps.contains(l) && ps.contains(r))
		return '-';

	throw;
}

long long scoreBoard(map<int, map<int, char>> board, int rows, int cols) {
	const map<char, int> baseValues(
		{
			{ '|', 2 },
			{ '-', 3 },
			{ 'F', 5 },
			{ '7', 7 },
			{ 'L', 11 },
			{ 'J', 13 },
		}
		);

	long long answer = 0;

	for(int i=0;i<rows;i++)
		for (int j = 0; j < cols; j++) {
			char c = board[i][j];
			long long posFactor = 1 + i + 1000 * j;
			if (c == '#' || c == '.')
				continue;
			answer += posFactor * baseValues.at(c);
		}


	return answer;
}


conBoard conBoardFromBoard(map<int, map<int, char>> board, int rows, int cols) {
	conBoard answer;

	for(int row = 0;row<rows;row++)
		for (int col = 0; col < cols; col++) {
			for (Point d : dirs) {
				Point here({ row, col });
				Point there = here + d;
				char hereChar = board[here[0]][here[1]];
				char thereChar = board[there[0]][there[1]];
				answer[{ here, there }] = conStateForItems(hereChar, d, thereChar);
			}
		}

	return answer;
}

map<int, map<int, char>> boardFromConBoard(conBoard conBoard, int rows, int cols) {
	map<int, map<int, char>> output;
	for (int row = 0; row < rows; row++) {
		for (int col = 0; col < cols; col++) {
			unordered_set<Point> connectedDirs;
			unordered_set<Point> disconnectedDirs;
			for (Point d : dirs) {
				Point here({ row, col });
				Point there = here + d;
				conState stateHereThere = conBoard[{here, there}];
				if (stateHereThere == conState::disconnected)
					disconnectedDirs.insert(d);
				else
					connectedDirs.insert(d);
			}
			output[row][col] = charForCons(connectedDirs, disconnectedDirs);
		}
	}
	return output;
}

conState conStateForItems(char first, Point dir, char second) {
	if (first == '#')
		return conState::disconnected;
	if (string("LJF7-|").find(first) != string::npos)
		return cannConnectTo(first, dir) ? conState::connected : conState::disconnected;
	if (first == '.')
		return canConnectFrom(second, dir) ? conState::unknown : conState::disconnected;
	throw;
}

conBoard fillAllForced(conBoard board, int rows, int cols) {
	bool changed = false;
	do {
		changed = false;
		for(int row = 0;row < rows;row++)
			for (int col = 0; col < cols; col++) {
				Point here({ row, col });
				unordered_set<Point> connectedDirs;
				unordered_set<Point> disconnectedDirs;
				unordered_set<Point> unknownDirs;
				for (Point d : dirs) {
					Point there = here + d;
					unordered_set<Point> hereNThere({ here, there });
					switch (board[hereNThere]) {
					case conState::connected:
						connectedDirs.insert(d);
						break;
					case conState::disconnected:
						disconnectedDirs.insert(d);
						break;
					case conState::unknown:
						unknownDirs.insert(d);
						break;
						throw;
					}
				}

				if (connectedDirs.size() == 2) {
					for (Point dirToUpdate : unknownDirs) {
						changed = true;
						board[{here, here + dirToUpdate}] = conState::disconnected;
					}
					continue;
				}
				if (disconnectedDirs.size() == 2) { //forced piece on other two sides
					for (Point dirToUpdate : unknownDirs) {
						changed = true;
						board[{here, here + dirToUpdate}] = conState::connected;
					}
				}
			}
	} while (changed);
	return board;
}

char charForCons(unordered_set<Point> connectedDirs, unordered_set<Point> disconnectedDirs) {
	if (connectedDirs == unordered_set<Point>({ { u },{ d } }))
		return '|';
	if (connectedDirs == unordered_set<Point>({ { l },{ r } }))
		return '-';
	if (connectedDirs == unordered_set<Point>({ { r },{ d } }))
		return 'F';
	if (connectedDirs == unordered_set<Point>({ { l },{ d } }))
		return '7';
	if (connectedDirs == unordered_set<Point>({ { u },{ l } }))
		return 'J';
	if (connectedDirs == unordered_set<Point>({ { u },{ r } }))
		return 'L';
	if (disconnectedDirs.size() == 4)
		return '#';
	return '.';
}

conBoard fillAll(conBoard board, int rows, int cols) {
	board = fillAllForced(board, rows, cols);
	unordered_set<unordered_set<Point>, PointSetHash> unknowns = findAllUnknowns(board, rows, cols);
	while (unknowns.size() > 0) {
		for (auto unknown : unknowns) {
			//check if this unknown as connected causes a loop
			//if so, it must be unconnected
			//the final connection for the actual loop will be made in fillAllForced()
			auto trialBoard = board;
			trialBoard[unknown] = conState::connected;
			if (boardLoopsAt(trialBoard, unknown))
				board[unknown] = conState::disconnected;
		}

		board = fillAllForced(board, rows, cols);
		unknowns = findAllUnknowns(board, rows, cols);
		std::cout << unknowns.size() << endl;
	}

	return board;
}

unordered_set<unordered_set<Point>, PointSetHash> findAllUnknowns(conBoard board, int rows, int cols) {
	unordered_set<unordered_set<Point>, PointSetHash> answer;
	for (const auto& entry : board)
		if (entry.second == conState::unknown)
			answer.insert(entry.first);
	return answer;
}

bool boardLoopsAt(conBoard board, unordered_set<Point> start) {
	auto it = start.begin();
	Point previousSquare = *it++;
	Point currentSquare = *it++;

	Point startSquare = previousSquare;
	while (currentSquare != startSquare) {
		bool isDeadEnd = true;
		for (Point d : dirs) {
			Point cand = currentSquare + d;
			if (cand == previousSquare)
				continue;
			if (board[{currentSquare, cand}] == conState::connected) {
				previousSquare = currentSquare;
				currentSquare = cand;
				isDeadEnd = false;
				break;
			}
		}
		if (isDeadEnd)
			return false;
	}
	return true;
}
