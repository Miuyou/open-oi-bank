#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int a[N], l[N], r[N], st[N], s[N];
long long mul = 1;
void dfs(int x)
{
    if (!x)
        return;
    dfs(l[x]);
    dfs(r[x]);
    s[x] = s[l[x]] + s[r[x]] + 1;
    mul = mul * s[x] % mod;
}
int main()
{
    int n, top = 0;
    cin >> n;
    long long ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ans = ans * i % mod;
        while (top && a[st[top]] > a[i])
            l[i] = st[top--];
        if (top)
            r[st[top]] = i;
        st[++top] = i;
    }
    dfs(st[1]);
    for (int k = mod - 2; k; k >>= 1)
    {
        if (k & 1)
            ans = ans * mul % mod;
        mul = mul * mul % mod;
    }
    cout << ans;
}
