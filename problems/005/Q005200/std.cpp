#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int n, a[N], l[N], r[N], st[N], top;
long long ans;
int dfs(int x)
{
    if (!x)
        return 0;
    long long u = dfs(l[x]) + 1, v = dfs(r[x]) + 1;
    long long len = u * v * (u + v) / 2;
    ans = (ans + len % mod * a[x]) % mod;
    return u + v - 1;
}
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        while (top && a[st[top]] >= a[i])
            l[i] = st[top--];
        if (top)
            r[st[top]] = i;
        st[++top] = i;
    }
    dfs(st[1]);
    cout << ans;
}
