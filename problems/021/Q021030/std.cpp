#include <bits/stdc++.h>
using namespace std;
int n, m, a[10], k[10], b[10][10], ans;
struct state
{
    int c, t, p;
} s[10];
bool put(int i, int j)
{
    auto &[c, t, p] = s[j];
    if (c && p == i - 1)
    {
        if (t == b[j][c])
            return false;
        ++t;
    }
    else
    {
        if (c == k[j] || (c && t != b[j][c]))
            return false;
        ++c;
        t = 1;
    }
    p = i;
    return true;
}
void dfs(int i)
{
    if (i > n)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (s[j].c != k[j])
                return;
            if (k[j] && s[j].t != b[j][k[j]])
                return;
        }
        ++ans;
        return;
    }
    state old[10];
    for (int l = 1; l + a[i] - 1 <= m; ++l)
    {
        bool ok = true;
        for (int j = l; j < l + a[i]; ++j)
        {
            old[j] = s[j];
            if (!put(i, j))
                ok = false;
        }
        if (ok)
            dfs(i + 1);
        for (int j = l; j < l + a[i]; ++j)
            s[j] = old[j];
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int j = 1; j <= m; ++j)
    {
        cin >> k[j];
        for (int h = 1; h <= k[j]; ++h)
            cin >> b[j][h];
    }
    dfs(1);
    cout << ans;
}
