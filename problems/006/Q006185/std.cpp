#include <bits/stdc++.h>
using namespace std;
int seen[1000010], pos[1000010];
int main()
{
    int a, m, x;
    long long k;
    cin >> a >> m >> x >> k;
    int n = 0, c = 0;
    while (!seen[a])
    {
        seen[a] = ++n;
        a *= 10;
        if (a / m == x)
            pos[++c] = n;
        a %= m;
    }
    int u = lower_bound(pos + 1, pos + c + 1, seen[a]) - pos - 1;
    if (k <= u)
    {
        cout << pos[k];
        return 0;
    }
    if (c == u)
    {
        cout << -1;
        return 0;
    }
    k -= u + 1;
    cout << pos[u + 1 + k % (c - u)] + k / (c - u) * (n - seen[a] + 1);
}
