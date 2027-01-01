#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007, N = 100005;
int f[2][N], ans[N], a[200005];
int main()
{
    int q, n = 0;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &a[i]);
        n = max(n, a[i]);
    }
    f[0][0] = ans[0] = 1;
    for (int k = 1; k * (k + 1) / 2 <= n; ++k)
    {
        int t = k & 1;
        fill(f[t], f[t] + n + 1, 0);
        for (int s = k * (k + 1) / 2; s <= n; ++s)
        {
            f[t][s] = (f[t][s - k] + f[t ^ 1][s - k]) % mod;
            ans[s] = (ans[s] + f[t][s]) % mod;
        }
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[a[i]]);
}
