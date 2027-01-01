#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
const int M = 300000 + 10;
struct node
{
    int x, y, u, v;
} a[M];
int d[N][N], ans[M];
char s[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= q; ++i)
    {
        int x, y, u, v;
        scanf("%d%d%d%d", &x, &y, &u, &v);
        a[i] = {x, y, u, v};
        d[x][y]++;
        d[x][v + 1]--;
        d[u + 1][y]--;
        d[u + 1][v + 1]++;
    }
    int l = n, r = 1, b = m, t = 1, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%s", s + 1);
        for (int j = 1; j <= m; ++j)
        {
            d[i][j] += d[i - 1][j] + d[i][j - 1] - d[i - 1][j - 1];
            if ((d[i][j] & 1) == s[j] - '0')
                continue;
            cnt++;
            l = min(l, i);
            r = max(r, i);
            b = min(b, j);
            t = max(t, j);
        }
    }
    int k = 0;
    if (cnt && cnt == (r - l + 1) * (t - b + 1))
    {
        for (int i = 1; i <= q; ++i)
        {
            if (a[i].x == l && a[i].y == b && a[i].u == r && a[i].v == t)
                ans[++k] = i;
        }
    }
    printf("%d\n", k);
    for (int i = 1; i <= k; ++i)
        printf("%d ", ans[i]);
}
