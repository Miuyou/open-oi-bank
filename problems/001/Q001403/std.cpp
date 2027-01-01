#include <bits/stdc++.h>
using namespace std;
int a[1000010];
bool has[1000010], ok[1000010];
void solve(int l, int r, int u, int v)
{
    if (l > r || u > v)
        return;
    int mid = (l + r) / 2, x = a[mid];
    if (u <= x && x <= v)
        ok[x] = true;
    solve(l, mid - 1, u, min(v, x - 1));
    solve(mid + 1, r, max(u, x + 1), v);
}
int main()
{
    int n, cnt = 0, mn = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        has[a[i]] = true;
    }
    solve(1, n, 1, n);
    for (int i = 1; i <= n; ++i)
        if (ok[i])
            cnt++;
        else if (has[i] && !mn)
            mn = i;
    cout << cnt << " " << mn;
}
