#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int l[N], r[N], a[N], w[N], cnt = 1;
long long ans;
bool dfs(int x, int y)
{
    if (!x || !y)
        return x == y;
    if (a[x] != a[y])
    {
        ans += min(w[x], w[y]);
        if (w[x] == w[y])
            cnt = cnt * 2 % 998244353;
    }
    return dfs(l[x], r[y]) && dfs(r[x], l[y]);
}

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i] >> a[i] >> w[i];
    if (!dfs(l[1], r[1]))
        cout << "-1 0";
    else
        cout << ans << ' ' << cnt;
}
