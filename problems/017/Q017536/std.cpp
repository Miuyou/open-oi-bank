#include <bits/stdc++.h>
using namespace std;
const int N = 45, M = 1 << 17;
int n, m, k, tot, cnt;
long long a[N], goal[N], f[M], ans;
void dfs(int i, int r, long long v, bool save)
{
    if (i <= r)
    {
        dfs(i + 1, r, v, save);
        dfs(i + 1, r, v ^ a[i], save);
        return;
    }
    if (save)
    {
        f[tot++] = v;
        return;
    }
    for (int j = 1; j <= cnt; ++j)
    {
        long long x = v ^ goal[j];
        ans += upper_bound(f, f + tot, x) - lower_bound(f, f + tot, x);
    }
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < m; ++j)
            if (s[j] == '1')
                a[i] |= 1LL << j;
    }
    cnt = k == 0 || k == m ? 1 : m;
    for (int i = 1; i <= cnt; ++i)
        for (int j = 0; j < k; ++j)
            goal[i] |= 1LL << ((i - 1 + j) % m);
    dfs(1, n / 2, 0, 1);
    sort(f, f + tot);
    dfs(n / 2 + 1, n, 0, 0);
    cout << ans;
}
