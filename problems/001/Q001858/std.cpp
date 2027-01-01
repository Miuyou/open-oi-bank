#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], l[N], r[N];
long long dfs(int x, int L, int R, int d)
{
    if (!x)
        return 1LL * (R - L + 1) * d;
    return dfs(l[x], L, a[x] - 1, d + 1) + dfs(r[x], a[x] + 1, R, d + 1);
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &a[i], &l[i], &r[i]);
    cout << dfs(1, 1, m, 0);
}
