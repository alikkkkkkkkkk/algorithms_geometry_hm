//Ссылка: https://contest.yandex.ru/contest/89569/run-report/157078030/

//Исходный код:

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

struct Point {
    long long x, y;
    Point(long long x, long long y) : x(x), y(y) {}
};

long long cross(const Point& a, const Point& b, const Point& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

bool is_on_segment(const Point& a, const Point& b, const Point& p) {
    if (cross(a, b, p) != 0) return false;
    return min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) &&
           min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}

bool is_p_cross(const Point& p, Point p1, Point p2) {
    bool above1 = (p1.y > p.y);
    bool above2 = (p2.y > p.y);

    if (above1 == above2) return false;

    if (p1.y > p2.y) swap(p1, p2);

    long long left  = (p1.x - p.x) * (p2.y - p1.y);
    long long right = (p2.x - p1.x) * (p.y - p1.y);

    return (left + right > 0);
}

bool is_p_inside(const Point& p, const vector<Point>& poly) {
    int counter = 0;
    int n = (int)poly.size();

    for (int i = 0; i < n; ++i) {
        const Point& p1 = poly[i];
        const Point& p2 = poly[(i + 1) % n];

        if (is_on_segment(p1, p2, p)) return true;

        if (is_p_cross(p, p1, p2)) {
            counter++;
        }
    }

    return (counter % 2 == 1);
}

int main() {
    int n;
    long long x, y;
    cin >> n >> x >> y;
    Point p(x, y);

    vector<Point> poly;
    poly.reserve(n);

    for (int i = 0; i < n; ++i) {
        long long xx, yy;
        cin >> xx >> yy;
        poly.emplace_back(xx, yy);
    }

    cout << (is_p_inside(p, poly) ? "YES\n" : "NO\n");
    return 0;
}
