#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], a[N], b[N];
void dfs(int x, int u, int v)
{
    if (!x)
        return;
    a[x] = u;
    b[x] = v;
    dfs(l[x], u + 1, v);
    dfs(r[x], u, v + 1);
}
int main()
{
    int n, s, q;
    cin >> n >> s >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &l[i], &r[i]);
    dfs(s, 0, 0);
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        printf("%d\n", y - x + 1 + b[x] + a[y]);
    }
}
