#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int odd[65], zero[65], cost[65], cnt[65];
int main()
{
    int n, d;
    cin >> n >> d;
    fill(cost, cost + d, INT_MAX);
    for (int i = 1; i <= n; ++i)
    {
        string a;
        int w;
        cin >> a >> w;
        for (int j = 0; j < d; ++j)
        {
            if (a[j] == '1')
                odd[j] ^= 1;
            if (a[j] != '?')
                continue;
            if (!w)
                ++zero[j];
            else
            {
                if (w < cost[j])
                {
                    cost[j] = w;
                    cnt[j] = 0;
                }
                if (w == cost[j])
                    ++cnt[j];
            }
        }
    }
    long long sum = 0, ways = 1;
    for (int j = 0; j < d; ++j)
    {
        if (zero[j])
        {
            for (int k = 1; k < zero[j]; ++k)
                ways = ways * 2 % mod;
        }
        else if (odd[j])
        {
            if (!cnt[j])
            {
                cout << "-1 0";
                return 0;
            }
            sum += cost[j];
            ways = ways * cnt[j] % mod;
        }
    }
    cout << sum << " " << ways;
}
