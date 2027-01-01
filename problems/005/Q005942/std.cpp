#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
bool st[N];
int p[N], tot;
void init(int n)
{
    for (int i = 2; i <= n; ++i)
        if (!st[i])
        {
            p[++tot] = i;
            if (i <= n / i)
                for (int j = i * i; j <= n; j += i)
                    st[j] = 1;
        }
}
long long countp(long long n, long long prime)
{
    long long t = 0;
    while (n)
    {
        n /= prime;
        t += n;
    }
    return t;
}
const int mod = 998244353;
int f[510];
int main()
{
    int n, k;
    cin >> n >> k;
    init(n);
    f[1] = 1;
    for (int i = 1; i <= tot; ++i)
    {
        int t = countp(n, p[i]);
        for (int j = k; j; --j)
            if (k % j == 0)
            {
                for (int b = 2; b <= t + 1 && j * b <= k; ++b)
                    if (k % (j * b) == 0)
                        f[j * b] = (f[j * b] + f[j]) % mod;
            }
    }
    cout << f[k];
}
