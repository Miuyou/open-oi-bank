#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int a[N], que[N], bel[N], d[N], ans[N], who[N];
void check(int x, int y, int w)
{
    if (!who[x] || w < ans[x] || (w == ans[x] && y < who[x]))
    {
        ans[x] = w;
        who[x] = y;
    }
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= k; ++i)
    {
        scanf("%d", &a[i]);
        bel[a[i]] = a[i];
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    int l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (bel[i])
            que[r++] = i;
    }
    while (l < r)
    {
        int x = que[l++];
        for (int y : v[x])
        {
            if (!bel[y])
            {
                d[y] = d[x] + 1;
                bel[y] = bel[x];
                que[r++] = y;
            }
            else if (bel[y] != bel[x])
            {
                check(bel[x], bel[y], d[x] + d[y] + 1);
            }
        }
    }
    for (int i = 1; i <= k; ++i)
    {
        int x = a[i];
        printf("%d %d\n", who[x] ? ans[x] : -1, who[x]);
    }
}
