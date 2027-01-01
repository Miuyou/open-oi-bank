#include <bits/stdc++.h>
using namespace std;
const int N = 410;
const long long inf = 1LL << 60;
using State = tuple<long long, int, int>;
int w[N][N];
long long d[N][N];
priority_queue<State, vector<State>, greater<State>> q;
void relax(int x, int y, long long t)
{
    if (d[x][y] <= t)
        return;
    d[x][y] = t;
    q.push({t, x, y});
}
int main()
{
    int n, m, a, b, t;
    cin >> n >> m >> a >> b >> t;
    while (m--)
    {
        int u, v, z;
        cin >> u >> v >> z;
        w[u][v] = w[v][u] = z;
    }
    for (int i = 1; i <= n; ++i)
        fill(d[i] + 1, d[i] + n + 1, inf);
    relax(a, b, 0);
    while (!q.empty())
    {
        auto [s, x, y] = q.top();
        q.pop();
        if (d[x][y] != s)
            continue;
        if (x == t || y == t)
        {
            cout << s;
            return 0;
        }
        for (int z = 1; z <= n; ++z)
        {
            if (w[x][z] && w[y][z])
            {
                relax(z, y, s + w[x][z]);
                relax(x, z, s + w[y][z]);
            }
        }
    }
    cout << -1;
}
