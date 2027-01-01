#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
int main()
{
    int n, q, g = 0, last = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        s += 1LL * a[i] * w;
        if (i > 1)
            g = gcd(g, abs(w - last));
        last = w;
    }
    while (q--)
    {
        long long x;
        cin >> x;
        long long d = abs(x - s);
        if (!g)
            cout << d << "\n";
        else
        {
            long long r = d % g;
            cout << min(r, g - r) << "\n";
        }
    }
}
