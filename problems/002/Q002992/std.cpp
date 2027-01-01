#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
int phi[N];
void sieve(int n)
{
    for (int i = 1; i <= n; ++i)
        phi[i] = i;
    for (int i = 2; i <= n; ++i)
        if (phi[i] == i)
            for (int j = i; j <= n; j += i)
                phi[j] -= phi[j] / i;
}
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    sieve(n);
    for (int b = 2; b <= n; ++b)
    {
        if (k > phi[b])
        {
            k -= phi[b];
            continue;
        }
        for (int a = 1; a < b; ++a)
        {
            if (gcd(a, b) != 1)
                continue;
            --k;
            if (k == 0)
            {
                cout << a << ' ' << b << '\n';
                return 0;
            }
        }
    }
    cout << -1 << '\n';
}
