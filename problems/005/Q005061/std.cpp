#include <bits/stdc++.h>
using namespace std;
int d[1000010], c[1000010];
long long s[1000010];
int main()
{
    int n, k, q, m = 0;
    cin >> n >> k >> q;
    for (int i = 1, l, r; i <= n; ++i)
    {
        cin >> l >> r;
        ++d[l];
        --d[r + 1];
        m = max(m, r);
    }
    for (int i = 1; i <= m; ++i)
    {
        d[i] += d[i - 1];
        c[i] = c[i - 1] + (d[i] >= k);
        s[i] = s[i - 1] + (d[i] >= k ? i : 0);
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        l = min(l - 1, m);
        r = min(r, m);
        printf("%d %lld\n", c[r] - c[l], s[r] - s[l]);
    }
}
