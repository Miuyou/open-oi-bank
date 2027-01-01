#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], b[N], w[N], best[N], p, q;
void check(int x, int y)
{
    if (!x || !y)
        return;
    if (!p || w[x] + w[y] > w[p] + w[q])
    {
        p = x;
        q = y;
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    int k = 1;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &a[i], &b[i], &w[i]);
        if (w[i] > w[k])
            k = i;
    }
    int u = a[k], v = b[k];
    for (int i = 1; i <= m; ++i)
    {
        if (a[i] == u || b[i] == u)
            continue;
        if (a[i] != v && b[i] != v)
        {
            check(k, i);
            continue;
        }
        int y = a[i] + b[i] - v;
        if (!best[y] || w[i] > w[best[y]])
            best[y] = i;
    }
    int l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        int j = best[i];
        if (!j)
            continue;
        if (!l || w[j] > w[l])
        {
            r = l;
            l = j;
        }
        else if (!r || w[j] > w[r])
            r = j;
    }
    for (int i = 1; i <= m; ++i)
    {
        if (a[i] == v || b[i] == v)
            continue;
        if (a[i] != u && b[i] != u)
            continue;
        int x = a[i] + b[i] - u;
        check(i, l && a[l] + b[l] - v == x ? r : l);
    }
    if (!p)
        cout << "NO";
    else
        cout << w[p] + w[q] << "\n"
             << p << " " << q;
}
