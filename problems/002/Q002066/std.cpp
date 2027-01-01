#include <bits/stdc++.h>
using namespace std;
struct Num
{
    long long a, b;
};
int m, c;
Num operator*(Num x, Num y)
{
    return {(x.a * y.a + x.b * y.b % m * c) % m, (x.a * y.b + x.b * y.a) % m};
}
Num power(Num x, long long n)
{
    Num ans = {1 % m, 0};
    while (n)
    {
        if (n & 1)
            ans = ans * x;
        x = x * x;
        n >>= 1;
    }
    return ans;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        int a, b;
        long long k;
        scanf("%d%d%d%lld%d", &a, &b, &c, &k, &m);
        c = (c % m + m) % m;
        Num ans = power({(a % m + m) % m, (b % m + m) % m}, k);
        printf("%lld %lld\n", ans.a, ans.b);
    }
}
