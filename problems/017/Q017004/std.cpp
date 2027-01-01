#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long s, t;
    cin >> n >> s >> t;
    long long x = s, y = s, f = 0, g = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long u, v, c;
        cin >> u >> v >> c;
        long long a = min(max(f, abs(x - u)), max(g, abs(y - u)));
        long long b = min(max(f, abs(x - v) + c), max(g, abs(y - v) + c));
        x = v, y = u;
        f = a, g = b;
    }
    cout << min(max(f, abs(x - t)), max(g, abs(y - t)));
}
