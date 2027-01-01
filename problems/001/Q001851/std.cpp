#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], l[N], r[N], cnt;
map<array<int, 3>, int> id;
int dfs(int x)
{
    if (!x)
        return 0;
    int u = dfs(l[x]), v = dfs(r[x]);
    if (u > v)
        swap(u, v);
    int &p = id[{a[x], u, v}];
    if (!p)
        p = ++cnt;
    return p;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &a[i], &l[i], &r[i]);
    dfs(1);
    cout << cnt;
}
