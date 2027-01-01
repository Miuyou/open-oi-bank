#include <bits/stdc++.h>
using namespace std;
const int N = 512, mod = 998244353;
int f[N], g[N], cnt[N];
int main()
{
    int n, m, k;
    string a;
    cin >> n >> m >> k >> a;
    int lim = 1 << m;
    for (int s = 1; s < lim; ++s)
        cnt[s] = cnt[s >> 1] + (s & 1);
    f[0] = 1;
    for (char c : a)
    {
        for (int s = 0; s < lim; ++s)
            g[s] = 0;
        for (int s = 0; s < lim; ++s)
        {
            if (!f[s] || cnt[s] > k)
                continue;
            if ((c == '?' || c == '#') && cnt[s] == k)
                g[0] = (g[0] + f[s]) % mod;
            for (int j = 0; j < m; ++j)
            {
                if (c != '?' && c != 'a' + j)
                    continue;
                int t = s | (1 << j);
                g[t] = (g[t] + f[s]) % mod;
            }
        }
        copy(g, g + lim, f);
    }
    int ans = 0;
    for (int s = 0; s < lim; ++s)
        if (cnt[s] == k)
            ans = (ans + f[s]) % mod;
    cout << ans;
}
