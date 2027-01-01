#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int n, a[N], x, k, ans;
void dfs(int p)
{
    if (ans == k || p > n || a[p] < x)
        return;
    ans++;
    dfs(p * 2);
    dfs(p * 2 + 1);
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (q--)
    {
        int p;
        scanf("%d%d%d", &p, &x, &k);
        ans = 0;
        dfs(p);
        printf("%d\n", ans);
    }
}
