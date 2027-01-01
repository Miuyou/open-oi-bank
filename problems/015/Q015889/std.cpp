#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int M = 100, mod = 1000000007;
const ll inf = 1LL << 60;
struct State
{
    ll cost = inf;
    int cnt = 0;
    void add(ll v, int c)
    {
        if (v < cost)
            cost = v, cnt = c;
        else if (v == cost)
            cnt = (cnt + c) % mod;
    }
};
State f[2][M + 1][M + 1];
int main()
{
    int n;
    cin >> n;
    f[0][0][0] = {0, 1};
    for (int i = 1; i <= n; ++i)
    {
        int a, p, q;
        cin >> a >> p >> q;
        int t = i % 2;
        for (int x = 0; x <= M; ++x)
        {
            for (int y = 0; y <= M; ++y)
                f[t][x][y] = {inf, 0};
        }
        for (int x = 0; x <= M; ++x)
        {
            for (int y = 0; y <= M; ++y)
            {
                State z = f[t ^ 1][x][y];
                if (z.cost == inf)
                    continue;
                f[t][gcd(x, a)][y].add(z.cost + p, z.cnt);
                f[t][x][gcd(y, a)].add(z.cost + q, z.cnt);
            }
        }
    }
    State ans;
    for (int x = 2; x <= M; ++x)
    {
        for (int y = 2; y <= M; ++y)
        {
            if (gcd(x, y) != 1)
                continue;
            State z = f[n % 2][x][y];
            ans.add(z.cost, z.cnt);
        }
    }
    if (ans.cost == inf)
        cout << "-1 0";
    else
        cout << ans.cost << " " << ans.cnt;
}
