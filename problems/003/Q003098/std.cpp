#include <bits/stdc++.h>
using namespace std;
long long c[4010], s[4010];
int main()
{
    int n, m;
    cin >> n >> m;
    c[0] = 1 % m;
    for (int t = 1; t <= n; ++t)
        for (int i = 0; i < t; ++i)
        {
            int j = t - 1 - i;
            long long cnt = c[i] * c[j] % m;
            c[t] = (c[t] + cnt) % m;
            s[t] = (s[t] + s[i] * c[j] + c[i] * s[j] + (2 * i + 1) * cnt) % m;
        }
    cout << s[n] << "\n";
}
