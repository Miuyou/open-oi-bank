#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, g = 0, c = 0;
    cin >> n;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        g = gcd(g, x - i);
    }
    if (!g)
        cout << n - 1 << " " << n - 1;
    else
    {
        for (int i = 1; i * i <= g; ++i)
            if (g % i == 0)
                c += 1 + (i * i != g);
        cout << c << " " << g;
    }
}
