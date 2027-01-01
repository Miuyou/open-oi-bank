#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int x[N], g[N], b[N], vis[N];
vector<int> e[N], a[N];
int main()
{
    int n, m, s = 0;
    string t;
    cin >> n >> m >> t;
    for (int i = 1; i <= m; ++i)
    {
        int k;
        cin >> x[i] >> k;
        e[x[i]].push_back(i);
        while (k--)
        {
            int y;
            cin >> y;
            a[i].push_back(y);
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j : e[i])
        {
            for (int y : a[j])
                b[j] ^= g[y];
            if (b[j] <= m)
                vis[b[j]] = i;
        }
        while (vis[g[i]] == i)
            ++g[i];
        if (t[i - 1] == '1')
            s ^= g[i];
    }
    int ans = 0, id = 0;
    for (int j = 1; j <= m; ++j)
    {
        int u = x[j];
        if (t[u - 1] == '1' && (g[u] ^ b[j]) == s)
        {
            if (!id)
                id = j;
            ++ans;
        }
    }
    cout << ans << " " << id;
}
