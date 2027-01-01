#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
long long f[N];
int main()
{
    long long cap, w;
    int n, m = 0, v;
    cin >> n >> cap;
    memset(f, 0x3f, sizeof f);
    f[0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w >> v;
        m += v;
        for (int j = m; j >= v; --j)
            f[j] = min(f[j], f[j - v] + w);
    }
    while (f[m] > cap)
        --m;
    cout << m << " " << f[m];
}
