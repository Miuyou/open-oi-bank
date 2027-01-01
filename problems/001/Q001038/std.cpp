#include <bits/stdc++.h>
using namespace std;
long long f[200005];
int main()
{
    int n, w;
    cin >> n >> w;
    long long t = -1;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        cin >> d;
        t = max(t + 1, f[max(0, i - w)]);
        f[i] = max(f[i - 1], t + d);
    }
    cout << t << ' ' << f[n];
}
