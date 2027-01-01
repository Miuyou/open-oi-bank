#include <bits/stdc++.h>
using namespace std;
set<int> used;
bool ok = true;
void add(int p)
{
    if (!used.insert(p).second)
        ok = false;
}
int main()
{
    int n, g = 0;
    cin >> n;
    while (n--)
    {
        int x;
        cin >> x;
        g = gcd(g, x);
        for (int p = 2; p <= x / p; ++p)
        {
            if (x % p)
                continue;
            add(p);
            while (x % p == 0)
                x /= p;
        }
        if (x > 1)
            add(x);
    }
    cout << (g > 1 ? 0 : ok ? 2
                            : 1);
}
