//Вот ссылка: https://contest.yandex.ru/contest/89109/run-report/156019884/

//Не очень понял условие, поэтому на всякий случай оставлю и код решения здесь.

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

struct Point {
    long long x, y;

    Point(int xx, int yy) : x(xx), y(yy) {}

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }

    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};

static vector<Point> Reader(int n) {
    vector<Point> pts;
    pts.reserve(n);
    for (int i = 0; i != n; ++i) {
        int xx, yy;
        cin >> xx >> yy;
        pts.emplace_back(xx, yy);
    }
    return pts;
}

static void SortAndUnique(vector<Point>& pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
}

static __int128 Cross(const Point& a, const Point& b, const Point& c) {
    __int128 abx = static_cast<__int128>(b.x) - a.x;
    __int128 aby = static_cast<__int128>(b.y) - a.y;
    __int128 acx = static_cast<__int128>(c.x) - a.x;
    __int128 acy = static_cast<__int128>(c.y) - a.y;
    return abx * acy - aby * acx;
}

static long double Dist(const Point& a, const Point& b) {
    long double dx = static_cast<long double>(a.x) - b.x;
    long double dy = static_cast<long double>(a.y) - b.y;
    return sqrtl(dx * dx + dy * dy);
}

static void AddPointToHull(vector<Point>& hull, const Point& p) {
    while (hull.size() >= 2 &&
           Cross(hull[hull.size() - 2], hull[hull.size() - 1], p) <= 0) {
        hull.pop_back();
    }
    hull.push_back(p);
}

static vector<Point> BuildHalfHull(const vector<Point>& pts, bool reversed) {
    vector<Point> hull;
    hull.reserve(pts.size());

    if (!reversed) {
        for (const Point& p : pts) {
            AddPointToHull(hull, p);
        }
    } else {
        for (int i = static_cast<int>(pts.size()) - 1; i >= 0; --i) {
            AddPointToHull(hull, pts[i]);
        }
    }

    return hull;
}

static vector<Point> ConvexHull(vector<Point> pts) {
    SortAndUnique(pts);
    if (pts.size() <= 1) return pts;

    vector<Point> lower = BuildHalfHull(pts, false);
    vector<Point> upper = BuildHalfHull(pts, true);

    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

static long double Perimeter(const vector<Point>& poly) {
    int m = static_cast<int>(poly.size());
    if (m < 2) return 0.0L;

    long double res = 0.0L;
    for (int i = 0; i < m; ++i) {
        res += Dist(poly[i], poly[(i + 1) % m]);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Point> pts = Reader(n);
    vector<Point> hull = ConvexHull(pts);

    cout << fixed << setprecision(20) << Perimeter(hull) << '\n';
    return 0;
}
