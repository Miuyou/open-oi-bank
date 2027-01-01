#include <bits/stdc++.h>
using namespace std;
const int N = 4010, inf = 1000000000;
char s[N];
int f[N], g[N], h[N];
int main()
{
    int n, k;
    cin >> n >> k >> (s + 1);
    fill(f + 1, f + k + 1, inf);
    fill(g, g + k + 1, inf);
    fill(h, h + k + 1, inf);
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        int a = s[i] == '1' ? c : 0, b = c - a;
        for (int j = k; j >= 0; --j)
        {
            f[j] = min(f[j], h[j]) + a;
            h[j] = min(g[j], h[j]) + b;
            g[j] = j ? f[j - 1] + b : inf;
        }
    }
    int ans = min(f[k], h[k]);
    cout << (ans >= inf ? -1 : ans);
}
