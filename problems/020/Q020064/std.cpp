#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
long long w[N][N], f[N][N];
int p[N][N];
int main()
{
    int n;
    cin >> n;
    for (int h = 1; h <= n; ++h)
    {
        for (int l = 1; l + h - 1 <= n; ++l)
            cin >> w[l][l + h - 1];
    }
    for (int l = 1; l <= n; ++l)
        p[l][l] = l;
    for (int h = 2; h <= n; ++h)
    {
        for (int l = 1; l + h - 1 <= n; ++l)
        {
            int r = l + h - 1, cut;
            long long cost;
            cin >> cost >> cut;
            f[l][r] = LLONG_MAX;
            for (int k = p[l][r - 1]; k <= min(r - 1, p[l + 1][r]); ++k)
            {
                long long x = f[l][k] + f[k + 1][r] + w[l][r];
                if (x < f[l][r])
                {
                    f[l][r] = x;
                    p[l][r] = k;
                }
            }
            if (cost != f[l][r] || cut != p[l][r])
            {
                cout << l << " " << r << " " << f[l][r] << " " << p[l][r] << "\n";
                return 0;
            }
        }
    }
    cout << 0 << "\n";
}
