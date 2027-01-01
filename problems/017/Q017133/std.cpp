#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 16;
int a[20], c[20], x[N], s[N], d[1024];
long long f[10010];
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    for (int i = 0; i < k; ++i)
        cin >> a[i] >> c[i];
    fill(d + 1, d + 1024, m + 1);
    for (int i = 1; i < (1 << k); ++i)
    {
        int j = __builtin_ctz(i), p = i & (i - 1);
        x[i] = x[p] ^ a[j];
        s[i] = s[p] + c[j];
        d[x[i]] = min(d[x[i]], s[i]);
    }
    while (n--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        int cost = d[u ^ v];
        for (int j = m; j >= cost; --j)
            f[j] = max(f[j], f[j - cost] + w);
    }
    cout << f[m];
}
