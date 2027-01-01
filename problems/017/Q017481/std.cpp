#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
const long long inf = 1LL << 60;
long long f[N], g[N];
int q[N];
int main()
{
    int n, m, s;
    cin >> n >> m >> s;
    for (int j = 1; j <= m; ++j)
        f[j] = j == s ? 0 : -inf;
    for (int i = 1; i <= n; ++i)
    {
        int L, R;
        cin >> L >> R;
        int l = 1, r = 0, x = 1;
        for (int j = 1; j <= m; ++j)
        {
            int a;
            cin >> a;
            while (x <= m && x <= j + L)
            {
                if (f[x] != -inf)
                {
                    while (l <= r && f[q[r]] <= f[x])
                        --r;
                    q[++r] = x;
                }
                ++x;
            }
            while (l <= r && q[l] < j - R)
                ++l;
            g[j] = l <= r ? f[q[l]] + a : -inf;
        }
        copy(g + 1, g + m + 1, f + 1);
    }
    cout << *max_element(f + 1, f + m + 1);
}
