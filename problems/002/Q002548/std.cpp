#include <bits/stdc++.h>
using namespace std;
int n, m, full, ans, cover[25], best[1 << 20];
vector<int> a[25];
int bound(int t)
{
    int h = 0;
    for (int i = 0; i < n; ++i)
        if (t >> i & 1)
        {
            h++;
            t &= ~cover[i];
        }
    return h;
}
void dfs(int s, int k)
{
    if (k >= best[s] || k + bound(full ^ s) >= ans)
        return;
    best[s] = k;
    if (s == full)
    {
        ans = k;
        return;
    }
    int p = -1;
    for (int i = 0; i < n; ++i)
        if (!(s >> i & 1) && (p == -1 || a[i].size() < a[p].size()))
            p = i;
    for (int t : a[p])
        dfs(s | t, k + 1);
}
int main()
{
    cin >> n >> m;
    full = (1 << n) - 1;
    for (int i = 1; i <= m; ++i)
    {
        string s;
        cin >> s;
        int t = 0;
        for (int j = 0; j < n; ++j)
            if (s[j] == '1')
                t |= 1 << j;
        for (int j = 0; j < n; ++j)
            if (t >> j & 1)
            {
                a[j].push_back(t);
                cover[j] |= t;
            }
    }
    fill(best, best + full + 1, m + 1);
    ans = m + 1;
    dfs(0, 0);
    cout << (ans == m + 1 ? -1 : ans);
}
