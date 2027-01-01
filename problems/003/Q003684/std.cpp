#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
const int M = 21000 + 10;
int x[M], y[M], w[M], cnt;
long long d[N];
void add(int u, int v, int z)
{
    x[++cnt] = u;
    y[cnt] = v;
    w[cnt] = z;
}
bool solve(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        bool ok = true;
        for (int j = 1; j <= cnt; ++j)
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
int main()
{
    int n, m, c;
    cin >> n >> m >> c;
    for (int i = 0; i < n; ++i)
    {
        add(2 * i, 2 * i + 1, 2 * c);
        add(2 * i + 1, 2 * i, 2 * c);
    }
    for (int i = 1; i <= m; ++i)
    {
        int u, v, a, b, z;
        cin >> u >> v >> a >> b >> z;
        int A = 2 * (u - 1) + (a < 0);
        int B = 2 * (v - 1) + (b < 0);
        add(B ^ 1, A, z);
        add(A ^ 1, B, z);
    }
    if (!solve(2 * n))
    {
        cout << "NO";
        return 0;
    }
    for (int i = 0; i < n; ++i)
        cout << d[i * 2] - d[i * 2 + 1] << " ";
}
