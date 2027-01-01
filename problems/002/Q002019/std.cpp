#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    long long cur = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        int r = (x % m + m) % m;
        ++cnt[r];
        if (r)
            cur += m - r;
    }
    long long best = cur;
    int pos = 0, num = 1;
    for (int t = 1; t < m; ++t)
    {
        cur += n - 1LL * m * cnt[t];
        if (cur < best)
        {
            best = cur;
            pos = t;
            num = 1;
        }
        else if (cur == best)
            ++num;
    }
    cout << best << ' ' << pos << ' ' << num;
}
