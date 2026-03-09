//https://contest.yandex.ru/contest/89997/run-report/158265955/

#include <iostream>
#include <vector>
#include <array>
#include <unordered_map>
#include <algorithm>

using std::array;
using std::cin;
using std::cout;
using std::swap;
using std::unordered_map;
using std::vector;

struct Vec3 {
    long long x;
    long long y;
    long long z;

    Vec3() : x(0), y(0), z(0) {}
    Vec3(long long x_, long long y_, long long z_) : x(x_), y(y_), z(z_) {}
};

Vec3 operator+(const Vec3& a, const Vec3& b) {
    return Vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

Vec3 operator-(const Vec3& a, const Vec3& b) {
    return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

Vec3 operator*(const Vec3& a, long long k) {
    return Vec3(a.x * k, a.y * k, a.z * k);
}

Vec3 Cross(const Vec3& a, const Vec3& b) {
    return Vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

long long Dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

long long Orient(const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& d) {
    return Dot(Cross(b - a, c - a), d - a);
}

long long OrientWithInside(
    const Vec3& a,
    const Vec3& b,
    const Vec3& c,
    const Vec3& insideSum,
    long long insideDen
) {
    return Dot(Cross(b - a, c - a), insideSum - a * insideDen);
}

struct Vertex {
    int pointId;
    int incidentEdge;
    bool alive;

    Vertex() : pointId(-1), incidentEdge(-1), alive(true) {}
};

struct HalfEdge {
    int origin;
    int twin;
    int next;
    int prev;
    int face;
    bool alive;

    HalfEdge() : origin(-1), twin(-1), next(-1), prev(-1), face(-1), alive(true) {}
};

struct Face {
    int edge;
    bool alive;

    Face() : edge(-1), alive(true) {}
};

class DCELHull3D {
public:
    explicit DCELHull3D(const vector<Vec3>& points)
        : pts(points), insideDen(1) {
        InitializeVertices();
        ReserveEdgeMap();
    }

    void Build() {
        array<int, 4> base = FindInitialTetrahedron();
        SetInsidePoint(base);
        MarkBaseVertices(base);
        BuildInitialHull(base);

        for (int p = 0; p < static_cast<int>(pts.size()); ++p) {
            if (isBase[p]) {
                continue;
            }
            AddPointToHull(p);
        }
    }

    vector<array<int, 3>> GetAnswerFaces() const {
        vector<array<int, 3>> result;
        CollectAliveFaces(result);
        std::sort(result.begin(), result.end());
        return result;
    }

private:
    vector<Vec3> pts;
    vector<Vertex> vertices;
    vector<HalfEdge> edges;
    vector<Face> faces;
    unordered_map<long long, int> edgeMap;

    Vec3 insideSum;
    long long insideDen;
    vector<char> isBase;

private:
    void InitializeVertices() {
        int n = static_cast<int>(pts.size());
        vertices.assign(n, Vertex());
        for (int i = 0; i < n; ++i) {
            vertices[i].pointId = i;
        }
        isBase.assign(n, 0);
    }

    void ReserveEdgeMap() {
        edgeMap.reserve(100000);
    }

    static long long MakeEdgeKey(int u, int v) {
        return (static_cast<long long>(u) << 32) ^ static_cast<unsigned int>(v);
    }

    int Destination(int e) const {
        return edges[edges[e].next].origin;
    }

    array<int, 3> FaceVertices(int f) const {
        int e0 = faces[f].edge;
        int e1 = edges[e0].next;
        int e2 = edges[e1].next;
        return {edges[e0].origin, edges[e1].origin, edges[e2].origin};
    }

    bool PointsDifferent(int a, int b) const {
        return pts[a].x != pts[b].x || pts[a].y != pts[b].y || pts[a].z != pts[b].z;
    }

    bool NotCollinear(int a, int b, int c) const {
        Vec3 cr = Cross(pts[b] - pts[a], pts[c] - pts[a]);
        return cr.x != 0 || cr.y != 0 || cr.z != 0;
    }

    bool NotCoplanar(int a, int b, int c, int d) const {
        return Orient(pts[a], pts[b], pts[c], pts[d]) != 0;
    }

    array<int, 4> FindInitialTetrahedron() const {
        int n = static_cast<int>(pts.size());
        int i0 = 0;
        int i1 = -1;
        int i2 = -1;
        int i3 = -1;

        for (int i = 1; i < n; ++i) {
            if (PointsDifferent(i0, i)) {
                i1 = i;
                break;
            }
        }

        for (int i = 0; i < n; ++i) {
            if (i == i0 || i == i1) {
                continue;
            }
            if (NotCollinear(i0, i1, i)) {
                i2 = i;
                break;
            }
        }

        for (int i = 0; i < n; ++i) {
            if (i == i0 || i == i1 || i == i2) {
                continue;
            }
            if (NotCoplanar(i0, i1, i2, i)) {
                i3 = i;
                break;
            }
        }

        return {i0, i1, i2, i3};
    }

    void SetInsidePoint(const array<int, 4>& base) {
        insideSum = pts[base[0]] + pts[base[1]] + pts[base[2]] + pts[base[3]];
        insideDen = 4;
    }

    void MarkBaseVertices(const array<int, 4>& base) {
        for (int id : base) {
            isBase[id] = 1;
        }
    }

    int CreateHalfEdge() {
        edges.push_back(HalfEdge());
        return static_cast<int>(edges.size()) - 1;
    }

    int CreateFace() {
        faces.push_back(Face());
        return static_cast<int>(faces.size()) - 1;
    }

    void SetHalfEdgeFields(int e, int origin, int face, int next, int prev) {
        edges[e].origin = origin;
        edges[e].face = face;
        edges[e].next = next;
        edges[e].prev = prev;
    }

    void SetIncidentEdgeIfNeeded(int vertexId, int edgeId) {
        if (vertices[vertexId].incidentEdge == -1) {
            vertices[vertexId].incidentEdge = edgeId;
        }
    }

    void TryLinkTwin(int edgeId) {
        int u = edges[edgeId].origin;
        int v = Destination(edgeId);

        long long revKey = MakeEdgeKey(v, u);
        auto it = edgeMap.find(revKey);
        if (it != edgeMap.end()) {
            int twinId = it->second;
            if (edges[twinId].alive) {
                edges[edgeId].twin = twinId;
                edges[twinId].twin = edgeId;
            }
        }

        edgeMap[MakeEdgeKey(u, v)] = edgeId;
    }

    int AddFaceRaw(int a, int b, int c) {
        int faceId = CreateFace();

        int e0 = CreateHalfEdge();
        int e1 = CreateHalfEdge();
        int e2 = CreateHalfEdge();

        SetHalfEdgeFields(e0, a, faceId, e1, e2);
        SetHalfEdgeFields(e1, b, faceId, e2, e0);
        SetHalfEdgeFields(e2, c, faceId, e0, e1);

        faces[faceId].edge = e0;

        SetIncidentEdgeIfNeeded(a, e0);
        SetIncidentEdgeIfNeeded(b, e1);
        SetIncidentEdgeIfNeeded(c, e2);

        TryLinkTwin(e0);
        TryLinkTwin(e1);
        TryLinkTwin(e2);

        return faceId;
    }

    bool NeedSwapForInsideOrientation(int a, int b, int c) const {
        return OrientWithInside(pts[a], pts[b], pts[c], insideSum, insideDen) > 0;
    }

    int AddFaceByInside(int a, int b, int c) {
        if (NeedSwapForInsideOrientation(a, b, c)) {
            swap(b, c);
        }
        return AddFaceRaw(a, b, c);
    }

    void BuildInitialHull(const array<int, 4>& base) {
        int a = base[0];
        int b = base[1];
        int c = base[2];
        int d = base[3];

        AddFaceByInside(a, b, c);
        AddFaceByInside(a, d, b);
        AddFaceByInside(a, c, d);
        AddFaceByInside(b, d, c);
    }

    bool IsFaceVisibleFromPoint(int faceId, int pointId) const {
        array<int, 3> tri = FaceVertices(faceId);
        return Orient(pts[tri[0]], pts[tri[1]], pts[tri[2]], pts[pointId]) > 0;
    }

    vector<int> CollectVisibleFaces(int pointId) const {
        vector<int> visible;
        for (int fid = 0; fid < static_cast<int>(faces.size()); ++fid) {
            if (!faces[fid].alive) {
                continue;
            }
            if (IsFaceVisibleFromPoint(fid, pointId)) {
                visible.push_back(fid);
            }
        }
        return visible;
    }

    vector<char> BuildVisibleMask(const vector<int>& visibleFaces) const {
        vector<char> visibleMask(faces.size(), 0);
        for (int fid : visibleFaces) {
            visibleMask[fid] = 1;
        }
        return visibleMask;
    }

    bool IsHorizonEdge(int edgeId, const vector<char>& visibleMask) const {
        int twinId = edges[edgeId].twin;
        if (twinId == -1) {
            return false;
        }
        int twinFace = edges[twinId].face;
        return !visibleMask[twinFace];
    }

    vector<int> CollectHorizonEdges(const vector<int>& visibleFaces, const vector<char>& visibleMask) const {
        vector<int> horizon;
        for (int fid : visibleFaces) {
            int start = faces[fid].edge;
            int e = start;
            for (int i = 0; i < 3; ++i) {
                if (IsHorizonEdge(e, visibleMask)) {
                    horizon.push_back(e);
                }
                e = edges[e].next;
            }
        }
        return horizon;
    }

    void RemoveDirectedEdgeFromMap(int edgeId) {
        int u = edges[edgeId].origin;
        int v = Destination(edgeId);
        auto it = edgeMap.find(MakeEdgeKey(u, v));
        if (it != edgeMap.end() && it->second == edgeId) {
            edgeMap.erase(it);
        }
    }

    void KillEdge(int edgeId) {
        edges[edgeId].alive = false;
    }

    void KillFace(int faceId) {
        faces[faceId].alive = false;
    }

    void EraseFace(int faceId) {
        if (!faces[faceId].alive) {
            return;
        }

        int e0 = faces[faceId].edge;
        int e1 = edges[e0].next;
        int e2 = edges[e1].next;

        RemoveDirectedEdgeFromMap(e0);
        RemoveDirectedEdgeFromMap(e1);
        RemoveDirectedEdgeFromMap(e2);

        KillEdge(e0);
        KillEdge(e1);
        KillEdge(e2);
        KillFace(faceId);
    }

    void RemoveVisibleFaces(const vector<int>& visibleFaces) {
        for (int fid : visibleFaces) {
            EraseFace(fid);
        }
    }

    void AddConeOverHorizon(const vector<int>& horizonEdges, int pointId) {
        for (int e : horizonEdges) {
            int u = edges[e].origin;
            int v = Destination(e);
            AddFaceRaw(u, v, pointId);
        }
    }

    void AddPointToHull(int pointId) {
        vector<int> visibleFaces = CollectVisibleFaces(pointId);
        if (visibleFaces.empty()) {
            return;
        }

        vector<char> visibleMask = BuildVisibleMask(visibleFaces);
        vector<int> horizonEdges = CollectHorizonEdges(visibleFaces, visibleMask);

        RemoveVisibleFaces(visibleFaces);
        AddConeOverHorizon(horizonEdges, pointId);
    }

    array<int, 3> NormalizeFaceOrder(int a, int b, int c) const {
        if (a <= b && a <= c) {
            return {a, b, c};
        }
        if (b <= a && b <= c) {
            return {b, c, a};
        }
        return {c, a, b};
    }

    void CollectAliveFaces(vector<array<int, 3>>& result) const {
        for (int fid = 0; fid < static_cast<int>(faces.size()); ++fid) {
            if (!faces[fid].alive) {
                continue;
            }
            array<int, 3> tri = FaceVertices(fid);
            result.push_back(NormalizeFaceOrder(tri[0], tri[1], tri[2]));
        }
    }
};

vector<Vec3> ReadPoints(int n) {
    vector<Vec3> points(n);
    for (int i = 0; i < n; ++i) {
        cin >> points[i].x >> points[i].y >> points[i].z;
    }
    return points;
}

void SolveOneTest() {
    int n;
    cin >> n;

    vector<Vec3> points = ReadPoints(n);
    DCELHull3D hull(points);
    hull.Build();

    vector<array<int, 3>> answer = hull.GetAnswerFaces();

    cout << answer.size() << '\n';
    for (const auto& f : answer) {
        cout << 3 << ' ' << f[0] << ' ' << f[1] << ' ' << f[2] << '\n';
    }
}

int main() {
    int tests;
    cin >> tests;
    while (tests--) {
        SolveOneTest();
    }
}