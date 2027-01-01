#include <bits/stdc++.h>
using namespace std;
const int M = 8000, N = 2 * M + 1;
const long long inf = 1LL << 60;
long long f[N], g[N];
int main()
{
    int n;
    cin >> n;
    int l = M, r = M;
    while (n--)
    {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        fill(g + l - b, g + r + a + 1, inf);
        for (int x = l; x <= r; ++x)
            if (f[x] != inf)
            {
                g[x + a] = min(g[x + a], f[x] + c * abs(x + a - M));
                g[x - b] = min(g[x - b], f[x] + c * abs(x - b - M));
            }
        l -= b, r += a;
        copy(g + l, g + r + 1, f + l);
    }
    cout << *min_element(f + l, f + r + 1);
}
