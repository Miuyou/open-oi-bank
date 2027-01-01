#include <bits/stdc++.h>
using namespace std;
const int N = 20010;
long long f[26][N];
int main()
{
    int n, k, sum = 0;
    long long b;
    cin >> n >> k >> b;
    memset(f, 0x3f, sizeof f);
    f[0][0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int v;
        long long c;
        cin >> v >> c;
        sum += v;
        for (int t = min(i, k); t >= 1; --t)
        {
            for (int j = sum; j >= v; --j)
                f[t][j] = min(f[t][j], f[t - 1][j - v] + c);
        }
    }
    for (int j = sum; j >= 0; --j)
    {
        if (f[k][j] <= b)
        {
            cout << j;
            return 0;
        }
    }
    cout << -1;
}
