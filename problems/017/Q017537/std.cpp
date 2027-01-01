#include <bits/stdc++.h>
using namespace std;
const int N = 200001;
bitset<N> f, g;
int main()
{
    int n, k;
    cin >> n >> k;
    int ans = INT_MAX;
    f[0] = g[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        auto h = f;
        if (a >= k)
            ans = min(ans, a);
        else
            h |= g << a;
        g = f;
        f = h;
    }
    for (int i = k; i <= 2 * k - 2; ++i)
    {
        if (f[i])
        {
            ans = min(ans, i);
            break;
        }
    }
    cout << (ans == INT_MAX ? -1 : ans);
}
