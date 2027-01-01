#include <bits/stdc++.h>
using namespace std;
using row = tuple<long long, long long, int>;
row a[200010];
long long p[200010];
long long group(long long x, long long s)
{
    if (s == 0)
        return 0;
    return (x % s + s) % s;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int v;
        scanf("%d", &v);
        p[i] = p[i - 1] + v;
    }
    int sign = p[n] < 0 ? -1 : 1;
    long long s = p[n] * sign;
    for (int i = 0; i < n; ++i)
    {
        long long v = p[i] * sign;
        a[i] = {group(v, s), v, -i};
    }
    sort(a, a + n);
    while (q--)
    {
        long long x;
        scanf("%lld", &x);
        x *= sign;
        long long r = group(x, s);
        int j = upper_bound(a, a + n, row{r, x, 0}) - a - 1;
        if (j < 0 || get<0>(a[j]) != r || (!s && get<1>(a[j]) != x))
        {
            puts("-1");
            continue;
        }
        long long k = s ? (x - get<1>(a[j])) / s : 0;
        printf("%lld\n", k * n - get<2>(a[j]));
    }
}
