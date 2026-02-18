//Ссылка: https://contest.yandex.ru/contest/89569/run-report/157172767/

//Исходный код:

#include <bits/stdc++.h>
using namespace std;

struct Point {
    long long x, y;
    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

static inline long long cross(const Point& a, const Point& b, const Point& c) {
    long long x1 = b.x - a.x;
    long long y1 = b.y - a.y;
    long long x2 = c.x - a.x;
    long long y2 = c.y - a.y;
    return x1 * y2 - y1 * x2;
}

static inline long long dist2(const Point& a, const Point& b) {
    long long dx = a.x - b.x;
    long long dy = a.y - b.y;
    return dx * dx + dy * dy;
}

vector<Point> convex_hull(vector<Point> pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());

    int n = pts.size();
    if (n <= 1) return pts;

    vector<Point> lower, upper;
    lower.reserve(n);
    upper.reserve(n);

    // ищем нижнюю оболочку в алгоритме эндрю
    for (int i = 0; i < n; i++) {
        while (lower.size() >= 2 &&
               cross(lower[lower.size()-2], lower.back(), pts[i]) <= 0) {
            lower.pop_back();
        }
        lower.push_back(pts[i]);
    }

    // а тут уже верхнюю, чтоб их потом соединить
    for (int i = n - 1; i >= 0; i--) {
        while (upper.size() >= 2 &&
               cross(upper[upper.size()-2], upper.back(), pts[i]) <= 0) {
            upper.pop_back();
        }
        upper.push_back(pts[i]);
    }

    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());

    return lower;
}

long long diameter_squared_convex_polygon(const vector<Point>& p) {
    int m = p.size();
    if (m <= 1) return 0;
    if (m == 2) return dist2(p[0], p[1]);

    auto area2 = [&](int i, int k, int j) -> long long {
        long long v = cross(p[i], p[k], p[j]);
        return llabs(v);
    };

    long long ans = 0;
    int j = 1;

    for (int i = 0; i < m; i++) {
        int ni = (i + 1) % m;

        while (true) {
            int nj = (j + 1) % m;
            if (area2(i, ni, nj) > area2(i, ni, j))
                j = nj;
            else
                break;
        }

        ans = max(ans, dist2(p[i], p[j]));
        ans = max(ans, dist2(p[ni], p[j]));
    }

    return ans;
}

int main() {
    int N;
    cin >> N;

    vector<Point> pts(N);
    for (int i = 0; i < N; i++) {
        cin >> pts[i].x >> pts[i].y;
    }

    vector<Point> hull = convex_hull(pts);
    long long ans = diameter_squared_convex_polygon(hull);

    cout << ans << "\n";
    return 0;
}
