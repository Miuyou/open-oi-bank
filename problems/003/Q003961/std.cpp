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
bool l, r, h;
void check(point a, point b, point c)
{
    long long k = cross(a, b, c);
    if (k > 0)
        l = true;
    else if (k < 0)
        r = true;
    else
        h = true;
}
int main()
{
    int n;
    cin >> n;
    point s, t;
    read(s);
    read(t);
    point a = s, b = t;
    for (int i = 2; i < n; ++i)
    {
        point c;
        read(c);
        check(a, b, c);
        a = b;
        b = c;
    }
    check(a, b, s);
    check(b, s, t);
    cout << (l && r ? "DENT" : h ? "FLAT"
                                 : "STRICT");
}
