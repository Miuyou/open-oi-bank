#include <bits/stdc++.h>
using namespace std;
const int V = 4010;
const long long inf = 1LL << 60;
long long f[2][2 * V], d[2 * V];
int main()
{
    int n, x, t = 0;
    cin >> n >> x;
    for (int i = 0; i <= n; ++i)
    {
        int op = 1;
        if (i < n)
            cin >> op;
        if (op == 2)
        {
            int l, r, w;
            cin >> l >> r >> w;
            l = max(l, -t);
            r = min(r, t);
            if (l <= r)
                d[V + l] += w, d[V + r + 1] -= w;
            continue;
        }
        int u = t % 2;
        long long sum = 0;
        for (int j = V - t; j <= V + t; ++j)
        {
            sum += d[j];
            d[j] = 0;
            if (f[u][j] != -inf)
                f[u][j] += sum;
        }
        d[V + t + 1] = 0;
        if (i == n)
            break;
        int a, b;
        cin >> a >> b;
        fill(f[1 - u] + V - t - 1, f[1 - u] + V + t + 2, -inf);
        for (int j = V - t; j <= V + t; ++j)
        {
            if (f[u][j] == -inf)
                continue;
            f[1 - u][j - 1] = max(f[1 - u][j - 1], f[u][j] - a);
            f[1 - u][j + 1] = max(f[1 - u][j + 1], f[u][j] - b);
        }
        ++t;
    }
    if (abs(x) > t || f[t % 2][V + x] == -inf)
        cout << "NONE";
    else
        cout << f[t % 2][V + x];
}
