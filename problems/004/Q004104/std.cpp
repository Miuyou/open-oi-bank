#include <bits/stdc++.h>
using namespace std;
const int N = 110;
vector<int> v[N];
int x[12], y[12], mat[N], vis[N], tim;
bool used[N];
char s[N];
bool dfs(int u)
{
    for (int z : v[u])
    {
        if (used[z] || vis[z] == tim)
            continue;
        vis[z] = tim;
        if (!mat[z] || dfs(mat[z]))
        {
            mat[z] = u;
            return true;
        }
    }
    return false;
}
int main()
{
    int n, m, k = 0;
    cin >> n >> m >> (s + 1);
    for (int i = 1; i <= m; ++i)
    {
        int a, b;
        cin >> a >> b;
        if (s[a] == s[b])
        {
            x[k] = a;
            y[k++] = b;
        }
        else
        {
            if (s[a] == '1')
                swap(a, b);
            v[a].push_back(b);
        }
    }
    int best = 0, ans = 0;
    for (int mask = 0; mask < (1 << k); ++mask)
    {
        fill(used + 1, used + n + 1, false);
        bool ok = true;
        for (int j = 0; j < k; ++j)
        {
            if (!(mask >> j & 1))
                continue;
            if (used[x[j]] || used[y[j]])
                ok = false;
            used[x[j]] = used[y[j]] = true;
        }
        if (!ok)
            continue;
        fill(mat + 1, mat + n + 1, 0);
        int c = __builtin_popcount(mask), z = c;
        for (int i = 1; i <= n; ++i)
        {
            if (s[i] == '1' || used[i])
                continue;
            ++tim;
            if (dfs(i))
                ++z;
        }
        if (z > best || (z == best && c < ans))
        {
            best = z;
            ans = c;
        }
    }
    cout << best << " " << ans;
}
