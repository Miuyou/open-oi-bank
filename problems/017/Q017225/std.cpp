#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int h[N], a[N], l[N], r[N], st[N], s[N];
long long f[N];
void dfs(int x)
{
    if (!x)
        return;
    dfs(l[x]);
    dfs(r[x]);
    s[x] = s[l[x]] + s[r[x]] + 1;
    f[x] = min(1LL * s[x] * s[x], a[x] + f[l[x]] + f[r[x]]);
}
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> h[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        while (top && h[st[top]] < h[i])
            l[i] = st[top--];
        if (top)
            r[st[top]] = i;
        st[++top] = i;
    }
    dfs(st[1]);
    cout << f[st[1]];
}
