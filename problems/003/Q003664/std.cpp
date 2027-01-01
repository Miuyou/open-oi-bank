#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
const int M = 20000 + 10;
int x[M], y[M], w[M];
long long d[N];
bool solve(int n, int m)
{
    for (int i = 1; i <= n; ++i)
    {
        bool ok = true;
        for (int j = 1; j <= m; ++j)
        {
            if (d[y[j]] <= d[x[j]] + w[j])
                continue;
            d[y[j]] = d[x[j]] + w[j];
            ok = false;
        }
        if (ok)
            return true;
    }
    return false;
}
const long long inf = 1LL << 60;
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
        cin >> x[i] >> y[i] >> w[i];
    if (!solve(n, m))
    {
        cout << "CONFLICT";
        return 0;
    }
    fill(d + 1, d + n + 1, inf);
    d[s] = 0;
    for (int i = 1; i < n; ++i)
    {
        bool done = true;
        for (int j = 1; j <= m; ++j)
        {
            if (d[x[j]] == inf || d[y[j]] <= d[x[j]] + w[j])
                continue;
            d[y[j]] = d[x[j]] + w[j];
            done = false;
        }
        if (done)
            break;
    }
    if (d[t] == inf)
        cout << "INF";
    else
        cout << d[t];
}
