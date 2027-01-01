#include <bits/stdc++.h>
using namespace std;
const int p = 998244353;
long long sum(long long n)
{
    n %= p;
    return n * (n + 1) / 2 % p;
}
long long sq(long long n)
{
    n %= p;
    return n * (n + 1) % p * (2 * n + 1) % p * 166374059 % p;
}
int main()
{
    long long n;
    cin >> n;
    long long ans = n % p * sum(n) % p;
    for (long long i = 1, j; i <= n; i = j + 1)
    {
        long long k = n / i;
        j = n / k;
        ans = (ans - k % p * (sq(j) - sq(i - 1))) % p;
    }
    cout << (ans + p) % p;
}
