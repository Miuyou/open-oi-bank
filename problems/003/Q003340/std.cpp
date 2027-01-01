#include <bits/stdc++.h>
using namespace std;
const int N = 355;
const long long inf = 1LL << 60;
vector<int> v[N];
long long f[N][N], w[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p >> w[i];
        v[p].push_back(i);
    }
    long long ans = inf;
    for (int x = n; x >= 1; --x)
    {
        fill(f[x] + 2, f[x] + k + 1, inf);
        for (int y : v[x])
        {
            for (int j = k; j >= 1; --j)
            {
                long long best = min(inf, f[x][j] + w[y]);
                for (int b = 1; b < j; ++b)
                    best = min(best, f[x][j - b] + f[y][b]);
                f[x][j] = best;
            }
        }
        ans = min(ans, f[x][k] + w[x]);
    }
    cout << ans;
}
