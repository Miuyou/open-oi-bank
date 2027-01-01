#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], w[N], c[N];
long long s[N], d[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i];
        s[i] = c[i] * i;
    }
    for (int i = n; i > 1; --i)
    {
        c[p[i]] += c[i];
        s[p[i]] += s[i];
    }
    long long sum = 0;
    for (int i = 2; i <= n; ++i)
    {
        if (!c[i] || c[i] == c[1])
            continue;
        sum += w[i];
        if (c[i] == 1)
            d[s[i]] += w[i];
        if (c[1] - c[i] == 1)
            d[s[1] - s[i]] += w[i];
    }
    for (int i = 1; i <= n; ++i)
        cout << sum - d[i] << " ";
}
