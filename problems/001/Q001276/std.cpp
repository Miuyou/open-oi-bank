#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
const int mod = 1000000007;
int sum[N];
int main()
{
    int n;
    long long k;
    string s;
    cin >> n >> k >> s;
    int g = gcd(n, k);
    for (int i = 0; i < n; ++i)
        sum[i % g] += s[i] - '0';
    long long ans = 0;
    for (int i = 0; i < n; ++i)
        ans = (ans * 10 + sum[i % g]) % mod;
    cout << ans;
}
