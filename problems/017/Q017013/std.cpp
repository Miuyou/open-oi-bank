#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[31], g[31];
int main()
{
    int n;
    cin >> n;
    fill(f + 1, f + 31, -inf);
    while (n--)
    {
        int a, b;
        cin >> a >> b;
        fill(g, g + 31, -inf);
        for (int j = 0; j <= 30; ++j)
            if (f[j] != -inf)
            {
                int t = min(30, j + 1);
                g[t] = max(g[t], f[j] + a);
                g[0] = max(g[0], f[j] + min((1 << j) - 1, b));
            }
        copy(g, g + 31, f);
    }
    cout << *max_element(f, f + 31);
}
