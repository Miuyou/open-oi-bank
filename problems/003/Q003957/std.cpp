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
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
void writeint(__int128 x)
{
    if (x < 0)
    {
        putchar('-');
        x = -x;
    }
    if (x >= 10)
        writeint(x / 10);
    putchar(char(x % 10 + '0'));
}
point a[30005];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        read(a[i]);
    a[0] = a[n];
    a[n + 1] = a[1];
    __int128 s = 0, c = 0;
    for (int i = 1; i <= n; ++i)
    {
        s += cross(a[i], a[i + 1]);
        c += abs(cross(a[i], a[i - 1], a[i + 1]));
    }
    if (s < 0)
        s = -s;
    while (q--)
    {
        long long k, m;
        scanf("%lld%lld", &k, &m);
        writeint(m * m * s - k * (m - k) * c);
        putchar('\n');
    }
}
