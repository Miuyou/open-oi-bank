#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int p[N], w[510], ans[510];
int main()
{
    int n, c;
    cin >> n >> c;
    p[0] = -1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        for (int j = c; j >= w[i]; --j)
        {
            if (!p[j] && p[j - w[i]])
                p[j] = i;
        }
    }
    if (!p[c])
    {
        cout << -1;
        return 0;
    }
    int k = 0;
    while (c)
    {
        int i = p[c];
        ans[++k] = i;
        c -= w[i];
    }
    cout << k;
    for (int i = k; i >= 1; --i)
        cout << " " << ans[i];
}
