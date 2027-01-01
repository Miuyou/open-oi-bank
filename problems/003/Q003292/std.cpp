#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
char s[2010];
int f[85], g[85];
int main()
{
    int n, k;
    cin >> n >> k >> (s + 1);
    int ans = (n <= k && strchr(s + 1, '0') == nullptr);
    for (int t = 0; t < n && t <= k; ++t)
    {
        if (t && s[t] == '0')
            break;
        if (s[t + 1] == '1')
            continue;
        fill(f, f + k + 1, 0);
        f[0] = 1;
        for (int i = t + 2; i <= n; ++i)
        {
            fill(g, g + k + 1, 0);
            for (int j = 0; j <= k; ++j)
            {
                if (s[i] != '1')
                    g[0] = (g[0] + f[j]) % mod;
                if (s[i] != '0' && j < k)
                    g[j + 1] = f[j];
            }
            copy(g, g + k + 1, f);
        }
        for (int j = 0; j + t <= k; ++j)
            ans = (ans + f[j]) % mod;
    }
    cout << ans;
}
