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
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
int m;
vector<point> a[505];
bool inside(point p, vector<point> &v)
{
    int cnt = 0;
    point x = v.back();
    for (point y : v)
    {
        point l = x, r = y;
        if (l.y > r.y)
            swap(l, r);
        if (l.y <= p.y && p.y < r.y && cross(l, r, p) > 0)
            ++cnt;
        x = y;
    }
    return cnt % 2;
}
__int128 area(vector<point> &v)
{
    point x = v.back();
    __int128 s = 0;
    for (point y : v)
    {
        s += x.x * y.y - x.y * y.x;
        x = y;
    }
    return s < 0 ? -s : s;
}
int main()
{
    cin >> m;
    for (int i = 0; i < m; ++i)
    {
        int n;
        cin >> n;
        a[i].resize(n);
        for (point &p : a[i])
            read(p);
    }
    __int128 ans = 0;
    for (int i = 0; i < m; ++i)
    {
        int k = 0;
        for (int j = 0; j < m; ++j)
            if (i != j && inside(a[i][0], a[j]))
                ++k;
        ans += (k % 2 ? -1 : 1) * area(a[i]);
    }
    cout << (long long)ans;
}
