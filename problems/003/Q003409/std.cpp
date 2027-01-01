#include <bits/stdc++.h>
using namespace std;
char l[25], r[25];
int a[25], b[25], n, f[20][1024][2][2];
int update(int s, int d)
{
    if (!s && !d)
        return 0;
    if (s >> d & 1)
        return -1;
    return s | (1 << d);
}
int dfs(int i, int s, bool u, bool v)
{
    if (i == n)
        return 1;
    int &res = f[i][s][u][v];
    if (res != -1)
        return res;
    int lo = u ? a[i] : 0, hi = v ? b[i] : 9;
    for (int d = lo; d <= hi; ++d)
    {
        int t = update(s, d);
        if (t != -1 && dfs(i + 1, t, u && d == a[i], v && d == b[i]))
            return res = 1;
    }
    return res = 0;
}
int main()
{
    cin >> l >> r;
    n = strlen(r);
    int m = strlen(l);
    for (int i = 0; i < n; ++i)
        b[i] = r[i] - '0';
    for (int i = 0; i < m; ++i)
        a[n - m + i] = l[i] - '0';
    memset(f, -1, sizeof f);
    if (!dfs(0, 0, 1, 1))
    {
        cout << -1;
        return 0;
    }
    long long ans = 0;
    int s = 0;
    bool u = 1, v = 1;
    for (int i = 0; i < n; ++i)
    {
        int lo = u ? a[i] : 0, hi = v ? b[i] : 9;
        for (int d = lo; d <= hi; ++d)
        {
            int t = update(s, d);
            if (t == -1 || !dfs(i + 1, t, u && d == a[i], v && d == b[i]))
                continue;
            ans = ans * 10 + d;
            s = t;
            u = u && d == a[i];
            v = v && d == b[i];
            break;
        }
    }
    cout << ans;
}
