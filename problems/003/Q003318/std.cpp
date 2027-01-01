#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
vector<long long> a[N];
int d[N], t[N], k[N], que[N];
long long f[N];
int main()
{
    int n, m, l = 0, r = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &t[i], &k[i]);
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            que[r++] = i;
    while (l < r)
    {
        int x = que[l++];
        f[x] = t[x];
        if (k[x])
        {
            sort(a[x].begin(), a[x].end());
            f[x] += a[x][k[x] - 1];
        }
        for (int y : v[x])
        {
            a[y].push_back(f[x]);
            if (!--d[y])
                que[r++] = y;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            printf(" ");
        printf("%lld", f[i]);
    }
}
