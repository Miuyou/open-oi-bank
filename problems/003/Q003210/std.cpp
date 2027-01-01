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
bool zero(Point a)
{
    return !a.x && !a.y && !a.z;
}
int main()
{
    int n;
    cin >> n;
    Point a, b, u{}, v{};
    a.read();
    int ans = 0;
    for (int i = 2; i <= n; ++i)
    {
        b.read();
        Point w = b - a;
        if (ans == 0)
        {
            if (!zero(w))
            {
                ans = 1;
                u = w;
            }
        }
        else if (ans == 1)
        {
            v = cross(u, w);
            if (!zero(v))
                ans = 2;
        }
        else if (ans == 2 && dot(v, w))
            ans = 3;
    }
    cout << ans << "\n";
}
