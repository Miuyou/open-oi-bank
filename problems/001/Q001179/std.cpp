#include <bits/stdc++.h>
using namespace std;
int seen[2][1000005];

int main()
{
    int m, x, t, a, b, k;
    cin >> m >> x >> t >> a >> b >> k;
    int u = 0, step = 0;
    while (true)
    {
        if (u == 0 && x == t)
        {
            cout << "STOP " << step;
            break;
        }
        if (seen[u][x])
        {
            int p = seen[u][x] - 1;
            cout << "LOOP " << p << ' ' << step - p;
            break;
        }
        seen[u][x] = step + 1;
        if (u == 0)
        {
            x = (x + a) % m;
            u = 1;
        }
        else if (x < k)
            u = 0;
        else
            x = (x + b) % m;
        ++step;
    }
}
