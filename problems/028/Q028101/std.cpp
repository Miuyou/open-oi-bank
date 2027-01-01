#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Wide = __int128_t;
const int N = 5000 + 10;
struct Point
{
    ll x, y, z;
    bool operator<(Point q) const
    {
        return tie(x, y, z) < tie(q.x, q.y, q.z);
    }
    Point operator-(Point q) const
    {
        return {x - q.x, y - q.y, z - q.z};
    }
};
struct Tri
{
    int a, b, c;
};
Point p[N];
int n, num[N];
vector<Tri> f;

Point cross(Point u, Point v)
{
    return {u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x};
}

Wide dot(Point u, Point v)
{
    return Wide(u.x) * v.x + Wide(u.y) * v.y + Wide(u.z) * v.z;
}

Wide side(int a, int b, int c, int i)
{
    return dot(cross(p[b] - p[a], p[c] - p[a]), p[i] - p[a]);
}

void insert(int i)
{
    vector<Tri> keep;
    vector<vector<int>> e(n + 1);
    vector<int> tag(n + 1);
    keep.reserve(f.size() + 2);
    for (auto [a, b, c] : f)
    {
        if (side(a, b, c, i) <= 0)
        {
            keep.push_back({a, b, c});
            continue;
        }
        // 删除的三角形中，正数记出边，负数记入边。
        e[a].push_back(b);
        e[a].push_back(-c);
        e[b].push_back(c);
        e[b].push_back(-a);
        e[c].push_back(a);
        e[c].push_back(-b);
    }
    for (int u = 1; u <= n; ++u)
    {
        for (int v : e[u])
            if (v < 0)
                tag[-v] = u;
        for (int v : e[u])
            if (v > 0 && tag[v] != u)
                keep.push_back({u, v, i});
    }
    f.swap(keep);
}

void solve(bool flat)
{
    map<array<Wide, 4>, int> id;
    map<pair<int, int>, int> face;
    for (auto [a, b, c] : f)
    {
        Point v = cross(p[b] - p[a], p[c] - p[a]);
        ll g = gcd(gcd(v.x, v.y), v.z);
        int &k = id[{v.x / g, v.y / g, v.z / g, dot(v, p[a]) / g}];
        if (!k)
            k = id.size();
        face[{a, b}] = face[{b, c}] = face[{c, a}] = k;
    }
    map<pair<int, int>, pair<int, int>> seg;
    for (auto [edge, x] : face)
    {
        auto [a, b] = edge;
        if (!(p[a] < p[b]))
            continue;
        if (flat && (a == n || b == n))
            continue;
        int y = face.at({b, a});
        if (x == y)
            continue;
        auto &[l, r] = seg[minmax(x, y)];
        if (!l || p[a] < p[l])
            l = a;
        if (!r || p[r] < p[b])
            r = b;
    }
    vector<int> deg(id.size() + 1);
    for (auto [key, e] : seg)
    {
        deg[key.first]++;
        deg[key.second]++;
    }
    vector<array<int, 4>> ans;
    for (auto [key, e] : seg)
    {
        int a = num[e.first], b = num[e.second];
        int s = deg[key.first], t = deg[key.second];
        if (a > b)
            swap(a, b);
        if (s > t)
            swap(s, t);
        if (flat)
            s = 0, t = seg.size();
        ans.push_back({a, b, s, t});
    }
    sort(ans.begin(), ans.end());
    cout << ans.size() << "\n";
    for (auto [a, b, s, t] : ans)
        cout << a << " " << b << " " << s << " " << t << "\n";
}

int main()
{
    int m;
    cin >> m;
    map<Point, int> pos;
    for (int i = 1; i <= m; ++i)
    {
        Point v;
        cin >> v.x >> v.y >> v.z;
        if (pos.emplace(v, i).second)
        {
            p[++n] = v;
            num[n] = i;
        }
    }
    if (n == 1)
    {
        cout << 0 << "\n";
        return 0;
    }
    int c = 3;
    Point v{};
    for (; c <= n; ++c)
    {
        v = cross(p[2] - p[1], p[c] - p[1]);
        if (v.x || v.y || v.z)
            break;
    }
    if (c > n)
    {
        int a = pos.begin()->second, b = pos.rbegin()->second;
        cout << 1 << "\n"
             << min(a, b) << " " << max(a, b) << " 0 0\n";
        return 0;
    }
    int d = c + 1;
    while (d <= n && !side(1, 2, c, d))
        d++;
    bool flat = d > n;
    if (flat)
    {
        ++n;
        p[n] = p[1];
        if (v.x)
            p[n].x++;
        else if (v.y)
            p[n].y++;
        else
            p[n].z++;
    }
    int q[] = {1, 2, c, d};
    for (int i = 0; i < 4; ++i)
    {
        int a = q[(i + 1) % 4], b = q[(i + 2) % 4], k = q[(i + 3) % 4];
        if (side(a, b, k, q[i]) > 0)
            swap(a, b);
        f.push_back({a, b, k});
    }
    for (int i = 3; i <= n; ++i)
        if (i != c && i != d)
            insert(i);
    solve(flat);
}
