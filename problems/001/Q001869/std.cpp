#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], w[N], cnt;
long long ans, a[N];
long long dfs(int x)
{
    if (!l[x])
        return w[x];
    long long u = dfs(l[x]), v = dfs(r[x]);
    ans += v;
    if (v > u)
        a[++cnt] = v - u;
    return u + v;
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &l[i], &r[i], &w[i]);
    dfs(1);
    sort(a + 1, a + cnt + 1);
    for (int i = cnt; i >= 1 && k; --i, --k)
        ans -= a[i];
    cout << ans;
}
