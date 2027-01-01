#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int mod = 998244353;
const ll inf = 1LL << 60;
struct State
{
    ll cost = inf;
    int cnt = 0;
};
State f[8][8], g[8][8];
void relax(State &s, ll cost, int cnt)
{
    if (cost < s.cost)
        s = {cost, cnt};
    else if (cost == s.cost)
        s.cnt = (s.cnt + cnt) % mod;
}
int main()
{
    int n;
    cin >> n;
    f[0][0] = {0, 1};
    while (n--)
    {
        int b, a, w[8];
        cin >> b >> a;
        for (int r = 0; r < 8; ++r)
            w[r] = (a - r % a) % a + (b + 7) / 8;
        for (auto &row : g)
            fill(row, row + 8, State{});
        for (int u = 0; u < 8; ++u)
        {
            for (int v = 0; v < 8; ++v)
            {
                State s = f[u][v];
                if (s.cost == inf)
                    continue;
                relax(g[(u + w[u]) % 8][v], s.cost + w[u], s.cnt);
                relax(g[u][(v + w[v]) % 8], s.cost + w[v], s.cnt);
            }
        }
        for (int u = 0; u < 8; ++u)
            copy(g[u], g[u] + 8, f[u]);
    }
    State ans;
    for (int u = 0; u < 8; ++u)
    {
        for (int v = 0; v < 8; ++v)
        {
            State s = f[u][v];
            if (s.cost == inf)
                continue;
            relax(ans, s.cost + (8 - u) % 8 + (8 - v) % 8, s.cnt);
        }
    }
    cout << ans.cost << " " << ans.cnt << "\n";
}
