#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int fa[N], sz[N], u[N], v[N], x[N], y[N], k[N], lo[N], hi[N];
vector<int> ask[N];
int find(int a)
{
    if (fa[a] == a)
        return a;
    return fa[a] = find(fa[a]);
}
void join(int a, int b)
{
    a = find(a);
    b = find(b);
    if (a == b)
        return;
    if (sz[a] < sz[b])
        swap(a, b);
    fa[b] = a;
    sz[a] += sz[b];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
        scanf("%d%d", &u[i], &v[i]);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d%d", &x[i], &y[i], &k[i]);
        hi[i] = m + 1;
    }
    while (true)
    {
        bool done = true;
        for (int i = 1; i <= q; ++i)
        {
            if (lo[i] == hi[i])
                continue;
            ask[(lo[i] + hi[i]) / 2].push_back(i);
            done = false;
        }
        if (done)
            break;
        for (int i = 1; i <= n; ++i)
        {
            fa[i] = i;
            sz[i] = 1;
        }
        for (int d = 0; d <= m; ++d)
        {
            if (d)
                join(u[d], v[d]);
            for (int i : ask[d])
            {
                int a = find(x[i]), b = find(y[i]);
                if (a == b && sz[a] >= k[i])
                    hi[i] = d;
                else
                    lo[i] = d + 1;
            }
            vector<int>().swap(ask[d]);
        }
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", lo[i] <= m ? lo[i] : -1);
}
