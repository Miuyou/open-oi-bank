#include <bits/stdc++.h>
using namespace std;
long long countp(long long n, long long p)
{
    long long t = 0;
    while (n)
    {
        n /= p;
        t += n;
    }
    return t;
}
long long n, b, ans = LLONG_MAX;
void work(long long p, int k)
{
    long long v = countp(n / 2, p);
    if (p == 2)
        v += n / 2;
    if (n % 2)
        v = countp(n, p) - v;
    ans = min(ans, v / k);
}
int main()
{
    cin >> n >> b;
    for (long long p = 2; p * p <= b; ++p)
        if (b % p == 0)
        {
            int k = 0;
            while (b % p == 0)
            {
                b /= p;
                k++;
            }
            work(p, k);
        }
    if (b > 1)
        work(b, 1);
    cout << ans;
}
