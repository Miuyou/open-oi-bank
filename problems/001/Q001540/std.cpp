#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], b[N], id[N], x[N], y[N], z[N], tmp[N];
bool cmp(int u, int v)
{
    if (a[u] != a[v])
        return a[u] > a[v];
    return u < v;
}
int main()
{
    int n, t, d;
    cin >> n >> t >> d;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        id[i] = i;
    }
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    sort(id + 1, id + n + 1, cmp);
    while (t--)
    {
        int p = 0, q = 0;
        for (int i = 1; i < n; i += 2)
        {
            int u = id[i], v = id[i + 1];
            if (abs(b[u] - b[v]) <= d)
            {
                a[u]++;
                a[v]++;
                y[++q] = u;
                y[++q] = v;
            }
            else
            {
                if (b[u] < b[v])
                    swap(u, v);
                a[u] += 2;
                x[++p] = u;
                z[p] = v;
            }
        }
        if (n % 2)
        {
            a[id[n]]++;
            y[++q] = id[n];
        }
        merge(x + 1, x + p + 1, y + 1, y + q + 1, tmp + 1, cmp);
        merge(tmp + 1, tmp + p + q + 1, z + 1, z + p + 1, id + 1, cmp);
    }
    for (int i = 1; i <= n; ++i)
        tmp[id[i]] = i;
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            printf(" ");
        printf("%d", tmp[i]);
    }
}
