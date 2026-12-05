#include <string>
#include <sstream>
#include <iostream>

class Button {
public:
	virtual std::string press(std::string s) = 0;

	std::string pressPt2(std::string s) {
		std::string cand = press(s);
		if (cand.size() > 4)
			return s;
		return cand;
	}

	static bool isDiv(std::string s) {
		return s[1] == '/';
	}
	static bool isTimes(std::string s) {
		return s[1] == '*';
	}
	static bool isBksp(std::string s) {
		return s[1] == 'b';
	}
	static bool isAppend(std::string s) {
		return s.length() == 3;
	}
	static bool isSwap(std::string s) {
		return s[2] == '-';
	}
	static bool isOctal(std::string s) {
		return s[1] == 'o';
	}
};

class DivButton : public Button{
	int dividend;
public:
	DivButton(int dividend) : dividend(dividend) {}
	std::string press(std::string s) override {
		return std::to_string(std::stoi(s) / dividend);
	}
};

class TimesButton : public Button {
	int timesby;
public:
	TimesButton(int timesby) : timesby(timesby){}
	std::string press(std::string s) override {
		return std::to_string(std::stoi(s) * timesby);
	}
};

class BkspButton : public Button {
public:
	std::string press(std::string s) override {
		if (s.length() == 1)
			return "0";
		return s.substr(0, s.length() - 1);
	}
};

class AppendButton : public Button {
	std::string toAppend;
public:
	AppendButton(std::string toAppend) : toAppend(toAppend) {}
	std::string press(std::string s) override {
		if (s == "0")
			return toAppend;
		return s + toAppend;
	}
};

class SwapButton : public Button {
	char from;
	char to;
public:
	SwapButton(char from, char to) : from(from), to(to) {}
	std::string press(std::string s) override {
		for (char& c : s)
			if (c == from)
				c = to;
		return s;
	}
};

class OctalButton : public Button {
public:
	std::string press(std::string s) override {
		std::stringstream ss;
		ss << std::oct << std::stoi(s);
		return ss.str();
	}
};
