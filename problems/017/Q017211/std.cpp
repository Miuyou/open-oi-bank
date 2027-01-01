#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], f[N];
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
        int k = v[x].size();
        f[x] = a[x] + k;
        if (k == 1)
            f[x] = max(f[x], f[v[x][0]]);
        if (k == 2)
        {
            int u = f[v[x][0]], w = f[v[x][1]];
            f[x] = max(f[x], max(u, w) + (u == w));
        }
    }
    cout << f[1];
}
