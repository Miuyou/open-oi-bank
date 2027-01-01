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
int main()
{
    int n, q, m;
    cin >> n >> q >> m;
    point first, a;
    read(first);
    a = first;
    __int128 s = 0;
    long long cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        point b = first;
        if (i < n)
            read(b);
        cnt += gcd(a.x - b.x, a.y - b.y);
        s += cross(a, b);
        a = b;
    }
    if (s < 0)
        s = -s;
    while (q--)
    {
        long long k;
        scanf("%lld", &k);
        printf("%d\n", int(((2 * k - 1) * s + cnt) / 2 % m));
    }
}
