#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int tr[N][26], tot, f[N], g[N];
bool ed[N];
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        int u = 0;
        for (char c : s)
        {
            int x = c - 'a';
            if (!tr[u][x])
                tr[u][x] = ++tot;
            u = tr[u][x];
        }
        ed[u] = true;
    }
    string t;
    cin >> t;
    int m = t.size();
    fill(f + 1, f + m, INT_MAX);
    g[0] = 1;
    for (int i = 0; i < m - 1; ++i)
        if (f[i] != INT_MAX)
        {
            int u = 0;
            for (int j = i; j < m; ++j)
            {
                u = tr[u][t[j] - 'a'];
                if (!u)
                    break;
                if (!ed[u])
                    continue;
                if (f[i] + 1 < f[j])
                {
                    f[j] = f[i] + 1;
                    g[j] = g[i];
                }
                else if (f[i] + 1 == f[j])
                    g[j] = (g[j] + g[i]) % mod;
            }
        }
    if (f[m - 1] == INT_MAX)
        cout << "-1 0";
    else
        cout << f[m - 1] << " " << g[m - 1];
}
