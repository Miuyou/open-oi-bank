#include <bits/stdc++.h>
using namespace std;
const int N = 20010;
long long f[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        int w[4], k;
        long long v[4];
        cin >> w[0] >> v[0] >> k;
        int m = 1;
        for (int j = 0; j < k; ++j)
        {
            int p, x;
            cin >> p >> x;
            for (int t = 0; t < m; ++t)
            {
                w[t + m] = w[t] + p;
                v[t + m] = v[t] + x;
            }
            m *= 2;
        }
        for (int j = c; j >= w[0]; --j)
        {
            for (int t = 0; t < m; ++t)
            {
                if (j >= w[t])
                    f[j] = max(f[j], f[j - w[t]] + v[t]);
            }
        }
    }
    cout << f[c];
}
