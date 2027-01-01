#include <bits/stdc++.h>
using namespace std;
long long f[5010];
int main()
{
    int n;
    long long h;
    cin >> n >> h;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        for (int j = i; j >= 1; --j)
            f[j] = max(f[j], f[j - 1] + a / j);
    }
    for (int j = 1; j <= n; ++j)
        if (f[j] >= h)
        {
            cout << j;
            return 0;
        }
    cout << -1;
}
