#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 1000000007;
int n, m, fa[N], sz[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i)
        fa[i] = i, sz[i] = 1;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        x = get(x);
        y = get(y);
        if (sz[x] > sz[y])
            swap(x, y);
        fa[x] = y;
        sz[y] += sz[x];
    }
    int k = n - m;
    if (k == 1)
    {
        cout << 1;
        return 0;
    }
    long long ans = 1, a = n;
    for (int i = 1; i <= n; ++i)
        if (fa[i] == i)
            ans = ans * sz[i] % mod;
    for (k -= 2; k; k >>= 1)
    {
        if (k & 1)
            ans = ans * a % mod;
        a = a * a % mod;
    }
    cout << ans;
}
