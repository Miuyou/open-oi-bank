#include <bits/stdc++.h>
using namespace std;
const int N = 5005;
struct Node
{
    int t, b, e;
} a[N];
bool cmp(Node x, Node y)
{
    return x.t < y.t;
}
long long f[N], g[N];
int main()
{
    int n, h, e;
    cin >> n >> h >> e;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].t >> a[i].b >> a[i].e;
    sort(a + 1, a + n + 1, cmp);
    fill(f + 1, f + h, -1);
    f[0] = e;
    for (int i = 1, j; i <= n; i = j)
    {
        for (j = i; j <= n && a[j].t == a[i].t; ++j)
            ;
        for (int x = 0; x < h; ++x)
            g[x] = f[x];
        for (int p = i; p < j; ++p)
        {
            for (int x = 0; x < h; ++x)
            {
                if (f[x] < a[p].t)
                    continue;
                if (x + a[p].b >= h)
                {
                    cout << "YES " << a[p].t;
                    return 0;
                }
                g[x + a[p].b] = max(g[x + a[p].b], f[x]);
                g[x] = max(g[x], f[x] + a[p].e);
            }
        }
        for (int x = 0; x < h; ++x)
            f[x] = g[x];
    }
    cout << "NO " << *max_element(f, f + h);
}
