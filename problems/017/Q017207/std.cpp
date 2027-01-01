#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
int a[N];
long long f[N], g[N];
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
    for (int x = n; x >= 1; --x)
    {
        long long u = -inf, w = -inf, sum = 0;
        g[x] = -inf;
        for (int y : v[x])
        {
            if (f[y] > u)
                w = u, u = f[y];
            else
                w = max(w, f[y]);
            sum += max(0LL, f[y]);
            if (g[y] != -inf)
                g[x] = max(g[x], g[y] + a[x]);
        }
        f[x] = a[x] + max(0LL, u);
        if (w != -inf)
            g[x] = max(g[x], a[x] + (w > 0 ? sum : u + w));
    }
    if (g[1] == -inf)
        cout << "NONE";
    else
        cout << g[1];
}
