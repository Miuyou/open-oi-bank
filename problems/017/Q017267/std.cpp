#include <bits/stdc++.h>
using namespace std;
const int N = 250010;
vector<int> v[N];
int d[N], q[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int x, y, z;
        cin >> x >> y >> z;
        int u = (x - 1) * n + y, w = (y - 1) * n + z;
        ++d[u];
        v[w].push_back(u);
    }
    int l = 1, r = 0;
    for (int i = 1; i <= n * n; ++i)
        if (!d[i])
            q[++r] = i;
    while (l <= r)
    {
        int x = q[l++];
        for (int y : v[x])
            if (!--d[y])
                q[++r] = y;
    }
    cout << n * n - r;
}
