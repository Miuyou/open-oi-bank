#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int P = 1000000007;
int a[N], pos[N], l[N], r[N], mid[N], side[N];
void build(int x, int y, int start)
{
    int u = a[x];
    l[u] = x;
    r[u] = y;
    if (x == y)
        return;
    int len = pos[a[x + 1]] - start + 1;
    mid[u] = x + len;
    build(x + 1, x + len, start);
    if (x + len < y)
        build(x + len + 1, y, start + len);
}
bool check(int x, int y, int t)
{
    if (mid[x] < r[x])
        return (l[y] <= mid[x] ? 1 : 2) == t;
    if (side[x] && side[x] != t)
        return false;
    side[x] = t;
    return true;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        pos[x] = i;
    }
    build(1, n, 1);
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        bool ok;
        if (l[x] < l[y] && l[y] <= r[x])
            ok = check(x, y, 2);
        else if (l[y] < l[x] && l[x] <= r[y])
            ok = check(y, x, 1);
        else
            ok = l[x] < l[y];
        if (!ok)
        {
            cout << 0;
            return 0;
        }
    }
    int ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (mid[i] == r[i] && !side[i])
            ans = ans * 2 % P;
    }
    cout << ans;
}
