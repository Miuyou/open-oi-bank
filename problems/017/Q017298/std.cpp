#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
int a[N][31];
long long f[N][31];
vector<int> v[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= k; ++j)
            cin >> a[i][j];
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
    }
    for (int x = n; x >= 1; --x)
    {
        for (int j = 1; j <= k; ++j)
        {
            long long t = x == n ? 0 : inf;
            for (int y : v[x])
                t = min(t, f[y][j]);
            f[x][j] = t == inf ? inf : max(0LL, t + a[x][j]);
        }
    }
    for (int x = 1; x <= n; ++x)
    {
        long long ans = *max_element(f[x] + 1, f[x] + k + 1);
        cout << (ans == inf ? -1 : ans) << " ";
    }
}
