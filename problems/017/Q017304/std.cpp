#include <bits/stdc++.h>
using namespace std;
const int N = 17;
const long long inf = 1LL << 60;
long long f[1 << N][N];
int a[N], b[N];
int main()
{
    int n;
    cin >> n;
    int m = (1 << n) - 1;
    for (int s = 1; s <= m; ++s)
        fill(f[s], f[s] + n, inf);
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i] >> b[i];
        f[1 << i][i] = a[i] + b[i];
    }
    for (int s = 1; s < m; ++s)
    {
        long long sum = 0;
        for (int i = 0; i < n; ++i)
            if (s >> i & 1)
                sum += a[i];
        for (int i = 0; i < n; ++i)
            if (s >> i & 1)
            {
                for (int j = 0; j < n; ++j)
                    if (!(s >> j & 1))
                    {
                        int t = s | (1 << j);
                        f[t][j] = min(f[t][j], max(f[s][i], sum + b[i] + a[j] + b[j]));
                    }
            }
    }
    cout << *min_element(f[m], f[m] + n);
}
