#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
const long long inf = 1LL << 60;
long long f[N], g[N];
int main()
{
    int n, k;
    cin >> n >> k;
    fill(f + 1, f + k + 1, -inf);
    while (n--)
    {
        int a, b;
        cin >> a >> b;
        fill(g, g + k + 1, -inf);
        for (int j = 0; j <= k; ++j)
        {
            if (f[j] == -inf)
                continue;
            int t = min(k, j + 1);
            g[0] = max(g[0], f[j]);
            g[t] = max(g[t], f[j] + a + (t == k ? b : 0));
        }
        copy(g, g + k + 1, f);
    }
    cout << *max_element(f, f + k + 1);
}
