#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
void read(point &a)
{
    scanf("%lld%lld", &a.x, &a.y);
}
bool operator<(point a, point b)
{
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}
bool operator==(point a, point b)
{
    return a.x == b.x && a.y == b.y;
}
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
vector<point> hull(vector<point> a)
{
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    if (a.size() <= 1)
        return a;
    vector<point> b;
    for (int k = 0; k < 2; ++k)
    {
        int s = b.size();
        for (point p : a)
        {
            int t = b.size();
            while (t >= s + 2 && cross(b[t - 2], b[t - 1], p) <= 0)
            {
                b.pop_back();
                --t;
            }
            b.push_back(p);
        }
        b.pop_back();
        reverse(a.begin(), a.end());
    }
    return b;
}
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
vector<pair<int, int>> pairs(const vector<point> &p)
{
    int n = p.size(), j = 1;
    vector<pair<int, int>> a;
    if (n == 2)
        return {{0, 1}};
    for (int i = 0; i < n; ++i)
    {
        int k = (i + 1) % n;
        while (cross(p[i], p[k], p[(j + 1) % n]) > cross(p[i], p[k], p[j]))
            j = (j + 1) % n;
        a.push_back({i, j});
        a.push_back({k, j});
        int t = (j + 1) % n;
        if (cross(p[i], p[k], p[t]) == cross(p[i], p[k], p[j]))
        {
            a.push_back({i, t});
            a.push_back({k, t});
        }
    }
    return a;
}
int main()
{
    int n;
    cin >> n;
    vector<point> a(n);
    map<point, long long> cnt;
    for (point &p : a)
    {
        read(p);
        ++cnt[p];
    }
    auto b = hull(a);
    if (b.size() == 1)
    {
        cout << 0 << ' ' << 1LL * n * (n - 1) / 2;
        return 0;
    }
    auto c = pairs(b);
    for (auto &t : c)
        if (t.first > t.second)
            swap(t.first, t.second);
    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());
    long long ans = 0, ways = 0;
    for (auto [i, j] : c)
    {
        long long d = dis(b[i], b[j]);
        if (d > ans)
            ans = d, ways = 0;
        if (d == ans)
            ways += cnt[b[i]] * cnt[b[j]];
    }
    cout << ans << ' ' << ways;
}
