#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int l[N], r[N], c[N];
int dfs(int x)
{
    int t = c[x];
    if (l[x] && dfs(l[x]) != t)
        t = 2;
    if (r[x] && dfs(r[x]) != t)
        t = 2;
    printf("%d %d\n", x, t);
    return t;
}
int main()
{
    int n, rt;
    cin >> n >> rt;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i] >> c[i];
    dfs(rt);
}
