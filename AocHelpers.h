#include <vector>
#include <utility>
#include <cstdlib>
#include <stdexcept>
#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_set>

long long base10digitCount(long long n) {
    return static_cast<long long>(std::log10(n)) + 1;
}

struct PairHash {
	std::size_t operator()(const std::pair<int, int>& p) const {
		return std::hash<int>()(p.first) ^ (std::hash<int>()(p.second) << 1);
	}
};

class Point {
private:
    std::vector<int> coords;

    void throwIfDimensionMismatch(const Point& other) const {
        if (coords.size() != other.coords.size())
            throw std::invalid_argument("Points have different dimensions");
    }

public:
    Point(std::vector<int> coordinates)
        : coords(coordinates) {
    }

    int dimensions() const {
        return coords.size();
    }

    int& operator[](int i) {
        return coords[i];
    }

    const int& operator[](int i) const {
        return this->operator[](i);
    }

    std::vector<int> coordinates() const {
        return coords;
    }

    Point operator+(const Point& other) const {
        throwIfDimensionMismatch(other);

        Point result = *this;
        result += other;
        return result;
    }

    Point& operator+=(const Point& other) {
        throwIfDimensionMismatch(other);

        for (size_t i = 0; i < coords.size(); ++i)
            coords[i] += other.coords[i];

        return *this;
    }
    
    Point operator-(const Point& other) const {
        throwIfDimensionMismatch(other);

        Point result = *this;
        result -= other;
        return result;
    }

    Point& operator-=(const Point& other) {
        throwIfDimensionMismatch(other);

        for (size_t i = 0; i < coords.size(); ++i)
            coords[i] -= other.coords[i];

        return *this;
    }

    int manhattanDistance(const Point& other) const {
        throwIfDimensionMismatch(other);

        int distance = 0;
        for (size_t i = 0; i < coords.size(); ++i)
            distance += std::abs(coords[i] - other.coords[i]);

        return distance;
    }

    bool operator==(const Point& other) const {
        return coords == other.coords;
    }

    bool operator!=(const Point& other) const {
        return !(*this == other);
    }

    bool operator<(const Point& other) const {
        return coords < other.coords;
    }
};

std::vector<std::string> padInput(const std::vector<std::string>& input, char paddingChar = '#', int paddingThickness = 1) {
    int maxLen = 0;
    std::vector<std::string> padded;
    padded.reserve(input.size() + 2 * paddingThickness);
    for (int i = 0; i < paddingThickness; i++)
        padded.push_back("");
    std::string padding(paddingThickness, paddingChar);
    for (std::string s : input) {
        maxLen = std::max(maxLen, (int)s.size());
        padded.push_back(padding + s + padding);
    }
    std::string topBottom(maxLen + 2 * paddingThickness, paddingChar);
    for (int i = 0; i < paddingThickness; i++)
        padded[i] = topBottom;
    for (int i = 0; i < paddingThickness; i++)
        padded.push_back(topBottom);

    return padded;
}

namespace std {
template<>
struct hash<Point> {
    size_t operator()(const Point& p) const {
        size_t seed = 0;

        for (int coord : p.coordinates())
            seed ^= std::hash<int>{}(coord)
                + 0x9e3779b9
                + (seed << 6)
                + (seed >> 2);
        return seed;
    }
};
}

struct PointSetHash {
    size_t operator()(const std::unordered_set<Point>& points) const {
        size_t xorHash = 0;
        size_t sumHash = 0;

        for (const Point& point : points) {
            const size_t h = std::hash<Point>{}(point);
            xorHash ^= h;
            sumHash += h;
        }

        return xorHash ^ (sumHash << 1) ^ (points.size() << 2);
    }
};
