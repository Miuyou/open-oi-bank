#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], l[N], r[N], ans[N];
int countOpen(int x, int y)
{
    return max(0, y - x - 1);
}
void dfs(int x, int l1, int l2, int r1, int r2)
{
    if (!x)
        return;
    ans[x] = countOpen(l1, r1) + countOpen(l2, min(l1, r1)) + countOpen(max(l1, r1), r2);
    int y = a[x];
    dfs(l[x], l1, l2, min(r1, y), min(r2, max(r1, y)));
    dfs(r[x], max(l1, y), max(l2, min(l1, y)), r1, r2);
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> l[i] >> r[i];
    dfs(1, 0, 0, m + 1, m + 1);
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << ans[i];
    }
}
