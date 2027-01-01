#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
int a[N], c[N];
long long f[N];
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
        cin >> c[i];
    long long ans = -inf;
    for (int x = n; x >= 1; --x)
    {
        long long u = -inf, w = -inf, sum = 0;
        for (int y : v[x])
        {
            if (f[y] > u)
                w = u, u = f[y];
            else
                w = max(w, f[y]);
            sum += max(f[y], 0LL);
        }
        f[x] = a[x];
        if (u != -inf)
            f[x] = max(f[x], (u > 0 ? sum : u) - c[x]);
        ans = max(ans, a[x] + max(0LL, u));
        if (w != -inf)
            ans = max(ans, (w > 0 ? sum : u + w) - c[x]);
    }
    cout << ans;
}
