#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200000 + 10;
int h[N], c[N], l[N], r[N], st[N], w;
ll sum[N];
ll dfs(int x, int b)
{
    if (!x)
        return 0;
    ll a = dfs(l[x], h[x]), d = dfs(r[x], h[x]);
    sum[x] = sum[l[x]] + sum[r[x]] + c[x];
    return min(sum[x], 1LL * (h[x] - b) * w + a + d);
}
int main()
{
    int n, top = 0;
    cin >> n >> w;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &h[i]);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &c[i]);
        while (top && h[st[top]] > h[i])
            l[i] = st[top--];
        if (top)
            r[st[top]] = i;
        st[++top] = i;
    }
    cout << dfs(st[1], 0);
}
