#include <bits/stdc++.h>
using namespace std;
const int V = 1000;
long long c[2 * V + 1];
bool ok[2 * V + 1];
int main()
{
    int n, cards = 0;
    long long ways = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++c[x + V];
    }
    for (int x = -V; x <= V; ++x)
    {
        if (!c[x + V])
            continue;
        for (int y = x; y <= V; ++y)
        {
            int z = x + y;
            if (z < -V || z > V)
                continue;
            long long a = c[x + V], b = c[y + V];
            long long t = x == y ? a * (a - 1) / 2 : a * b;
            long long w = c[z + V] - (x == z) - (y == z);
            if (t > 0 && w > 0)
            {
                ways += t * w;
                ok[z + V] = true;
            }
        }
    }
    for (int i = 0; i <= 2 * V; ++i)
        if (ok[i])
            cards += c[i];
    cout << cards << " " << ways << "\n";
}
