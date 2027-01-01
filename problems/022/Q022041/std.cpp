#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], l[N], r[N], ans[N];
void dfs(int x, int lo, int hi)
{
    if (!x)
        return;
    ans[x] = max(0, hi - lo - 1);
    dfs(l[x], lo, min(hi, a[x]));
    dfs(r[x], max(lo, a[x]), hi);
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> l[i] >> r[i];
    dfs(1, 0, m + 1);
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << ans[i];
    }
}
