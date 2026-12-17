#include <vector>
#include <algorithm>
#include <iostream>

struct Point {
    int x;
    int y;

    bool operator<(const Point& o) {
        return std::tie(x, y) < std::tie(o.x, o.y);
    }
};


int main() {
    std::vector<Point> arr;
    arr.push_back(Point{1,0});
    arr.push_back(Point{0,0});
    arr.push_back(Point{0,1});
    arr.push_back(Point{1,1});
    std::sort(arr.begin(), arr.end());
    for (const auto& p : arr) { std::cout << p.x << " " << p.y << std::endl;}
}