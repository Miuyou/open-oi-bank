#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, m, a[N], l[N], r[N], f[N], cnt, len;
void dfs(int x)
{
    if (!x)
        return;
    dfs(l[x]);
    int v = a[x] - (++cnt);
    if (v >= 0 && v <= m - n)
    {
        int i = upper_bound(f + 1, f + len + 1, v) - f;
        f[i] = v;
        len = max(len, i);
    }
    dfs(r[x]);
}
int main()
{
    int s;
    cin >> n >> m >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &a[i], &l[i], &r[i]);
    dfs(s);
    cout << n - len;
}
