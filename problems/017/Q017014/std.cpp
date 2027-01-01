#include <bits/stdc++.h>
using namespace std;
const int N = 4010;
long long b[N], w[N], v[N], f[N];
int main()
{
    int n;
    long long d;
    cin >> n >> d;
    int m = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> b[i] >> w[i];
        b[i] -= (i - 1) * d;
        if (b[i] > 0)
            v[++m] = b[i];
    }
    sort(v + 1, v + m + 1);
    m = unique(v + 1, v + m + 1) - v - 1;
    for (int i = 1; i <= n; ++i)
    {
        long long best = 1LL << 60;
        for (int j = 1; j <= m; ++j)
        {
            best = min(best, f[j]);
            f[j] = best + w[i] * abs(v[j] - b[i]);
        }
    }
    cout << *min_element(f + 1, f + m + 1);
}
