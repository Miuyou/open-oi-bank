#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
struct node
{
    int x, y, w;
} a[N];
int row[N], col[N], f[N];
bool cmp(node x, node y)
{
    return x.w < y.w;
}
int main()
{
    int n, m, t = 0, ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int w;
            scanf("%d", &w);
            a[++t] = {i, j, w};
        }
    }
    sort(a + 1, a + t + 1, cmp);
    for (int l = 1, r; l <= t; l = r)
    {
        r = l;
        while (r <= t && a[r].w == a[l].w)
        {
            f[r] = (row[a[r].x] + col[a[r].y] + 1) % mod;
            ans = (ans + f[r]) % mod;
            ++r;
        }
        for (int i = l; i < r; ++i)
        {
            int x = a[i].x, y = a[i].y;
            row[x] = (row[x] + f[i]) % mod;
            col[y] = (col[y] + f[i]) % mod;
        }
    }
    cout << ans;
}
