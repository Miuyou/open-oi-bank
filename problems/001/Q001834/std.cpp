#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int P = 1000000007;
vector<int> v[N];
int d[N], f[N], sum[N], nxt[N], mark[N], que[N];
int main()
{
    int n, m, s;
    cin >> n >> m >> s;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = n; i >= 1; --i)
    {
        if (i == s)
            continue;
        d[i] = -1;
        nxt[i] = nxt[0];
        nxt[0] = i;
    }
    int l = 0, r = 1;
    que[0] = s;
    while (l < r)
    {
        int x = que[l++], k = d[x];
        f[x] = k ? sum[k - 1] : 1;
        for (int y : v[x])
        {
            mark[y] = x;
            if (k && d[y] == k - 1)
            {
                f[x] -= f[y];
                if (f[x] < 0)
                    f[x] += P;
            }
        }
        sum[k] = (sum[k] + f[x]) % P;
        int p = 0;
        while (nxt[p])
        {
            int y = nxt[p];
            if (mark[y] == x)
                p = y;
            else
            {
                d[y] = k + 1;
                que[r++] = y;
                nxt[p] = nxt[y];
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d %d\n", d[i], f[i]);
}
