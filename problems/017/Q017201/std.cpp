#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
int a[N], b[N];
long long f[N][2];
vector<int> v[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int x = n; x >= 1; --x)
    {
        long long u = inf, w = inf;
        for (int y : v[x])
        {
            long long t = max(f[y][0], f[y][1]);
            f[x][0] += t;
            t -= f[y][1];
            if (t < u)
                w = u, u = t;
            else
                w = min(w, t);
        }
        f[x][1] = f[x][0] + a[x];
        if (w != inf)
            f[x][1] += max(0LL, b[x] - u - w);
    }
    cout << max(f[1][0], f[1][1]);
}
