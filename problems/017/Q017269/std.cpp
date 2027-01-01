#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int x[N], k[N], w[N];
long long f[N], g[N];
vector<int> a[N];
long long get(int l, int r)
{
    if (l > r)
        return 0;
    long long u = 0, v = f[l];
    for (int j = l + 1; j <= r; ++j)
    {
        long long t = max(v + f[j], u + g[j - 1] + g[j] + w[j - 1]);
        u = v;
        v = t;
    }
    return v;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> x[i] >> k[i];
        a[i].resize(k[i] + 1);
        for (int &t : a[i])
            cin >> t;
    }
    for (int i = m; i >= 1; --i)
    {
        int l = n - k[i] + 1, r = n, u = x[i];
        for (int j = l; j < r; ++j)
            w[j] = a[i][j - l + 1];
        long long A = get(l, r);
        long long B = max(a[i][0] + g[l] + get(l + 1, r), a[i][k[i]] + g[r] + get(l, r - 1));
        f[u] = max(f[u] + A, g[u] + B);
        g[u] += A;
        n -= k[i];
    }
    cout << f[1];
}
