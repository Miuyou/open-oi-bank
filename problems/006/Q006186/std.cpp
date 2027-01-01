#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long z = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            z = z * a % m;
        a = a * a % m;
    }
    return z;
}
int main()
{
    int p, n, q;
    cin >> p >> n >> q;
    vector<int> v;
    int k = p - 1;
    for (int i = 2; i * i <= k; ++i)
        if (k % i == 0)
        {
            v.push_back(i);
            while (k % i == 0)
                k /= i;
        }
    if (k > 1)
        v.push_back(k);
    long long d = 1;
    while (n--)
    {
        int x;
        cin >> x;
        int t = p - 1;
        for (int z : v)
            while (t % z == 0 && power(x, t / z, p) == 1)
                t /= z;
        d = lcm(d, 1LL * t);
    }
    while (q--)
    {
        int x;
        cin >> x;
        puts(x && power(x, d, p) == 1 ? "Yes" : "No");
    }
}
