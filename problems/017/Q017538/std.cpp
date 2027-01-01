#include <bits/stdc++.h>
using namespace std;
const int N = 110, M = 1000001;
int a[N], b[N];
bitset<M> build(int w[], int n, int u)
{
    bitset<M> f;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
        for (int t = w[i]; t <= u; t *= 2)
            f |= f << t;
    return f;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> b[i];
    int u = *min_element(a + 1, a + n + 1);
    u *= *min_element(b + 1, b + m + 1);
    auto f = build(a, n, u) & build(b, m, u);
    for (int t = 1; t <= u; ++t)
    {
        if (f[t])
        {
            cout << t;
            break;
        }
    }
}
