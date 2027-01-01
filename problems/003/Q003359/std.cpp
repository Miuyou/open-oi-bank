#include <bits/stdc++.h>
using namespace std;
const int N = 505;
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long f[N][105];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 2; i <= n; ++i)
    {
        int p, w;
        cin >> p >> w;
        v[p].push_back({i, w});
    }
    for (int x = n; x >= 1; --x)
    {
        for (auto [y, w] : v[x])
        {
            for (int j = k; j >= 0; --j)
            {
                long long best = 1LL << 60;
                for (int b = 0; b <= j; ++b)
                {
                    long long t = f[y][b] + w;
                    if (b)
                        t = min(t, f[y][b - 1] + w / 2);
                    best = min(best, max(f[x][j - b], t));
                }
                f[x][j] = best;
            }
        }
    }
    cout << f[1][k];
}
