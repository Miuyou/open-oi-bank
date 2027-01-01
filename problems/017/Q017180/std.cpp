#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long s[N], f[2][N], w[N];
int q[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    int len = n;
    for (int i = 1; i <= m; ++i)
    {
        int d, t = i % 2;
        long long x, y, c;
        cin >> d >> x >> y >> c;
        int D = len - d, l = 1, r = 0;
        for (int p = 1; p + d - 1 <= n; ++p)
        {
            if (p + len - 1 <= n)
            {
                w[p] = f[1 - t][p] + p * (y - x);
                while (l <= r && w[q[r]] >= w[p])
                    --r;
                q[++r] = p;
            }
            while (l <= r && q[l] < p - D)
                ++l;
            f[t][p] = c * (s[p + d - 1] - s[p - 1]) + D * y + p * (x - y) + w[q[l]];
        }
        len = d;
    }
    cout << *min_element(f[m % 2] + 1, f[m % 2] + n - len + 2);
}
