#include <algorithm>
#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <unordered_set>
#include "../AocHelpers.h"
#include "Button.h"

using namespace std;

string inputName = "input.txt";

Button* makeButton(std::string text);

std::unordered_set<int> getWithNPresses(const vector<Button*>& buttons, int n, string start);
std::unordered_set<string> pressAllOnce(const vector<Button*>& buttons, unordered_set<string> start);

int main(int argc, char** argv) {
	long long part1ans = 0;
	long long part2ans = 0;

	fstream inputFile;

	string line;
	vector<string> lines;
	vector<vector<string>> itemLines;
	inputFile.open(inputName, ios::in);
	while (getline(inputFile, line)) {
		//for each input line
		vector<string> items;
		std::stringstream ss(line);
		string item;
		while (ss >> item) {
			items.push_back(item);
		}
		//all of line's items now in items
		itemLines.push_back(items);
		lines.push_back(line);
	}

	std::vector<Button*> buttons;

	for (auto d : itemLines[0])
		buttons.push_back(makeButton(d));

	std::unordered_set<int> allInts;
	for (int i = 1; i <= 3; i++) {
		auto newInts = getWithNPresses(buttons, i, "0");
		for (auto j : newInts)
			allInts.insert(j);
	}

	for (int i : allInts)
		part1ans += i;

	std::unordered_set<string> allStringsP2;
	int pSize = 0;
	allStringsP2.insert("0");
	while (pSize != allStringsP2.size()) {
		pSize = allStringsP2.size();
		allStringsP2 = pressAllOnce(buttons, allStringsP2);
	}

	for (auto s : allStringsP2)
		part2ans += stoi(s);


	cout << "part one:" << part1ans << endl;
	cout << "part two:" << part2ans << endl;
	return 0;
}

Button* makeButton(std::string text) {
	if (Button::isAppend(text))
		return new AppendButton(string(1, text[1]));
	if (Button::isDiv(text))
		return new DivButton(stoi(string(1, text[2])));
	if (Button::isTimes(text))
		return new TimesButton(stoi(string(1, text[2])));
	if (Button::isBksp(text))
		return new BkspButton();
	if (Button::isSwap(text))
		return new SwapButton(text[1], text[4]);
	if (Button::isOctal(text))
		return new OctalButton();
	throw;
}

std::unordered_set<int> getWithNPresses(const vector<Button*>& buttons, int n, string start) {
	std::unordered_set<int> answer;
	if (n == 0) {
		answer.insert(stoi(start));
		return answer;
	}

	for (Button* b : buttons)
		for (auto next : getWithNPresses(buttons, n - 1, b->press(start)))
			answer.insert(next);

	return answer;
}

std::unordered_set<string> pressAllOnce(const vector<Button*>& buttons, unordered_set<string> start) {
	auto end = start;
	for (Button* b : buttons)
		for (string s : start)
			end.insert(b->pressPt2(s));
	return end;
}
