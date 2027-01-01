#include <bits/stdc++.h>
using namespace std;
const int N = 500005;
const int mod = 1000000007;
int q[N], g[N], id[N], sum[N];
long long f[N];
int main()
{
    int n, k, l = 0, r = 1;
    cin >> n >> k;
    g[0] = sum[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        while (q[l] < i - k)
        {
            int t = q[l++];
            sum[id[t]] = (sum[id[t]] - g[t] + mod) % mod;
        }
        f[i] = f[q[l]] + x;
        g[i] = sum[id[q[l]]];
        while (l < r && f[q[r - 1]] < f[i])
            --r;
        if (l < r && f[q[r - 1]] == f[i])
            id[i] = id[q[r - 1]];
        else
            id[i] = i;
        sum[id[i]] = (sum[id[i]] + g[i]) % mod;
        q[r++] = i;
    }
    cout << f[n] << " " << g[n];
}
