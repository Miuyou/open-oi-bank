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
bool cmp(point a, point b)
{
    return cross(a, b) > 0;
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
point p[1005], a[1005];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(p[i]);
    __int128 ans = 0;
    for (int i = 0; i + 2 < n; ++i)
    {
        int m = 0;
        for (int j = i + 1; j < n; ++j)
        {
            long long x = p[j].x - p[i].x, y = p[j].y - p[i].y;
            if (!x && !y)
                continue;
            if (y < 0 || (!y && x < 0))
                x = -x, y = -y;
            a[m++] = {x, y};
        }
        sort(a, a + m, cmp);
        point s = {0, 0};
        for (int j = 0; j < m; ++j)
        {
            ans += (__int128)s.x * a[j].y - (__int128)s.y * a[j].x;
            s.x += a[j].x;
            s.y += a[j].y;
        }
    }
    writeint(ans);
}
