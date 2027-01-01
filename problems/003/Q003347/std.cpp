#include <bits/stdc++.h>
using namespace std;
const int N = 310;
const long long inf = 1LL << 60;
vector<int> v[N];
long long f[N][N];
int a[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        v[p].push_back(i);
    }
    for (int x = n; x >= 1; --x)
    {
        fill(f[x] + 1, f[x] + k + 1, -inf);
        for (auto y : v[x])
        {
            for (int j = k; j >= 1; --j)
            {
                for (int b = 1; b <= j; ++b)
                {
                    if (f[x][j - b] == -inf || f[y][b] == -inf)
                        continue;
                    f[x][j] = max(f[x][j], f[x][j - b] + f[y][b]);
                }
            }
        }
        f[x][1] = max(f[x][1], 1LL * a[x]);
        f[x][0] = -inf;
    }
    if (f[1][k] == -inf)
        cout << "Impossible";
    else
        cout << f[1][k];
}
