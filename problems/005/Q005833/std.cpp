#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, a[N], c[6];
long long s[6];
int edge(int i)
{
    return gcd(a[i], a[i + 1]);
}
int bad(int i)
{
    return i >= 1 && i <= n - 2 && edge(i) > edge(i + 1);
}
void change(int p, int v)
{
    int d = bad(p - 2) + bad(p - 1) + bad(p);
    if (p > 1 && p < n)
    {
        int g = gcd(a[p - 1], a[p + 1]);
        if (p > 2)
            d -= edge(p - 2) > g;
        if (p + 1 < n)
            d -= g > edge(p + 1);
    }
    c[d + 2] += v;
    s[d + 2] += v * p;
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int tot = 0;
    for (int i = 1; i <= n; ++i)
    {
        tot += bad(i);
        change(i, 1);
    }
    while (q--)
    {
        int p, x;
        cin >> p >> x;
        int l = max(1, p - 2), r = min(n, p + 2);
        for (int i = l; i <= r; ++i)
        {
            change(i, -1);
            tot -= bad(i);
        }
        a[p] = x;
        for (int i = l; i <= r; ++i)
        {
            change(i, 1);
            tot += bad(i);
        }
        if (tot > 3)
            puts("0 0");
        else
            printf("%d %lld\n", c[tot + 2], s[tot + 2]);
    }
}
