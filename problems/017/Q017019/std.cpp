#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 998244353;
int v[N];
int main()
{
    int n, m, x;
    cin >> n >> m >> x;
    fill(v + 1, v + m + 1, 1);
    v[x] = 0;
    long long s = 1, b = 0, sum = m - 1;
    for (int i = 2; i <= n; ++i)
    {
        cin >> x;
        long long t = (s * v[x] + b + mod) % mod;
        b = (sum - b + mod) % mod;
        s = -s;
        v[x] = (mod - s * b) % mod;
        sum = ((m - 2) * sum + t + mod) % mod;
    }
    cout << sum;
}
