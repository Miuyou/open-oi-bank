#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
const long long inf = 1LL << 62;
int n, L, R, c[N], q[N];
pair<long long, int> f[N];
pair<long long, int> solve(long long x)
{
    int l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        int j = i - L;
        if (j >= 0 && f[j].first != inf)
        {
            while (l < r && f[q[r - 1]] >= f[j])
                --r;
            q[r++] = j;
        }
        while (l < r && q[l] < i - R)
            ++l;
        if (l == r)
            f[i] = {inf, 0};
        else
        {
            f[i] = f[q[l]];
            f[i].first += c[i] - x;
            --f[i].second;
        }
    }
    return f[n];
}
int main()
{
    int k;
    cin >> n >> k >> L >> R;
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i];
        s += abs(c[i]);
    }
    if (1LL * k * L > n || 1LL * k * R < n)
    {
        cout << "Impossible";
        return 0;
    }
    long long l = -2 * s, r = 2 * s;
    while (l < r)
    {
        long long m = l + (r - l) / 2;
        if (-solve(m).second >= k)
            r = m;
        else
            l = m + 1;
    }
    cout << solve(l).first + k * l;
}
