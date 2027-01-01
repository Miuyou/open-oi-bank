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
    cin >> n;
    long long s = 0, t = 0;
    while (n--)
    {
        long long a;
        scanf("%lld", &a);
        s += a;
        t += a * a;
    }
    print(t, s * s);
    print(t - s, s * (s - 1));
}
