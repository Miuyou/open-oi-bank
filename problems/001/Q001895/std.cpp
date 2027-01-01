#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long t, d = 1;
    cin >> n >> t;
    while (n--)
    {
        int p;
        scanf("%d", &p);
        if (!d)
            continue;
        d /= gcd(d, p);
        if (d > t / p)
            d = 0;
        else
            d *= p;
    }
    if (d)
        cout << d << ' ' << t / d;
    else
        cout << "-1 0";
}
