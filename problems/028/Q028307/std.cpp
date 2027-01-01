#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Wide = __int128_t;
const int N = 165, M = 1255;

struct Edge
{
    int u, v, w, t;
} e[M];
int n, m;
Wide d[N], f[N], c[M];
bool reach[N][N], tight[M];

bool check(ll p, ll q)
{
    for (int i = 1; i <= m; ++i)
        c[i] = Wide(q) * e[i].w - Wide(p) * e[i].t;
    fill(d + 1, d + n + 1, 0);
    for (int k = 1; k <= n; ++k)
    {
        copy(d + 1, d + n + 1, f + 1);
        bool change = false;
        for (int i = 1; i <= m; ++i)
        {
            int u = e[i].u, v = e[i].v;
            if (f[v] < d[u] + c[i])
            {
                f[v] = d[u] + c[i];
                change = true;
            }
        }
        copy(f + 1, f + n + 1, d + 1);
        if (!change)
            return false;
    }
    return true;
}

int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> e[i].u >> e[i].v >> e[i].w >> e[i].t;
    ll D = 10000LL * n, R = D * D + 1;
    ll l = -1000000 * R - 1, r = 1000000 * R;
    if (!check(l, R))
    {
        cout << "NONE\n";
        return 0;
    }
    while (r - l > 1)
    {
        ll mid = l + (r - l) / 2;
        if (check(mid, R))
            l = mid;
        else
            r = mid;
    }
    ll p = 0, q = 1;
    for (; q <= D; ++q)
    {
        Wide a = Wide(r) * q;
        p = a / R;
        if (a % R < 0)
            --p;
        if (Wide(p) * R > Wide(l) * q)
            break;
    }
    check(p, q);
    for (int i = 1; i <= m; ++i)
    {
        int u = e[i].u, v = e[i].v;
        if (d[v] == d[u] + c[i])
            tight[i] = reach[u][v] = true;
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            if (reach[i][k])
                for (int j = 1; j <= n; ++j)
                    reach[i][j] |= reach[k][j];
    vector<int> ans;
    for (int i = 1; i <= m; ++i)
        if (tight[i] && reach[e[i].v][e[i].u])
            ans.push_back(i);
    cout << p << " " << q << "\n"
         << ans.size();
    for (int i : ans)
        cout << " " << i;
    cout << "\n";
    return 0;
}
