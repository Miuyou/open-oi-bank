#include <bits/stdc++.h>
using namespace std;
const int N = 400 + 10;
const int M = 20000 + 10;
int x[M], y[M], w[M];
long long d[N];
bool solve(int n, int m)
{
    fill(d + 1, d + n + 1, 0);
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
int pos[M];
int main()
{
    int n, m, k = 0;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, z;
        char op;
        cin >> u >> v >> op >> z;
        if (op != '>')
        {
            x[++k] = u;
            y[k] = v;
            w[k] = z - (op == '<');
        }
        if (op != '<')
        {
            x[++k] = v;
            y[k] = u;
            w[k] = -z - (op == '>');
        }
        pos[i] = k;
    }
    int l = 1, r = m + 1;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (solve(n, pos[mid]))
            l = mid + 1;
        else
            r = mid;
    }
    cout << (l > m ? 0 : l);
}
