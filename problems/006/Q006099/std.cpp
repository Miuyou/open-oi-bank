#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long n, int m)
{
    long long s = 1 % m;
    for (a %= m; n; n >>= 1, a = a * a % m)
        if (n & 1)
            s = s * a % m;
    return s;
}
int main()
{
    int p, k;
    cin >> p >> k;
    int m = (p - 1) / 2;
    long long t = 1;
    for (int i = 0; i < k; ++i)
        t = t * (m - i) % p;
    long long v = power(t, p - 2, p);
    cout << v * v % p * (m % 2 ? 1 : p - 1) % p;
}
