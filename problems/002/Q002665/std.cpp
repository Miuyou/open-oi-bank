#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int c[N][2], h[N], ans;
int dfs(int x)
{
    if (!x)
        return 0;
    return h[x] = max(dfs(c[x][0]), dfs(c[x][1])) + 1;
}
int query(int x, int p)
{
    if (!x)
        return 1;
    int d = p >= x;
    int a = query(c[x][d], p), b = h[c[x][d ^ 1]];
    if (!ans && abs(a - b) > 1)
        ans = x;
    return max(a, b) + 1;
}
int main()
{
    int n, s, q;
    cin >> n >> s >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &c[i][0], &c[i][1]);
    dfs(s);
    while (q--)
    {
        int p;
        scanf("%d", &p);
        ans = 0;
        query(s, p);
        if (!ans)
            puts("0 OK");
        else
        {
            int d = p >= ans, e = p >= c[ans][d];
            printf("%d %c%c\n", ans, d ? 'R' : 'L', e ? 'R' : 'L');
        }
    }
}
