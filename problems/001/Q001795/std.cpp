#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
pair<long long, long long> a[N];
long long b[N], s[N];
int main()
{
    long long m;
    int n, q;
    cin >> m >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%lld", &a[i].first, &a[i].second);
    sort(a + 1, a + n + 1);
    a[n + 1] = {m + 1, m + 1};
    long long p = 1;
    int t = 0;
    for (int i = 1; i <= n + 1; ++i)
    {
        auto [l, r] = a[i];
        if (l > p)
        {
            b[++t] = p;
            s[t] = s[t - 1] + l - p;
        }
        p = max(p, r + 1);
    }
    while (q--)
    {
        long long k;
        scanf("%lld", &k);
        if (k > s[t])
            puts("-1");
        else
        {
            int i = lower_bound(s + 1, s + t + 1, k) - s;
            printf("%lld\n", b[i] + k - s[i - 1] - 1);
        }
    }
}
