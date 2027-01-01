#include <bits/stdc++.h>
using namespace std;
const int N = 2005;
const long long inf = 1LL << 60;
long long f[N][N], a[N];
int q[N];
int main()
{
    int n, c, d;
    cin >> n >> c >> d;
    fill(f[0] + 1, f[0] + c + 1, -inf);
    for (int i = 1; i <= n; ++i)
    {
        int p, v, b, s;
        cin >> p >> v >> b >> s;
        int t = max(0, i - d - 1), l = 0, r = 0;
        for (int j = 0; j <= c; ++j)
        {
            f[i][j] = f[i - 1][j];
            if (f[t][j] != -inf)
            {
                a[j] = f[t][j] + 1LL * j * p;
                while (l < r && a[q[r - 1]] <= a[j])
                    --r;
                q[r++] = j;
            }
            while (l < r && q[l] < j - b)
                ++l;
            if (l < r)
                f[i][j] = max(f[i][j], a[q[l]] - 1LL * j * p);
        }
        l = r = 0;
        for (int j = c; j >= 0; --j)
        {
            if (f[t][j] != -inf)
            {
                a[j] = f[t][j] + 1LL * j * v;
                while (l < r && a[q[r - 1]] <= a[j])
                    --r;
                q[r++] = j;
            }
            while (l < r && q[l] > j + s)
                ++l;
            if (l < r)
                f[i][j] = max(f[i][j], a[q[l]] - 1LL * j * v);
        }
    }
    cout << f[n][0];
}
