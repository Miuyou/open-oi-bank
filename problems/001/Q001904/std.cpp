#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int n, m, u, v;
        long long t;
        scanf("%d%d%d%d%lld", &n, &m, &u, &v, &t);
        int a = n / gcd(n, u), b = m / gcd(m, v);
        long long len = 1LL * (a / gcd(a, b)) * b;
        printf("%lld %lld\n", len, min(t + 1, len));
    }
}
