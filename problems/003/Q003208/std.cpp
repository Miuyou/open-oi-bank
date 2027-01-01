#include <bits/stdc++.h>
using namespace std;
using ll = long long;
void print(ll p, ll q)
{
    ll g = gcd(p, q);
    printf("%lld %lld", p / g, q / g);
}
int main()
{
    ll a, b;
    int q;
    cin >> a >> b >> q;
    while (q--)
    {
        ll u, v, c;
        scanf("%lld%lld%lld", &u, &v, &c);
        ll d = a * a * u * u + b * b * v * v;
        if (c * c > d)
            puts("NONE");
        else
        {
            print(c * a * a * u, d);
            putchar(' ');
            print(c * b * b * v, d);
            putchar('\n');
        }
    }
}
