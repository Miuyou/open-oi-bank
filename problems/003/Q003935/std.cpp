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
point p[30005];
__int128 s[30005];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        read(p[i]);
    p[n + 1] = p[1];
    for (int i = 1; i <= n; ++i)
        s[i + 1] = s[i] + cross(p[i], p[i + 1]);
    long long all = abs((long long)s[n + 1]);
    while (q--)
    {
        int i, j;
        scanf("%d%d", &i, &j);
        if (i > j)
            swap(i, j);
        long long a = abs((long long)(s[j] - s[i] + cross(p[j], p[i])));
        long long b = all - a;
        printf("%lld %lld\n", min(a, b), max(a, b));
    }
}
