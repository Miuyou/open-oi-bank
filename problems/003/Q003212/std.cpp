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
int cnt[4];
int main()
{
    Point v, p, q;
    long long d;
    int n;
    v.read();
    cin >> d >> n;
    while (n--)
    {
        p.read();
        q.read();
        Point u = q - p;
        if (!dot(u, v))
            ++cnt[dot(p, v) + d != 0];
        else
        {
            Point t = cross(u, v);
            ++cnt[t.x || t.y || t.z ? 3 : 2];
        }
    }
    cout << cnt[0] << " " << cnt[1] << " " << cnt[2] << " " << cnt[3] << "\n";
}
