#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
bool f[N], g[N];
int main()
{
    int n, s = 0;
    cin >> n;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        for (int j = 0; j <= s; ++j)
        {
            if (f[j])
                g[j] = g[j + x] = g[abs(j - x)] = 1;
        }
        s += x;
        for (int j = 0; j <= s; ++j)
            f[j] = g[j];
    }
    int cnt = 0, k = 1;
    for (int j = 1; j <= s; ++j)
        cnt += f[j];
    while (f[k])
        k++;
    cout << cnt << " " << k;
}
