#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int c[N][2], h[N], cnt, ans;
void dfs(int x)
{
    if (!x)
        return;
    dfs(c[x][0]);
    dfs(c[x][1]);
    h[x] = max(h[c[x][0]], h[c[x][1]]) + 1;
}
void solve(int x, bool ok)
{
    if (h[x] == 1)
    {
        if (ok)
        {
            cnt++;
            if (!ans || x < ans)
                ans = x;
        }
        return;
    }
    for (int d = 0; d < 2; ++d)
    {
        int y = c[x][d];
        if (!y)
            continue;
        int a = h[y] - 1, b = h[c[x][d ^ 1]];
        bool good = abs(a - b) <= 1 && (max(a, b) + 1 == h[x] || ok);
        solve(y, good);
    }
}
int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &c[i][0], &c[i][1]);
    dfs(s);
    solve(s, 1);
    cout << cnt << " " << ans;
}
