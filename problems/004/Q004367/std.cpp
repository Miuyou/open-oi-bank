#include <bits/stdc++.h>
using namespace std;
const int N = 160005;
const int inf = 1000000000;
int f[2][N];
int main()
{
    int n, s = 0, u = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a, b, c;
        cin >> a >> b >> c;
        int t = s + max(a, c);
        fill(f[u ^ 1], f[u ^ 1] + t + 1, inf);
        for (int x = 0; x <= s; ++x)
        {
            if (f[u][x] == inf)
                continue;
            if (a)
                f[u ^ 1][x + a] = min(f[u ^ 1][x + a], f[u][x]);
            if (b)
                f[u ^ 1][x] = min(f[u ^ 1][x], f[u][x] + b);
            if (c)
                f[u ^ 1][x + c] = min(f[u ^ 1][x + c], f[u][x] + c);
        }
        u ^= 1;
        s = t;
    }
    pair<int, int> ans = {inf, inf};
    for (int x = 0; x <= s; ++x)
    {
        if (f[u][x] != inf)
            ans = min(ans, make_pair(max(x, f[u][x]), x + f[u][x]));
    }
    if (ans.first == inf)
        cout << -1;
    else
        cout << ans.first << " " << ans.second;
}
