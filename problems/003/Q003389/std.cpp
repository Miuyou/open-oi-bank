#include <bits/stdc++.h>
using namespace std;
const int N = 17;
long long p[N][N], f[1 << N];
int cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        x--;
        for (int y = 0; y < m; ++y)
            p[y][x] += cnt[y];
        cnt[x]++;
    }
    int all = (1 << m) - 1;
    fill(f + 1, f + all + 1, 1LL << 60);
    for (int s = 0; s < all; ++s)
    {
        for (int x = 0; x < m; ++x)
        {
            if (s >> x & 1)
                continue;
            long long cost = f[s];
            for (int y = 0; y < m; ++y)
                if (s >> y & 1)
                    cost += p[x][y];
            int t = s | (1 << x);
            f[t] = min(f[t], cost);
        }
    }
    cout << f[all];
}
