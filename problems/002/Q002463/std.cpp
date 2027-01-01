#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007, inf = 1000000000;
struct State
{
    int cost = inf, cnt = 0;
};
void update(State &s, int cost, int cnt)
{
    if (cost < s.cost)
        s = {cost, cnt};
    else if (cost == s.cost)
        s.cnt = (s.cnt + cnt) % mod;
}
int main()
{
    int n;
    string types = "ILD";
    cin >> n;
    State f[3];
    for (int i = 1; i <= n; ++i)
    {
        string a;
        cin >> a;
        State g[3];
        for (char c : a)
        {
            int j = types.find(c);
            if (i == 1)
                g[j] = {1, 1};
            else
                for (int p = 0; p < 3; ++p)
                    if (f[p].cost < inf)
                    {
                        update(g[j], f[p].cost + (p != j), f[p].cnt);
                    }
        }
        for (int j = 0; j < 3; ++j)
            f[j] = g[j];
    }
    State ans;
    for (State s : f)
        update(ans, s.cost, s.cnt);
    cout << ans.cost << ' ' << ans.cnt;
}
