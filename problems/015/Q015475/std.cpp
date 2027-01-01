#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N];
long long d[N], s[N], t[N], f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> d[i];
        d[i] += d[p[i]];
    }
    for (int i = 1; i <= n; ++i)
    {
        int v;
        cin >> v;
        int x = p[i];
        f[i] = max(f[x], d[i] - s[x]);
        if (v)
        {
            s[i] = t[x];
            t[i] = d[i];
        }
        else
        {
            s[i] = s[x];
            t[i] = t[x];
        }
        if (i > 1)
            cout << " ";
        cout << f[i];
    }
}
