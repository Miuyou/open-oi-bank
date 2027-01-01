#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long fac(int n)
{
    long long v = 1;
    for (int i = 2; i <= n; ++i)
        v = v * i % mod;
    return v;
}
int main()
{
    int n, k;
    cin >> n >> k;
    if (n == k)
        cout << fac(n - 1);
    else
        cout << fac(n - k) * fac(k) % mod;
}
