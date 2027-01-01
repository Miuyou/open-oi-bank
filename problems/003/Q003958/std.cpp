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
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
point m[200005];
int main()
{
    int n;
    cin >> n;
    point p = {0, 0};
    for (int i = 0; i < n; ++i)
    {
        read(m[i]);
        p = {m[i].x - p.x, m[i].y - p.y};
    }
    if (n % 2)
        p = {p.x / 2, p.y / 2};
    else
        p = {0, 0};
    __int128 ans = 0;
    for (int i = 0; i < n; ++i)
    {
        point q = {m[i].x - p.x, m[i].y - p.y};
        ans += cross(p, q);
        p = q;
    }
    cout << abs((long long)ans);
}
