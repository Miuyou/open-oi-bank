#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 1000000, mod = 1000000007;
int p[M + 1], b[M + 1], a[N], sum[N];
struct Window
{
    int l = 1, cnt[M + 1] = {};
    long long pairs = 0;
    void add(int x, int limit)
    {
        pairs += cnt[x];
        ++cnt[x];
        while (pairs > limit)
        {
            int y = a[l++];
            --cnt[y];
            pairs -= cnt[y];
        }
    }
};
Window w[2];
int main()
{
    int n;
    cin >> n;
    vector<int> primes;
    b[1] = 1;
    for (int i = 2; i <= M; ++i)
    {
        if (!p[i])
        {
            primes.push_back(i);
            p[i] = i;
        }
        int y = i / p[i];
        b[i] = y % p[i] ? b[y] * p[i] : b[y / p[i]];
        for (int d : primes)
        {
            if (d > M / i)
                break;
            p[i * d] = d;
            if (d == p[i])
                break;
        }
    }
    int ans = 0;
    sum[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        a[i] = b[x];
        for (int j = 0; j <= 1; ++j)
            w[j].add(a[i], j);
        ans = (sum[w[0].l - 1] - sum[w[1].l - 1] + mod) % mod;
        sum[i + 1] = (sum[i] + ans) % mod;
    }
    cout << ans;
}
