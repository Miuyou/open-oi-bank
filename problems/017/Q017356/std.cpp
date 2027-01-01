#include <bits/stdc++.h>
using namespace std;
const int N = 1010, M = 510;
const long long neg = -(1LL << 60);
struct Edge
{
    int v, d, c;
};
vector<Edge> e[N];
int tr[M][3], fail[M], tot, w[M];
long long f[N][M];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    while (m--)
    {
        int u, v, c;
        char d;
        cin >> u >> v >> d >> c;
        e[u].push_back({v, d - 'a', c});
    }
    while (k--)
    {
        string s;
        int x;
        cin >> s >> x;
        int u = 0;
        for (char c : s)
        {
            int d = c - 'a';
            if (!tr[u][d])
                tr[u][d] = ++tot;
            u = tr[u][d];
        }
        w[u] += x;
    }
    queue<int> q;
    for (int j = 0; j < 3; ++j)
        if (tr[0][j])
            q.push(tr[0][j]);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        w[u] += w[fail[u]];
        for (int j = 0; j < 3; ++j)
        {
            int v = tr[u][j];
            if (v)
            {
                fail[v] = tr[fail[u]][j];
                q.push(v);
            }
            else
                tr[u][j] = tr[fail[u]][j];
        }
    }
    for (int i = 1; i <= n; ++i)
        fill(f[i], f[i] + tot + 1, neg);
    f[1][0] = 0;
    for (int u = 1; u < n; ++u)
    {
        for (int p = 0; p <= tot; ++p)
            if (f[u][p] != neg)
            {
                for (auto [v, d, c] : e[u])
                {
                    int t = tr[p][d];
                    f[v][t] = max(f[v][t], f[u][p] + w[t] - c);
                }
            }
    }
    cout << *max_element(f[n], f[n] + tot + 1);
}
