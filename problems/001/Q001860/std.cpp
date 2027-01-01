#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], l[N], r[N], p[N], cnt;
void dfs(int x)
{
    if (!x)
        return;
    dfs(l[x]);
    p[++cnt] = a[x];
    dfs(r[x]);
}
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &a[i], &l[i], &r[i]);
    dfs(1);
    for (int i = 1; i <= n; ++i)
    {
        while (p[i] != i)
        {
            int j = p[i];
            swap(p[i], p[j]);
            ans++;
        }
    }
    cout << ans;
}
