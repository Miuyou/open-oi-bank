#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[5010], g[5010];
int main()
{
    int n, k;
    cin >> n >> k;
    fill(f + 1, f + k, -inf);
    while (n--)
    {
        long long w, a, b;
        cin >> w >> a >> b;
        fill(g, g + k, -inf);
        for (int j = 0; j < k; ++j)
        {
            if (f[j] == -inf)
                continue;
            g[j] = max(g[j], f[j] - (j ? b : 0));
            int r = (j + 1) % k;
            g[r] = max(g[r], f[j] + w - (j ? 0 : a) - (r ? b : 0));
        }
        copy(g, g + k, f);
    }
    cout << *max_element(f, f + k);
}
