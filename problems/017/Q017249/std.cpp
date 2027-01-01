#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int l[N], r[N], w[N];
long long f[N][2], a[N];
vector<int> v[N];
int main()
{
    int n, t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> l[i];
    for (int i = 1; i <= n; ++i)
        cin >> r[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int x = n; x >= 1; --x)
    {
        if (v[x].empty())
        {
            f[x][1] = w[x];
            continue;
        }
        int m = 0;
        long long s = 0;
        for (int y : v[x])
        {
            s += f[y][0];
            a[++m] = f[y][1] - f[y][0];
        }
        sort(a + 1, a + m + 1);
        f[x][0] = f[x][1] = 1LL << 60;
        for (int j = 0; j <= m; ++j)
        {
            if (j)
                s += a[j];
            int c = l[x] <= j && j <= r[x];
            f[x][c] = min(f[x][c], s);
        }
    }
    cout << f[1][t];
}
