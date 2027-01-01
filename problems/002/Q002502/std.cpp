#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
map<int, int> d;
long long t[N], s[N], v[N];
int main()
{
    int n, q, m = 0;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        int l, r, w;
        scanf("%d%d%d", &l, &r, &w);
        d[l] += w;
        d[r] -= w;
    }
    for (auto [x, w] : d)
    {
        ++m;
        t[m] = x;
        s[m] = s[m - 1] + (x - t[m - 1]) * v[m - 1];
        v[m] = v[m - 1] + w;
    }
    while (q--)
    {
        long long k;
        scanf("%lld", &k);
        if (!k)
            puts("0");
        else if (k > s[m])
            puts("-1");
        else
        {
            int i = lower_bound(s + 1, s + m + 1, k) - s;
            long long a = k - s[i - 1], b = v[i - 1];
            printf("%lld\n", t[i - 1] + (a + b - 1) / b);
        }
    }
}
