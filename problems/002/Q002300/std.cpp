#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
int f[N], g[N];
int main()
{
    int n, v;
    cin >> n >> v;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        int t = max(f[x - 1], f[x + 1]);
        int cnt = (t == 0);
        if (f[x - 1] == t)
            cnt = (cnt + g[x - 1]) % mod;
        if (f[x + 1] == t)
            cnt = (cnt + g[x + 1]) % mod;
        if (t + 1 > f[x])
        {
            f[x] = t + 1;
            g[x] = cnt;
        }
        else if (t + 1 == f[x])
            g[x] = (g[x] + cnt) % mod;
    }
    int ans = *max_element(f + 1, f + v + 1), sum = 0;
    for (int i = 1; i <= v; ++i)
        if (f[i] == ans)
            sum = (sum + g[i]) % mod;
    cout << ans << " " << sum;
}
