#include <bits/stdc++.h>
using namespace std;
const int N = 200005, mod = 1000000007;
int f[N], g[N], pos[26];
int main()
{
    int m;
    string s;
    cin >> m >> s;
    int n = s.size();
    f[n + 1] = 1;
    g[n + 1] = m;
    for (int i = n; i; --i)
    {
        pos[s[i - 1] - 'a'] = i;
        f[i] = n + 2;
        for (int c = 0; c < m; ++c)
        {
            int p = pos[c];
            int len = p ? f[p + 1] + 1 : 1, cnt = p ? g[p + 1] : 1;
            if (len < f[i])
            {
                f[i] = len;
                g[i] = cnt;
            }
            else if (len == f[i])
                g[i] = (g[i] + cnt) % mod;
        }
    }
    cout << f[1] << " " << g[1];
}
