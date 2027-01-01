#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int c[N];
long long sum[N];
int main()
{
    int n, q, m = 0;
    cin >> n >> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        ++c[x + 1];
        m = max(m, x + 1);
    }
    for (int i = 1; i <= m; ++i)
    {
        sum[i] = sum[i - 1] + 1LL * c[i] * (i - 1);
        c[i] += c[i - 1];
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        r = min(m, r + 1);
        l = min(m, l);
        printf("%d %lld\n", c[r] - c[l], sum[r] - sum[l]);
    }
}
