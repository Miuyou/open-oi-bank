#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int f[18][N], lg[N];
long long sum[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[0][i];
        sum[i] = sum[i - 1] + f[0][i];
        if (i > 1)
            lg[i] = lg[i / 2] + 1;
    }
    for (int j = 1; j <= lg[n]; ++j)
        for (int i = 1; i + (1 << j) - 1 <= n; ++i)
            f[j][i] = max(f[j - 1][i], f[j - 1][i + (1 << (j - 1))]);
    long long ans = 0;
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        l = (l + ans) % n + 1;
        r = (r + ans) % n + 1;
        if (l > r)
            swap(l, r);
        int k = lg[r - l + 1];
        int x = max(f[k][l], f[k][r - (1 << k) + 1]);
        ans = 1LL * x * (r - l + 1) - sum[r] + sum[l - 1];
        printf("%lld\n", ans);
    }
}
