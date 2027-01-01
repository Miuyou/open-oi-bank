#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int w[N], c[N];
long long f[N], a[N];
vector<int> v[N];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int x = n; x >= 1; --x)
    {
        if (v[x].empty())
        {
            f[x] = w[x] - c[x];
            continue;
        }
        int t = v[x][0];
        for (int y : v[x])
            if (f[y] > f[t])
                t = y;
        f[x] = f[t] + w[x];
        for (int y : v[x])
            if (y != t)
                a[++m] = f[y];
    }
    a[++m] = f[1];
    sort(a + 1, a + m + 1, greater<long long>());
    long long sum = 0;
    for (int i = 1; i <= m; ++i)
    {
        sum += a[i];
        cout << sum << " ";
    }
}
