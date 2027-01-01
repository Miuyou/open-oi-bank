#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int cnt[200005];
int main()
{
    int n;
    cin >> n;
    long long f = 1, g = 0;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        vector<int> c(k);
        long long a = 0;
        for (int &x : c)
        {
            cin >> x;
            a += 2 * cnt[x];
            ++cnt[x];
        }
        for (int x : c)
            cnt[x] = 0;
        long long b = (1LL * k * (k - 1) - a) % mod;
        a %= mod;
        g = (g * b + f * a) % mod;
        f = f * b % mod;
    }
    cout << g << "\n";
}
