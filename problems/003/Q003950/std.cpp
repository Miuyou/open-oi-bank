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
__int128 cross(point a, point b)
{
    return (__int128)a.x * b.y - (__int128)a.y * b.x;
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
int main()
{
    int n;
    cin >> n;
    point s = {0, 0}, t = {0, 0}, p;
    __int128 ans = 0;
    for (int j = 0; j < n; ++j)
    {
        read(p);
        ans += (n - 2 * j) * cross(s, p) + 2 * cross(t, p);
        s.x += p.x;
        s.y += p.y;
        t.x += j * p.x;
        t.y += j * p.y;
    }
    writeint(ans < 0 ? -ans : ans);
}
