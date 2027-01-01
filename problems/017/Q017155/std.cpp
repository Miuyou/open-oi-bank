#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[20010], g[20010];
int main()
{
    int n, s = 0;
    long long b;
    cin >> n >> b;
    while (n--)
    {
        int w;
        long long a, h, c;
        cin >> a >> h >> c >> w;
        fill(g, g + s + w + 1, inf);
        for (int x = 0; x <= s; ++x)
        {
            if (f[x] == inf)
                continue;
            long long v = f[x] - a - h * x;
            g[x] = min(g[x], v);
            if (v + c <= b)
                g[x + w] = min(g[x + w], v + c);
        }
        s += w;
        copy(g, g + s + 1, f);
    }
    while (f[s] == inf)
        --s;
    cout << s << " " << b - f[s];
}
