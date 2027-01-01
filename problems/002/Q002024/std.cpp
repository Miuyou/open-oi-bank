#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
const int mod = 1000000007;
int cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++cnt[(x % m + m) % m];
    }
    int best = 0;
    long long ways = 1;
    for (int i = 0; i < m; ++i)
    {
        int j = (m - i) % m;
        if (i > j)
            continue;
        if (i == j)
        {
            if (cnt[i])
            {
                ++best;
                ways = ways * cnt[i] % mod;
            }
        }
        else
        {
            best += max(cnt[i], cnt[j]);
            if (cnt[i] && cnt[i] == cnt[j])
                ways = ways * 2 % mod;
        }
    }
    cout << best << ' ' << ways;
}
