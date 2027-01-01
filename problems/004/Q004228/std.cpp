#include <bits/stdc++.h>
using namespace std;
int mod;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
const int N = 125;
using Row = array<long long, N>;
int m;
Row read()
{
    Row a{};
    for (int i = 0; i < m; ++i)
        scanf("%lld", &a[i]);
    return a;
}
struct Basis
{
    Row b[N]{};
    int r = 0;
    bool insert(Row a)
    {
        for (int i = 0; i < m; ++i)
        {
            if (!a[i])
                continue;
            if (!b[i][i])
            {
                long long k = power(a[i], mod - 2);
                for (int j = i; j < m; ++j)
                    b[i][j] = k * a[j] % mod;
                ++r;
                return true;
            }
            long long k = a[i];
            for (int j = i; j < m; ++j)
                a[j] = (a[j] - k * b[i][j] % mod + mod) % mod;
        }
        return false;
    }
};
int main()
{
    int n;
    cin >> n >> m >> mod;
    Basis t;
    Row b = read();
    for (int i = 2; i <= n; ++i)
    {
        Row a = read();
        for (int j = 0; j < m; ++j)
            a[j] = (a[j] - b[j] + mod) % mod;
        t.insert(a);
    }
    int p = mod;
    mod = 1000000007;
    cout << power(p, t.r) << " " << t.r + 1;
}
