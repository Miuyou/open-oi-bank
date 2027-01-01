#include <bits/stdc++.h>
using namespace std;
const int N = 310;
const long long inf = 1LL << 60;
int c[N], w[N];
vector<int> v[N];
long long f[N][N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p >> c[i] >> w[i];
        v[p].push_back(i);
    }
    for (int x = n; x >= 0; --x)
    {
        fill(f[x], f[x] + k + 1, -inf);
        if (c[x] > k)
            continue;
        f[x][c[x]] = w[x];
        for (auto y : v[x])
        {
            for (int j = k; j >= c[x]; --j)
            {
                for (int b = 1; b <= j - c[x]; ++b)
                {
                    if (f[x][j - b] == -inf || f[y][b] == -inf)
                        continue;
                    f[x][j] = max(f[x][j], f[x][j - b] + f[y][b]);
                }
            }
        }
    }
    if (f[0][k] == -inf)
        cout << "Impossible";
    else
        cout << f[0][k];
}
