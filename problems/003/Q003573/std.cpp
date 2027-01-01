#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], l[N], r[N], d[N], sz[N], cnt, best;
bool ok[N];
void dfs(int p)
{
    if (!p)
        return;
    int x = l[p], y = r[p];
    dfs(x);
    dfs(y);
    d[p] = min(d[x], d[y]) + 1;
    sz[p] = sz[x] + sz[y] + 1;
    ok[p] = ok[x] && ok[y] && d[x] >= d[y] && (!x || a[p] <= a[x]) && (!y || a[p] <= a[y]);
    if (ok[p])
    {
        cnt++;
        if (sz[p] > sz[best] || (sz[p] == sz[best] && p < best))
            best = p;
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &a[i], &l[i], &r[i]);
    ok[0] = 1;
    dfs(1);
    cout << cnt << " " << sz[best] << " " << best;
}
