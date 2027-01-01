#include <bits/stdc++.h>
using namespace std;
long long g[200010];
int main()
{
    int n, id = 0;
    long long last = 0, s = 0, best = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        g[i] = x - last - 1;
        last = x;
        if ((n - i) % 2 == 0)
            s ^= g[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        long long d;
        if ((n - i) % 2 == 0)
            d = g[i] - (g[i] ^ s);
        else
            d = (g[i + 1] ^ s) - g[i + 1];
        if (d > 0 && d <= g[i] && (!id || d < best))
        {
            best = d;
            id = i;
        }
    }
    if (!id)
        cout << -1;
    else
        cout << id << " " << best;
}
