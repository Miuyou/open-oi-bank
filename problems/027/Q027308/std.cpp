#include <bits/stdc++.h>
using namespace std;
using Wide = __int128_t;
const int N = 1600 + 10;
struct Point
{
    long long x, y, z;
    Point operator-(Point b) const { return {x - b.x, y - b.y, z - b.z}; }
};
struct Face
{
    int a, b, c;
};
Point p[N];
int tag[N][N];

Wide vol(int a, int b, int c, int d)
{
    Point u = p[b] - p[a], v = p[c] - p[a], w = p[d] - p[a];
    return (Wide(u.y) * v.z - Wide(u.z) * v.y) * w.x + (Wide(u.z) * v.x - Wide(u.x) * v.z) * w.y + (Wide(u.x) * v.y - Wide(u.y) * v.x) * w.z;
}

void print(Wide x)
{
    if (x >= 10)
        print(x / 10);
    cout << int(x % 10);
}

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i].x >> p[i].y >> p[i].z;
    vector<Face> faces;
    for (int i = 1; i <= 4; ++i)
    {
        int a = i % 4 + 1, b = (i + 1) % 4 + 1, c = (i + 2) % 4 + 1;
        if (vol(a, b, c, i) > 0)
            swap(a, b);
        faces.push_back({a, b, c});
    }
    for (int i = 5; i <= n; ++i)
    {
        vector<Face> next;
        vector<pair<int, int>> edges;
        for (auto [a, b, c] : faces)
        {
            if (vol(a, b, c, i) < 0)
            {
                next.push_back({a, b, c});
                continue;
            }
            tag[a][b] = tag[b][c] = tag[c][a] = i;
            edges.push_back({a, b});
            edges.push_back({b, c});
            edges.push_back({c, a});
        }
        for (auto [a, b] : edges)
            if (tag[b][a] != i)
                next.push_back({a, b, i});
        faces.swap(next);
    }
    Wide ans = 0;
    for (auto [a, b, c] : faces)
    {
        Wide v = vol(a, b, c, 1);
        ans += v < 0 ? -v : v;
    }
    cout << faces.size() << " ";
    print(ans);
    cout << "\n";
    return 0;
}
