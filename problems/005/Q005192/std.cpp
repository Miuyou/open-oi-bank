#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], l[N], r[N], st[N];
long long ans;
int dfs(int x)
{
    if (!x)
        return 0;
    int c = dfs(l[x]) + dfs(r[x]) + 1;
    ans += 1LL * c * a[x];
    return c;
}
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        while (top && a[st[top]] < a[i])
            l[i] = st[top--];
        if (top)
            r[st[top]] = i;
        st[++top] = i;
    }
    dfs(st[1]);
    cout << ans;
}
