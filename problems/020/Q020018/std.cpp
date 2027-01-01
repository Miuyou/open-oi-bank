#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int st[N];
long long peak[N], out[N];
long long used(int i, int t)
{
    long long s = 0;
    for (int j = max(1, i - 2); j < i; ++j)
    {
        if (t - st[j] == 1)
            s += peak[j];
        if (t - st[j] == 2)
            s += out[j];
    }
    return s;
}
int main()
{
    int n;
    long long m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        long long w, h, b, s;
        cin >> w >> h >> b >> s;
        long long in = (w * b + 31) / 32 * 4 * h;
        out[i] = (w * 3 + 7) / 8 * 8 * h;
        peak[i] = in + out[i] + s;
        if (peak[i] > m)
        {
            cout << -1;
            return 0;
        }
        int t = st[i - 1] + 1;
        while (used(i, t) + in > m || used(i, t + 1) + peak[i] > m)
            ++t;
        st[i] = t;
    }
    cout << st[n] + 2;
}
