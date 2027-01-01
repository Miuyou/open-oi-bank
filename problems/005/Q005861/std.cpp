#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b;
    int q;
    cin >> a >> b >> q;
    long long g = gcd(a, b);
    vector<long long> d, e;
    for (long long i = 1; i * i <= g; ++i)
        if (g % i == 0)
        {
            d.push_back(i);
            if (i * i != g)
                e.push_back(g / i);
        }
    d.insert(d.end(), e.rbegin(), e.rend());
    while (q--)
    {
        long long l, r;
        cin >> l >> r;
        auto x = lower_bound(d.begin(), d.end(), l), y = upper_bound(d.begin(), d.end(), r);
        cout << y - x << " " << (x == y ? -1 : *(y - 1)) << "\n";
    }
}
