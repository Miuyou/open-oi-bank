#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll st[200005], w[200005], s[200005];
int main()
{
    ll n;
    int q, m = 0;
    scanf("%lld%d", &n, &q);
    for (ll l = 1, h; l <= n; l = h + 1)
    {
        ll v = n / l;
        h = n / v;
        ++m;
        st[m] = l;
        w[m] = v;
        s[m] = s[m - 1] + (h - l + 1) * v;
    }
    while (q--)
    {
        ll k;
        scanf("%lld", &k);
        if (k > s[m])
        {
            puts("-1 -1");
            continue;
        }
        int p = lower_bound(s + 1, s + m + 1, k) - s;
        ll t = k - s[p - 1] - 1;
        printf("%lld %lld\n", st[p] + t / w[p], t % w[p] + 1);
    }
}
