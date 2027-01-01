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
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
int compare(long long a, long long b, long long c, long long d)
{
    if (a + b < c + d)
        return -compare(c, d, a, b);
    long long h = a + b - c - d, x = a * b, y = c * d, k = 4 * y - 4 * x - h * h;
    if (k < 0)
        return 1;
    __int128 l = (__int128)16 * h * h * x, r = (__int128)k * k;
    return (l > r) - (l < r);
}
int main()
{
    int n, id = 0, cnt = 0;
    point p, q, u;
    long long a = 0, b = 0;
    cin >> n;
    read(p);
    read(q);
    for (int i = 1; i <= n; ++i)
    {
        read(u);
        long long x = dis(p, u), y = dis(q, u);
        int v = id ? compare(x, y, a, b) : -1;
        if (v < 0)
        {
            a = x;
            b = y;
            id = i;
            cnt = 1;
        }
        else if (!v)
            ++cnt;
    }
    cout << id << ' ' << cnt << '\n';
}
