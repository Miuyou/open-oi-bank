#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
    int id;
} p[200005];
int half(point a)
{
    return a.y < 0 || (!a.y && a.x < 0);
}
bool cmp(point a, point b)
{
    if (half(a) != half(b))
        return half(a) < half(b);
    long long z = a.x * b.y - a.y * b.x;
    if (z)
        return z > 0;
    long long u = a.x * a.x + a.y * a.y, v = b.x * b.x + b.y * b.y;
    if (u != v)
        return u < v;
    return a.id < b.id;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%lld", &p[i].x, &p[i].y);
        p[i].id = i;
    }
    sort(p + 1, p + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", p[i].id, i == n ? '\n' : ' ');
}
