#include <bits/stdc++.h>
using namespace std;
struct Point
{
    long long x, y, z;
    void read()
    {
        cin >> x >> y >> z;
    }
    Point operator-(Point b) const
    {
        return {x - b.x, y - b.y, z - b.z};
    }
};
long long dot(Point a, Point b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
Point cross(Point a, Point b)
{
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
map<array<long long, 3>, int> cnt;
int main()
{
    Point a, b, x;
    a.read();
    b.read();
    int n, k = 0;
    cin >> n;
    while (n--)
    {
        x.read();
        Point t = cross(b - a, x - a);
        long long g = gcd(t.x, gcd(t.y, t.z));
        if (!g)
        {
            ++k;
            continue;
        }
        if (t.x < 0 || (!t.x && (t.y < 0 || (!t.y && t.z < 0))))
            g = -g;
        ++cnt[{t.x / g, t.y / g, t.z / g}];
    }
    int best = 0, num = 0;
    for (auto [key, v] : cnt)
    {
        if (v > best)
            best = v, num = 0;
        if (v == best)
            ++num;
    }
    cout << best + k << " ";
    if (!num)
        cout << "INF\n";
    else
        cout << num << "\n";
}
