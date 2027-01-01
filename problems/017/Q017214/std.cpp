#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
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
    for (int x = n; x >= 1; --x)
    {
        int m = v[x].size();
        if (!m)
            continue;
        if (m == 1)
        {
            f[x] = f[v[x][0]];
            continue;
        }
        int b = 1000000000;
        long long t = 1LL << 60;
        for (int y : v[x])
        {
            b = min(b, a[y]);
            t = min(t, f[y] + a[y]);
        }
        f[x] = t + 1LL * (m - 2) * b;
    }
    cout << f[1];
}
