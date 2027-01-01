#include <bits/stdc++.h>
using namespace std;
void print(long long p, long long q)
{
    long long d = gcd(p, q);
    cout << p / d << " " << q / d << "\n";
}
int main()
{
    int n;
    long long c, p = 0, q = 0;
    cin >> n >> c;
    while (n--)
    {
        long long a, w;
        scanf("%lld%lld", &a, &w);
        p += (a - c) * w;
        q += w;
    }
    print(p, q);
}
