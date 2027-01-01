#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int a[N], l[N], r[N], s[N], f[N], d[N];
void dfs(int x, int p)
{
    if (!x)
        return;
    f[x] = p;
    d[x] = d[p] + 1;
    dfs(l[x], x);
    dfs(r[x], x);
}
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        while (top && a[s[top]] >= a[i])
            l[i] = s[top--];
        if (top)
            r[s[top]] = i;
        s[++top] = i;
    }
    dfs(s[1], 0);
    for (int i = 1; i <= n; ++i)
        printf("%d %d\n", f[i], d[i]);
}
