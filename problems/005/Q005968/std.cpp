#include <bits/stdc++.h>
using namespace std;
const int N = 5000010;
int q, l[500010], r[500010], f[N];
vector<int> p;
int main()
{
    cin >> q;
    int n = 1;
    for (int i = 1; i <= q; ++i)
    {
        cin >> l[i] >> r[i];
        n = max(n, r[i]);
    }
    for (int i = 2; i <= n; ++i)
    {
        if (!f[i])
        {
            p.push_back(i);
            f[i] = 1;
        }
        for (int x : p)
        {
            if (x > n / i)
                break;
            f[i * x] = f[i] + 1;
            if (i % x == 0)
                break;
        }
    }
    for (int i = 2; i <= n; ++i)
        f[i] += f[i - 1];
    for (int i = 1; i <= q; ++i)
        printf("%d\n", f[r[i]] - f[l[i] - 1]);
}
